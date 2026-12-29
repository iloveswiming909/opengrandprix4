#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

const uint32_t kVertexBufferBytes = 0x6a00;
const uint32_t kUsageDynamicWriteOnly = 0x208;
const uint32_t kLockDiscard = 0x2000;
const uint32_t kFormatA8R8G8B8 = 0x15;
const int32_t kStreaks = 196;

#pragma pack(push, 1)
struct RainVertex_004ad870 {
    float Unknown00[2];
    float One08;
    float One0c;
    uint32_t Color10;
    uint32_t Unknown14;
    float U18;
    float V1c;
};
struct RenderEngine_004ad870 {
    uint8_t Unknown00[4];
    void* Manager04;
};
#pragma pack(pop)
static_assert(sizeof(RainVertex_004ad870) == 0x20, "vertex size");

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#define DAT_005f04d8 GP4_GLOBAL(float, 0x005f04d8)                 // 1/8
#define DAT_0064c180 GP4_GLOBAL(uint32_t, 0x0064c180)              // colours of a streak's four vertices
#define DAT_0064c184 GP4_GLOBAL(uint32_t, 0x0064c184)
#define DAT_0064c188 GP4_GLOBAL(uint32_t, 0x0064c188)
#define DAT_0064c18c GP4_GLOBAL(uint32_t, 0x0064c18c)
#define g_dwGpuSupportsLineList GP4_GLOBAL(uint32_t, 0x009fa960)
#define g_pD3DEngine GP4_GLOBAL(RenderEngine_004ad870*, 0x00a4dc28)
#define DAT_00a661a0 GP4_GLOBAL(IDirect3DTexture8*, 0x00a661a0)
#define g_nRainStreakVertexCount GP4_GLOBAL(uint32_t, 0x00a66230)
#define g_pRainStreakVB GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a66234)
#define g_pRainStreakVBData GP4_GLOBAL(uint8_t*, 0x00a66238)
#define g_pD3DDevice GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)
#define DAT_00a70978 GP4_GLOBAL(IDirect3DTexture8*, 0x00a70978)

static int32_t LoadRainTexture(const char* path, IDirect3DTexture8** texture) {
    const int32_t file = gp4::stdcall_<0x0046b070, int32_t>(path);
    return gp4::cdecl_<0x00464bb0, int32_t>(g_pD3DDevice, file, -1, -1, 1, 0, kFormatA8R8G8B8, 1, 4, 4, 0, 0, 0,
                                            texture);
}

static void ReportMissingTexture(const char* path) {
    char message[200];
    gp4::cdecl_<0x005db088, int>(message, GP4_ARRAY(const char, 0x0064c1e0), path);      // "InitRain() couldn't load %s"
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(message);
}

// One of eight columns of the streak texture.
static float RandomColumn() {
    using namespace gp4::x87;
    return narrow_f32(ext_i32(gp4::cdecl_<0x005db0e7, int32_t>() % 8) * ext_f32(DAT_005f04d8));
}

// The buffer pointer is a global that the lock fills in; position and +0x14 are left as they are.
static void PutVertex(int32_t offset, uint32_t color, float u, float v) {
    RainVertex_004ad870* vertex = reinterpret_cast<RainVertex_004ad870*>(g_pRainStreakVBData + offset);
    vertex->Color10 = color;
    vertex->U18 = u;
    vertex->V1c = v;
    vertex->One08 = 1.0f;
    vertex->One0c = 1.0f;
}

// Loads the two rain textures, creates the vertex buffer of the rain streaks and fills in the constant part of
// its 196 streaks: four vertices each (two lines) when the card draws line lists, else three (a triangle).
// Locking the buffer never fails in the spec: the original then writes through the null pointer.
// FUNCTION: GP4 0x004ad870
void __cdecl InitRain() {
    char path[200];
    gp4::cdecl_<0x005db088, int>(path, GP4_ARRAY(const char, 0x0064c218));               // "maps\resources\rd01.tga"
    DAT_00a70978 = nullptr;
    if (LoadRainTexture(path, &DAT_00a70978) < 0) {
        ReportMissingTexture(path);
        return;
    }
    gp4::cdecl_<0x005db088, int>(path, GP4_ARRAY(const char, 0x0064c200));               // "maps\resources\rd02.tga"
    DAT_00a661a0 = nullptr;
    if (LoadRainTexture(path, &DAT_00a661a0) < 0) {
        ReportMissingTexture(path);
        return;
    }

    g_pRainStreakVB = nullptr;
    if (gp4::thiscall_<0x0044f0a0, int32_t>(g_pD3DEngine->Manager04, kVertexBufferBytes, kUsageDynamicWriteOnly, 0, 0,
                                            &g_pRainStreakVB, GP4_ARRAY(const char, 0x0064c1c8)) < 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064c190));
        return;
    }
    if (g_pRainStreakVBData == nullptr && g_pRainStreakVB != nullptr) {
        g_pRainStreakVB->Lock(0, 0, &g_pRainStreakVBData, kLockDiscard);
        g_nRainStreakVertexCount = 0;
    }

    int32_t offset = 0;
    if (g_dwGpuSupportsLineList != 0) {
        for (int32_t i = 0; i < kStreaks; i++) {
            const float u = RandomColumn();
            PutVertex(offset, DAT_0064c180, u, 0.0f);
            PutVertex(offset + 0x20, DAT_0064c184, u, 0.9f);
            PutVertex(offset + 0x40, DAT_0064c188, u, 0.0f);
            PutVertex(offset + 0x60, DAT_0064c18c, u, 0.9f);
            offset += 0x80;
        }
    } else {
        for (int32_t i = 0; i < kStreaks; i++) {
            const float u = RandomColumn();
            PutVertex(offset, DAT_0064c180, u, 0.0f);
            PutVertex(offset + 0x20, DAT_0064c184, u, 0.9f);
            PutVertex(offset + 0x40, DAT_0064c188, u, 0.0f);
            offset += 0x60;
        }
    }
    if (g_pRainStreakVBData != nullptr) {
        g_pRainStreakVB->Unlock();
        g_pRainStreakVBData = nullptr;
    }
}
GP4_IMPL(0x004ad870, InitRain,
         "cdecl() -> void; gfields={0x00a4dc28:ptr[0x10]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222,0x4444}}@heap, 0xb98:u32{=0xffffffff,0xffffffff,0}}}, "
         "0x00a6c0fc:ptr[16]:com=IDirect3DDevice8, 0x009fa960:u32{=0,1,2}, 0x00a66238:nptr[0x6a00]:bytes, 0x00a66230:u32, "
         "0x0064c180*4/4:u32, 0x00a70978:u32, 0x00a661a0:u32}; "
         "files={*.tga:buf[0x1012]:{*bytes, 0:u32{=0x00020000}, 4:u32{=0}, 8:u32{=0}, 0xc:u16{=16,32}, 0xe:u16{=8,16,32}, 0x10:u16{=0x2820}}}; "
         "comfail=off:IDirect3DVertexBuffer8::Lock; maxinsn=64000000; wall=1800")
