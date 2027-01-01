#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f05bc.h>
#include <gp4/types/RenderTextureManager.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;

#pragma pack(push, 1)
struct Vec3 {
    float x, y, z;
};
struct Matrix {
    float M[4][4];
};
struct ViewFrustum {
    float Planes[6][4];
    int32_t CornerPairs[6][2];
    float FieldOfView;                      // +0x90
    uint8_t Unknown94[0x18];
    Vec3 CameraPosition;                    // +0xac
    uint8_t Unknownb8[0xc];
};
struct ScreenCamera {
    ViewFrustum Frustum;
    Matrix View;                            // +0xc4
    Matrix Projection;                      // +0x104
};
struct PartState {
    uint32_t Flags;
    uint8_t Unknown04[0x10];
};
// The first of the seven parallel arrays a mesh part indexes.
struct PartArrays {
    PartState* States;
};
struct TrackMesh {
    uint8_t Unknown00[0x1b0];
    uint32_t PartCount;
    Class_005f05bc* Parts;
};
struct CarModel {
    uint8_t Unknown00[0x334];
    Matrix World;
};
#pragma pack(pop)
static_assert(sizeof(ScreenCamera) == 0x144, "camera stride");
static_assert(sizeof(PartState) == 0x14, "part state stride");

// Where the car camera looks from and at, in the car's own space (the x of both is changed at run time).
#define g_CarCameraEyeY GP4_GLOBAL(float, 0x0065f080)
#define g_CarCameraEyeZ GP4_GLOBAL(float, 0x0065f084)
#define g_CarCameraTargetY GP4_GLOBAL(float, 0x0065f088)
#define g_CarCameraTargetZ GP4_GLOBAL(float, 0x0065f08c)
#define g_CarCameraNear GP4_GLOBAL(float, 0x0065f090)
#define g_CarCameraFar GP4_GLOBAL(float, 0x0065f094)
#define g_CarCameraEyeX GP4_GLOBAL(float, 0x00a717ec)
#define g_CarCameraTargetX GP4_GLOBAL(float, 0x00a717f0)
#define arrCars GP4_ARRAY(CarModel*, 0x00a51fd8)

#define g_ScreenTextureSlot GP4_GLOBAL(int32_t, 0x0065f074)
#define g_ScreenVisibleRange GP4_GLOBAL(float, 0x0065f098)
#define g_ScreenViewSettings GP4_ARRAY(uint32_t, 0x00a66638)
#define g_ScreenCameras GP4_ARRAY(ScreenCamera, 0x00a70a40)
#define g_ScreenParts GP4_ARRAY(uint32_t, 0x00a716e8)
#define g_ScreenMesh GP4_GLOBAL(TrackMesh*, 0x00a717a8)
#define g_HasRenderTexture GP4_GLOBAL(uint8_t, 0x00a717ac)
#define g_ShowsRenderTexture GP4_GLOBAL(uint8_t, 0x00a717ad)
#define g_RenderTextures GP4_GLOBAL(RenderTextureManager*, 0x00a717b0)
#define g_ScreenPartCount GP4_GLOBAL(uint32_t, 0x00a717b4)
#define g_ScreenSource GP4_GLOBAL(int32_t, 0x00a717bc)         // a screen camera, or -1 - car
#define g_CurrentCell GP4_GLOBAL(uint32_t, 0x00a717c0)
#define g_RenderTextureCells GP4_ARRAY(int32_t, 0x00a717c4)    // two, drawn in turn
#define g_ScreensDrawn GP4_GLOBAL(uint8_t, 0x00a717e8)         // cleared once per frame
#define CONST_FieldOfViewScale GP4_GLOBAL(const float, 0x005f0578)

static const float kSixtyDegrees = 1.0471976f;                 // 0x3f860a92
static const float kScreenAspect = 1.3333f;                    // 0x3faaa993
static const uint32_t kPartVisible = 8;
static const int kScreenPass = 3;

static inline void TransformCoord(Vec3* point, const Matrix* matrix) {
    gp4::stdcall_<0x0055bdef, void*>(point, point, matrix);    // D3DXVec3TransformCoord
}

