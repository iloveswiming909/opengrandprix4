#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f09cc GP4_GLOBAL(float, 0x005f09cc)
#define DAT_005f09d0 GP4_GLOBAL(float, 0x005f09d0)
#define shadowMapCoverage GP4_GLOBAL(float, 0x005f09d4)
#define DAT_005f09d8 GP4_GLOBAL(float, 0x005f09d8)
#define DAT_006450b4 GP4_GLOBAL(float, 0x006450b4)

#pragma pack(push, 1)
struct Context_0048ff30 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[0x2058 - 0xc];
    D3DMATRIX View2058;
    D3DMATRIX Proj2098;
    uint8_t LightOn20d8;
    uint8_t Unknown20d9[7];
    D3DLIGHT8 Light20e0;
    uint8_t Unknown2148[0x2420 - 0x2148];
    D3DMATRIX InverseView2420;
    D3DMATRIX Texture2460;
};
struct Fade_0048ff30 {
    float Scale00;
    uint8_t Unknown04[4];
    float Value08;
    uint8_t Unknown0c[0xc];
    float Direction18[3];
};
#pragma pack(pop)

static inline void CarShadowMatrix_0048ff30(D3DMATRIX& m) {
    m.m[0][0] = 0.5f; m.m[0][1] = 0.0f; m.m[0][2] = 0.0f; m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f; m.m[1][1] = 0.0f; m.m[1][2] = 0.0f; m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f; m.m[2][1] = 0.5f; m.m[2][2] = 1.0f; m.m[2][3] = 0.0f;
    m.m[3][0] = 0.5f; m.m[3][1] = 0.0f; m.m[3][2] = 0.0f; m.m[3][3] = 1.0f;
}

