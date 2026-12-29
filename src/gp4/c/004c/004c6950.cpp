#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct MeshMaterial_004c6950 {
    uint8_t Unknown00[0x88];                // starts with the material's name
};
struct MeshSource_004c6950 {
    uint8_t Unknown00[0x18];
    MeshMaterial_004c6950* Materials18;
};
struct MeshPart_004c6950 {
    uint8_t Unknown00[8];
    MeshSource_004c6950* Source08;
    uint32_t Material0c;
    uint8_t Unknown10[0x24];
};
struct MeshTextures_004c6950 {
    uint8_t Unknown00[4];
    void* TextureManager04;
};
struct Mesh_004c6950 {
    uint8_t Unknown00[0xa0];
    char FileNameA0[0x10c];
    MeshTextures_004c6950* Textures1ac;
    uint32_t PartCount1b0;
    MeshPart_004c6950* Parts1b4;
};
struct Matrix_004c6950 {
    float M[4][4];
};
struct ScreenCamera_004c6950 {
    float Frustum[0x31];                    // +0x00
    Matrix_004c6950 View;                   // +0xc4
    Matrix_004c6950 Projection;             // +0x104
};
#pragma pack(pop)
static_assert(sizeof(MeshPart_004c6950) == 0x34, "part stride");
static_assert(sizeof(ScreenCamera_004c6950) == 0x144, "camera stride");

#define g_ScreenTextureSlot GP4_GLOBAL(int32_t, 0x0065f074)
#define g_TvAnimTexture GP4_GLOBAL(int32_t, 0x0065f078)
#define g_ScreenCameras GP4_ARRAY(ScreenCamera_004c6950, 0x00a70a40)
#define g_ScreenParts GP4_ARRAY(uint32_t, 0x00a716e8)
#define g_ScreenMesh GP4_GLOBAL(Mesh_004c6950*, 0x00a717a8)
#define g_HasRenderTexture GP4_GLOBAL(uint8_t, 0x00a717ac)
#define g_ShowsRenderTexture GP4_GLOBAL(uint8_t, 0x00a717ad)
#define g_RenderTextures GP4_GLOBAL(void*, 0x00a717b0)
#define g_ScreenPartCount GP4_GLOBAL(uint32_t, 0x00a717b4)
#define g_ScreenCameraCount GP4_GLOBAL(uint32_t, 0x00a717b8)
#define DAT_00a717bc GP4_GLOBAL(uint32_t, 0x00a717bc)
#define g_RenderTextureCell GP4_GLOBAL(uint32_t, 0x00a717c4)
#define g_AnimFrame GP4_GLOBAL(uint32_t, 0x00a717d8)
#define DAT_00a717e0 GP4_GLOBAL(uint32_t, 0x00a717e0)
#define DAT_00a717e4 GP4_GLOBAL(uint32_t, 0x00a717e4)

static const uint32_t kMaxScreenParts = 0x20;
static const uint32_t kMaxScreenCameras = 10;
static const uint32_t kDefault = 0x7fffffff;

static inline void CopyText(char* target, const char* source) {
    char c;
    do {
        c = *source++;
        *target++ = c;
    } while (c != '\0');
}

static inline char* FindLast(char* text, char c) {
    return gp4::cdecl_<0x005db3d0, char*>(text, c);
}

static inline void SetScreenTexture(Mesh_004c6950* mesh, int32_t texture) {
    gp4::thiscall_<0x00459290, void>(mesh, g_ScreenTextureSlot, texture, 0);
}

// Points the new texture slot at "TVANIM.TGA" next to the mesh file (names without a directory are skipped).
static __declspec(noinline) void LoadTvAnimTexture(Mesh_004c6950* mesh) {
    char path[0x200];
    CopyText(path, mesh->FileNameA0);
    char* separator = FindLast(path, '\\');
    if (separator == nullptr) {
        return;
    }
    CopyText(separator + 1, GP4_ARRAY(const char, 0x0065f0d0));   // "TVANIM.TGA"
    gp4::thiscall_<0x0044f4f0, void>(mesh->Textures1ac->TextureManager04, GP4_ARRAY(const char, 0x0063f2f8));
    g_TvAnimTexture = gp4::thiscall_<0x00450710, int32_t>(mesh->Textures1ac->TextureManager04, path, 2, kDefault,
                                                          kDefault, 0, 0, 0);
    if (g_TvAnimTexture != -1) {
        SetScreenTexture(mesh, g_TvAnimTexture);
    }
}