// The camera on a car: a point on the car looking at another one, both turned with the car.
static void CarCamera(const CarModel* car, Matrix* view, Matrix* projection) {
    const Matrix world = car->World;
    Vec3 target = {g_CarCameraTargetX, g_CarCameraTargetY, g_CarCameraTargetZ};
    Vec3 eye = {g_CarCameraEyeX, g_CarCameraEyeY, g_CarCameraEyeZ};
    const Vec3 up = {0.0f, 1.0f, 0.0f};
    TransformCoord(&target, &world);
    TransformCoord(&eye, &world);
    gp4::stdcall_<0x0055d435, void*>(view, &eye, &target, &up);    // D3DXMatrixLookAtLH
    gp4::stdcall_<0x0055d5e9, void*>(projection, kSixtyDegrees, kScreenAspect, g_CarCameraNear,
                                     g_CarCameraFar);               // D3DXMatrixPerspectiveFovLH
}

static inline Class_005f05bc* MeshPart(const TrackMesh* mesh, uint32_t index) {
    return index < mesh->PartCount ? &mesh->Parts[index] : nullptr;
}

static inline bool IsPartVisible(const Class_005f05bc* part) {
    return (static_cast<const PartArrays*>(part->aux_08)->States[part->index_0c].Flags & kPartVisible) != 0;
}

// Whether the squared distance, scaled by the field of view, is below the squared range.
static bool IsInRange(const ViewFrustum* frustum, const Vec3& centre) {
    const Ext z = ext_f32(frustum->CameraPosition.z) - ext_f32(centre.z);
    const Ext y = ext_f32(frustum->CameraPosition.y) - ext_f32(centre.y);
    const Ext x = ext_f32(frustum->CameraPosition.x) - ext_f32(centre.x);
    const Ext squared = x * x + y * y + z * z;
    const Ext scaled = squared * (ext_f32(frustum->FieldOfView) * ext_f32(CONST_FieldOfViewScale));
    const Ext range = ext_f32(g_ScreenVisibleRange) * ext_f32(g_ScreenVisibleRange);
    const uint16_t kBelowOrEqual = 0x4100;                          // C3 | C0
    return (gp4::x87::fcom(range, scaled) & kBelowOrEqual) == 0;
}

static bool IsScreenInView(const ViewFrustum* frustum, uint32_t partIndex) {
    const TrackMesh* mesh = g_ScreenMesh;
    if (!IsPartVisible(MeshPart(mesh, partIndex))) {
        return false;
    }
    Vec3 centre;
    float radius;
    gp4::thiscall_<0x0045b260, int>(MeshPart(mesh, partIndex), &centre, &radius);
    if (!IsInRange(frustum, centre)) {
        return false;
    }
    return gp4::cdecl_<0x00446620, int>(frustum, &radius, &centre, 0, 0, 0) != 0;   // ViewFrustum_TestSphereOrBox
}

// The screens keep showing the finished picture while the next one is drawn into the other cell.
static void DrawScreenPicture(const Matrix* view, const Matrix* projection) {
    const int32_t texture = gp4::thiscall_<0x0045e770, int32_t>(g_RenderTextures, g_RenderTextureCells[g_CurrentCell]);
    gp4::thiscall_<0x00459290, void>(g_ScreenMesh, g_ScreenTextureSlot, texture, 0);   // Mesh_SetMaterialTexture
    g_CurrentCell = (g_CurrentCell - 1) & 1;
    gp4::thiscall_<0x0045e4b0, uint8_t>(g_RenderTextures);
    gp4::cdecl_<0x0049a1a0, void>(kScreenPass, g_ScreenViewSettings, view, projection,
                                  g_RenderTextureCells[g_CurrentCell], 0);             // ProcessCarRenderPass
    gp4::thiscall_<0x0045e4d0, void>(g_RenderTextures);
}