// Renders-to-shadow-map setup for one car: builds a top-down view and a perspective projection, the
// light-aligned texture matrix, draws the car through FUN_0048a340, then redoes the matrices for the
// saved camera and restores the device view and projection.
// The light-off path reads an unset D3DLIGHT8 (stack leftovers), so the spec pins the light-on flag.
// FUNCTION: GP4 0x0048ff30
void __fastcall FUN_0048ff30(uint8_t* self, void* /*edx*/, int32_t slot) {
    namespace x87 = gp4::x87;
    D3DMATRIX savedView = (*reinterpret_cast<Context_0048ff30**>(self + 0xc))->View2058;
    D3DMATRIX savedProj = (*reinterpret_cast<Context_0048ff30**>(self + 0xc))->Proj2098;
    const int32_t car = *reinterpret_cast<const int32_t*>(self + (slot + 11) * 0xa8);
    uint8_t* object = (*reinterpret_cast<uint8_t***>(self + 0x15f8))[car];
    if (object[0x4a4c] == 0) {
        gp4::thiscall_<0x0048afa0, void>(object);
    }

    const float fov = x87::narrow_f32(
        x87::fpatan((x87::ext_i32(*reinterpret_cast<const int32_t*>(self + 0x4d8)) * x87::ext_f32(DAT_005f09d8) +
                     x87::ext_f32(DAT_005f0428)) *
                        x87::ext_f32(shadowMapCoverage) * x87::ext_f32(DAT_005f09d0),
                    x87::ext_one()) *
        x87::ext_i32(2));
    float plane[4] = {0.0f, -1.0f, 0.0f, 0.0f};
    D3DMATRIX work = *reinterpret_cast<const D3DMATRIX*>((*reinterpret_cast<uint8_t***>(self + 0x15f8))[car] + 0x334);
    float eye[3] = {0.0f, 500.0f, 0.0f};
    float at[3] = {0.0f, 0.0f, 0.0f};
    D3DMATRIX proj;
    gp4::stdcall_<0x0055d5e9, int>(&proj, fov, 1.0f, 1.0f, 600.0f);
    float up[3] = {work.m[2][0], work.m[2][1], work.m[2][2]};
    D3DMATRIX view;
    gp4::stdcall_<0x0055d435, int>(&view, &eye[0], &at[0], &up[0]);

    Context_0048ff30* context = *reinterpret_cast<Context_0048ff30**>(self + 0xc);
    context->View2058 = view;
    work = view;
    gp4::stdcall_<0x0055c8fa, int>(&work, static_cast<float*>(0), &work);
    context->InverseView2420 = work;

    D3DLIGHT8 light;
    work.m[3][2] = 0.0f;
    work.m[3][1] = 0.0f;
    work.m[3][0] = 0.0f;
    if (context->LightOn20d8 != 0) {
        light = context->Light20e0;
    }
    D3DMATRIX rotation;
    D3DMATRIX scale;
    D3DMATRIX texture;
    {
        const float* dir = reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(&light) + 0x40);
        const float yaw = x87::narrow_f32(x87::fpatan(x87::fchs(x87::ext_f32(dir[0])), x87::fchs(x87::ext_f32(dir[2]))));
        gp4::stdcall_<0x0055ce65, int>(&rotation, yaw);
    }
    gp4::stdcall_<0x0055c3ee, int>(&work, &work, &rotation);
    gp4::stdcall_<0x0055ccbb, int>(&scale, 0.85f, 0.85f, 0.85f);
    CarShadowMatrix_0048ff30(texture);
    gp4::stdcall_<0x0055c3ee, int>(&texture, &work, &texture);
    gp4::stdcall_<0x0055c3ee, int>(&texture, &scale, &texture);
    context->Texture2460 = texture;
    IDirect3DDevice8* device = context->Device08;
    device->SetTransform(2, &view);
    context = *reinterpret_cast<Context_0048ff30**>(self + 0xc);
    context->Proj2098 = proj;
    context->Device08->SetTransform(3, &proj);

    const Fade_0048ff30* fade = *reinterpret_cast<Fade_0048ff30**>(self + 0x99bc);
    float direction[3] = {fade->Direction18[0], fade->Direction18[1], fade->Direction18[2]};
    const x87::Ext level = x87::ext_f32(DAT_005f0428) -
                           (x87::ext_f32(DAT_005f0428) - x87::ext_f32(fade->Value08)) * x87::ext_f32(fade->Scale00);
    if ((x87::fcom(level, x87::ext_f32(DAT_006450b4)) & 0x4100) == 0) {
        const x87::Ext drop = (level - x87::ext_f32(DAT_006450b4)) /
                              (x87::ext_f32(DAT_005f0428) - x87::ext_f32(DAT_006450b4)) * x87::ext_f32(DAT_005f09cc);
        direction[1] = x87::narrow_f32(x87::ext_f32(direction[1]) - drop);
        gp4::stdcall_<0x0055bad9, int>(&direction[0], &direction[0]);
    }

    const uint32_t extra = *reinterpret_cast<const uint32_t*>(self + slot * 0xa8 + 0x728);
    gp4::thiscall_<0x0048a340, int>((*reinterpret_cast<uint8_t***>(self + 0x15f8))[car], &direction[0], &plane[0],
                                    extra, -1.0f);

    context = *reinterpret_cast<Context_0048ff30**>(self + 0xc);
    context->View2058 = savedView;
    work = savedView;
    gp4::stdcall_<0x0055c8fa, int>(&work, static_cast<float*>(0), &work);
    context->InverseView2420 = work;
    work.m[3][2] = 0.0f;
    work.m[3][1] = 0.0f;
    work.m[3][0] = 0.0f;
    if (context->LightOn20d8 != 0) {
        light = context->Light20e0;
    }
    {
        const float* dir = reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(&light) + 0x40);
        const float yaw = x87::narrow_f32(x87::fpatan(x87::fchs(x87::ext_f32(dir[0])), x87::fchs(x87::ext_f32(dir[2]))));
        gp4::stdcall_<0x0055ce65, int>(&scale, yaw);
    }
    gp4::stdcall_<0x0055c3ee, int>(&work, &work, &scale);
    gp4::stdcall_<0x0055ccbb, int>(&rotation, 0.85f, 0.85f, 0.85f);
    CarShadowMatrix_0048ff30(texture);
    gp4::stdcall_<0x0055c3ee, int>(&texture, &work, &texture);
    gp4::stdcall_<0x0055c3ee, int>(&texture, &rotation, &texture);
    context->Texture2460 = texture;
    context->Device08->SetTransform(2, &savedView);
    context = *reinterpret_cast<Context_0048ff30**>(self + 0xc);
    context->Proj2098 = savedProj;
    context->Device08->SetTransform(3, &savedProj);
}
GP4_IMPL(0x0048ff30, FUN_0048ff30, "thiscall(ptr[0x99c0]:{0x4d8:i32[-2000..2000], 0x728*4/168:u32[0..3], 0x738*4/168:u32[0..3], 0xc:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x2058*32/4:f32[-3..3], 0x20d8:u8{=1},0x20e0*26/4:f32[-3..3]}, 0x15f8:ptr[0x10]:{0*4/4:ptr[0x4a58]:{*bytes, 0x334*16/4:f32[-1..1], 0x4a4c:u8{=0,1},0x4a04:u8{=0}}}, 0x99bc:ptr[0x28]:{0:f32[-2..2], 8:f32[-2..2], 0x18*3/4:f32[-3..3]}}, i32{=0,1,2,3}) -> void; gfields={0x00644294*5/4:u32{=0}, 0x009fb42c:ptr[0x68]:bytes, 0x009fb440:ptr[0x68]:bytes, 0x00a4d694:u8{=0}}")