// Lists the mesh parts whose material name starts with "screen" and gives them the new texture slot and the
// screen shader.
static __declspec(noinline) void CollectScreenParts(Mesh_004c6950* mesh) {
    g_ScreenPartCount = 0;
    for (uint32_t i = 0; i < mesh->PartCount1b0; i++) {
        const MeshPart_004c6950* part = &mesh->Parts1b4[i];
        const MeshMaterial_004c6950* material = &part->Source08->Materials18[part->Material0c];
        if (gp4::cdecl_<0x005eb150, int>(material, GP4_ARRAY(const char, 0x0065f0c8), 6) == 0) {   // "screen"
            g_ScreenParts[g_ScreenPartCount] = i;
            gp4::thiscall_<0x00459530, void>(mesh, i, g_ScreenTextureSlot, 0);
            const uint32_t shader = gp4::cdecl_<0x0045ee70, uint32_t>(0x10);
            gp4::thiscall_<0x00457260, void>(g_ScreenMesh, shader, i, 1);
            g_ScreenPartCount++;
        }
        if (g_ScreenPartCount >= kMaxScreenParts) {
            break;
        }
    }
}

static inline void ReadFloat(float* value, void* file) {
    gp4::cdecl_<0x005dc726, uint32_t>(value, 4, 1, file);
}

// Reads the screen cameras from the ".vcl" file next to the mesh: per camera the position, the three axes and
// a second position (unused), and the field of view in degrees.
static __declspec(noinline) void LoadScreenCameras(Mesh_004c6950* mesh) {
    char path[0x200];
    g_ScreenCameraCount = 0;
    DAT_00a717bc = 0;
    CopyText(path, mesh->FileNameA0);
    char* extension = FindLast(path, '.');
    if (extension == nullptr) {
        extension = path;
        while (*extension != '\0') {
            extension++;
        }
    }
    CopyText(extension, GP4_ARRAY(const char, 0x0065f0c0));   // ".vcl"

    void* file = gp4::stdcall_<0x0046b1a0, void*>(path, GP4_ARRAY(const char, 0x0063ea60));   // "rb"
    if (file == nullptr) {
        return;
    }
    float position[3];
    while (g_ScreenCameraCount < kMaxScreenCameras &&
           gp4::stdcall_<0x0046b390, int>(&position[0], 4, 1, file) != 0) {
        Matrix_004c6950 view = {{{1.0f, 0.0f, 0.0f, 0.0f},
                                 {0.0f, 1.0f, 0.0f, 0.0f},
                                 {0.0f, 0.0f, 1.0f, 0.0f},
                                 {0.0f, 0.0f, 0.0f, 1.0f}}};
        float fieldOfView;
        ReadFloat(&position[1], file);
        ReadFloat(&position[2], file);
        for (int row = 0; row < 4; row++) {
            for (int column = 0; column < 3; column++) {
                ReadFloat(&view.M[row][column], file);
            }
        }
        ReadFloat(&fieldOfView, file);
        view.M[3][0] = position[0];
        view.M[3][1] = position[1];
        view.M[3][2] = position[2];

        gp4::stdcall_<0x0055c8fa, void*>(&view, nullptr, &view);
        Matrix_004c6950 projection;
        const float angle = gp4::x87::narrow_f32(gp4::x87::ext_f32(fieldOfView) *
                                                 gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f06b4)));
        gp4::stdcall_<0x0055d5e9, void*>(&projection, angle, 1.3333f, 2.0f, 10000.0f);
        ScreenCamera_004c6950* camera = &g_ScreenCameras[g_ScreenCameraCount];
        camera->View = view;
        camera->Projection = projection;
        gp4::cdecl_<0x00446240, int>(camera->Frustum, &view, &projection);
        g_ScreenCameraCount++;
    }
    gp4::stdcall_<0x0046b280, int>(file);
}