// Draws the picture of the trackside television screens, seen from the chosen screen camera or car, at most once
// per frame and only when one of the screens is near enough and in view of `frustum`.
// Checked with ProcessCarRenderPass (which calls this function) as a callee model (model=). A screen part index
// beyond the mesh's parts faults in the original, so those branches are not covered.
// FUNCTION: GP4 0x004c7430
void __cdecl TvScreens_DrawPicture(const ViewFrustum* frustum) {
    if (g_HasRenderTexture == 0 || g_ScreensDrawn != 0 || g_ShowsRenderTexture == 0) {
        return;
    }
    Matrix view;
    Matrix projection;
    const int32_t source = g_ScreenSource;
    if (source < 0) {
        CarCamera(arrCars[-source - 1], &view, &projection);
    } else {
        view = g_ScreenCameras[source].View;
        projection = g_ScreenCameras[source].Projection;
    }
    for (uint32_t i = 0; i < g_ScreenPartCount; i++) {
        if (IsScreenInView(frustum, g_ScreenParts[i])) {
            DrawScreenPicture(&view, &projection);
            g_ScreensDrawn = 1;
            return;
        }
    }
}

// Per part: state flags, bounds (0x3c each) and transforms (0x94 each).
#define SPEC_PART_ARRAYS \
    "ptr[0x20]:{0:ptr[0x60]:{0*4/0x14:u32{=8,0xffffffff,0x18,0xfffffff7,0}}, " \
    "4:ptr[0x100]:{*bytes, 0*4/0x3c:f32{=0.5,2.0,50.0}, 4*4/0x3c:f32{=0.0,0.5,-3.0,20.0}, 8*4/0x3c:f32[-5..5], " \
    "0xc*4/0x3c:f32[-5..5], 0x10*4/0x3c:f32[-5..5], 0x2c*4/0x3c:f32[-5..5], 0x30*4/0x3c:f32[-5..5], " \
    "0x34*4/0x3c:f32[-5..5], 0x38*4/0x3c:u8{=0,1}}, " \
    "8:ptr[0x260]:{0*152/4:f32[-2..2], 0x8c*4/0x94:ptr[0x48]:f32[-2..2], 0x90*4/0x94:u8{=0,1}}}"

GP4_IMPL(0x004c7430, TvScreens_DrawPicture,
    "cdecl(ptr[0xc8]:{0*20/4:f32[-1..1], 0xc*5/0x10:f32{=-9.0,-9.0,-9.0,-2.0,1.0,60.0}, 0x90:f32{=0.4,1.0,1.5}, "
    "0xac*3/4:f32{=-4.0,0.0,3.0,70.0,1000.0}}) -> void; model=0x49a1a0; "
    "gfields={0x00a717ac:u8{0,1,1,1,1,1,1,1}, 0x00a717ad:u8{0,1,1,1,1,1,1,1}, 0x00a717e8:u8{=0,0,0,0,0,0,0,1}, "
    "0x00a717bc:i32[-22..9], 0x00a51fd8*22/4:ptr[0x378]:{0x334*16/4:f32[-2..2]}, "
    "0x00a717ec:f32{=0.0,-0.7,0.7}, 0x00a717f0:f32{=0.0,-1.5,1.5}, 0x00a70a40*810/4:f32[-2..2], "
    "0x00a717b4:u32{=0,1,2,3,4,4,4}, 0x00a716e8*4/4:u32[0..3], 0x0065f074:i32[0..7], "
    "0x00a717a8:ptr[0x210]:{0x1b0:u32{=4}, 0x1b4:ptr[0xd8]:{"
    "4*4/0x34:nptr[0x208]:{0x1b4:ptr[0xd8]:{8*4/0x34:" SPEC_PART_ARRAYS ", 0xc*4/0x34:i32[0..3]}, "
    "0x1f8:u8{=0,1}, 0x1fc:i32[0..3]}, "
    "8*4/0x34:" SPEC_PART_ARRAYS ", 0xc*4/0x34:i32[0..3]}, 0x20c:ptr[0x20]:i32}, "
    "0x00a717c0:u32{=0,1}, 0x00a717c4*2/4:u32[0..7], "
    "0x00a717b0:ptr[0x114]:{0xc:ptr[0xe0]:bytes, 0x18:u32[0..3], 0x1c:u32[0..8], 0x20*8/4:u32{=3,4,5}}}")