// Prepares the mesh with the trackside television screens: adds a texture slot for them (the render texture
// or the animation TVANIM.TGA), collects the parts whose material is named "screen...", and reads the cameras
// whose picture the screens show.
// FUNCTION: GP4 0x004c6950
void __cdecl TvScreens_Init(Mesh_004c6950* mesh) {
    g_ScreenMesh = mesh;
    g_ScreenTextureSlot = gp4::thiscall_<0x004544c0, int32_t>(mesh, 1);
    if (g_HasRenderTexture != 0) {
        SetScreenTexture(mesh, gp4::thiscall_<0x0045e770, int32_t>(g_RenderTextures, g_RenderTextureCell));
    }
    g_ShowsRenderTexture = 0;
    LoadTvAnimTexture(mesh);
    CollectScreenParts(mesh);
    LoadScreenCameras(mesh);
    g_AnimFrame = 0;
    DAT_00a717e4 = 0;
    DAT_00a717e0 = 500000;
    gp4::cdecl_<0x004c6550, int>();
}
// The mesh file is "C:\a", "C:\abcde", "abcd" or "abcdbcde", with or without ".gp4"; TVANIM.TGA is always loaded
// already (its first load is the callee's business).
GP4_IMPL(0x004c6950, TvScreens_Init,
    "cdecl(ptr[0x210]:{*bytes, 0xa0:u32{=0x615c3a43,0x615c3a43,0x64636261}, 0xa4:u32{=0x3470672e,0x65646362}, 0xa8:u32{=0}, "
    "0x1ac:ptr[0x10]:{4:ptr[0x900]:{*bytes, 8:u32{=3}, 0x457:u8{=0}, 0x4d7:u8{=0}, "
    "0x24:ptr[0x120]:{0:u32{=0,1}, 4:nptr[0x10]:{0:u32{=0x545c3a43}, 4:u32{=0x49}}, "
    "0x4c:u32{=0,1,2}, 0x50:nptr[0x10]:{0:u32{=0x745c3a63}, 4:u32{=0x696e6176}, 8:u32{=0x67742e6d}, 0xc:u32{=0x61}}, "
    "0x98:u32{=1,5}, 0x9c:ptr[0x10]:{0:u32{=0x545c3a43}, 4:u32{=0x494e4156}, 8:u32{=0x47542e4d}, 0xc:u32{=0x41}}}}}, "
    "0x1b0:u32{=0,1,2,3,4,40}, "
    "0x1b4:ptr[0x820]:{8*40/0x34:ptr[0x20]:{0x14:ptr[0xa0]:bytes, "
    "0x18:ptr[0x220]:{*bytes, 0*4/0x88:u32{=0x65726373,0x65726373,0x65726373,0x65726373,0x65726373,0x65726373,0x65726353,0x79646f62}, "
    "4*4/0x88:u32{=0x31306e65}}}, 0xc*40/0x34:u32[0..3]}, "
    "0x1b8:ptr[0x320]:bytes, 0x1cc:ptr[0x5a0]:{0:u32{=0}}, 0x1ec:u32{=0,1,2}, "
    "0x1f0:ptr[0x3a0]:{0x168*2/0x1cc:nptr[0x10]:{0:ptr[0x20]:{0x10:u32{=0x005a8350}}}, 0x170*2/0x1cc:u32{=0,1,2}, "
    "0x174*2/0x1cc:ptr[0x80]:{*bytes, 0x24*2/0x40:u32{=0,1,2,3}}}, "
    "0x208:u32[0..3], 0x20c:nptr[0x40]:bytes@heap}) -> void; "
    "gfields={0x00a717ac:u8{=0,1}, 0x00a717b0:ptr[0x10]:{*bytes, 0xc:ptr[0x380]:bytes}, 0x00a717c4:u32[0..31], 0x009fb438:u32, "
    "0x00a717d8:u32, 0x00a717ad:u8{=0,1}, "
    "0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c38:u32{=0}, 0x00a03608:u32{=3}}; "
    "files={a.vcl!:buf[0xc0]:{0*48/4:f32[-2..2], 0x3c*3/0x40:f32{=30.0,45.0,60.0,90.5}}, "
    "abcd.vcl!:buf[0x40]:{0*16/4:f32[-100..100], 0x3c:f32{=30.0,45.0,60.0,90.5}}, abcde.vcl!:empty, "
    "*!:buf[0x300]:{0*192/4:f32[-2..2], 0x3c*12/0x40:f32{=30.0,45.0,60.0,90.5}}}")
