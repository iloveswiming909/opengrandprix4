#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004ae2c0 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;
    uint8_t Unknown0c[0x1f70];
    void* Texture1f7c[8];
    int8_t TextureDirty1f9c[8];
    uint8_t TexturesDirty1fa4;
    uint8_t Unknown1fa5[3];
    uint32_t* Material1fa8;
    uint8_t MaterialDirty1fac;
    uint8_t Unknown1fad[3];
    IDirect3DVertexBuffer8* StreamSource1fb0;
    uint8_t Unknown1fb4[0x0c];
    uint32_t StreamStride1fc0;
    uint8_t Unknown1fc4[0x4dc];
    uint32_t Unknown24a0;
};
#pragma pack(pop)

#define g_nCarCam_PositionIndex GP4_GLOBAL(int32_t, 0x00679bdc)
#define g_dwGpuSupportsLineList GP4_GLOBAL(int32_t, 0x009fa960)
#define g_pD3DEngine GP4_GLOBAL(Unknown_004ae2c0*, 0x00a4dc28)
#define g_nRainStreakVertexCount GP4_GLOBAL(int32_t, 0x00a66230)
#define g_pRainStreakVB GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a66234)
#define g_pRainStreakVBData GP4_GLOBAL(uint32_t, 0x00a66238)
#define g_dwBridgeVar_878 GP4_GLOBAL(int32_t, 0x00a69878)
#define g_bView_ModeForRenderer GP4_GLOBAL(int8_t, 0x00a6e21c)
#define DAT_00a70978 GP4_GLOBAL(void*, 0x00a70978)
#define DAT_00a661e8 GP4_GLOBAL(uint32_t, 0x00a661e8)

static int QueueRenderState_004ae2c0(Unknown_004ae2c0* cache, int32_t state, int32_t value) {
    return gp4::thiscall_<0x0044d290, int>(cache, state, value);
}

static int QueueTextureStage_004ae2c0(Unknown_004ae2c0* cache, int32_t stage, int32_t state, int32_t value) {
    return gp4::thiscall_<0x0044d310, int>(cache, stage, state, value);
}

// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bView_ModeForRenderer, g_dwBridgeVar_878, g_dwGpuSupportsLineList, g_nCarCam_PositionIndex, g_nRainStreakVertexCount, g_pD3DEngine, g_pRainStreakVB, g_pRainStreakVBData.
// FUNCTION: GP4 0x004ae2c0
int __cdecl R2_DrawQueuedStream() {
    if (g_pRainStreakVBData != 0) {
        g_pRainStreakVB->Unlock();
        g_pRainStreakVBData = 0;
    }
    gp4::cdecl_<0x0051646c, int>();

    bool highDetail = false;
    if (g_dwBridgeVar_878 == 1 && g_bView_ModeForRenderer != static_cast<int8_t>(0x80)) {
        if (g_bView_ModeForRenderer == static_cast<int8_t>(0xb0)) {
            return 0;
        }
        if (g_bView_ModeForRenderer == static_cast<int8_t>(0xc0)) {
            if (g_nCarCam_PositionIndex == 1 || g_nCarCam_PositionIndex == 4 || g_nCarCam_PositionIndex == 5 ||
                g_nCarCam_PositionIndex == 6 || g_nCarCam_PositionIndex == 8) {
                return 0;
            }
        }
        highDetail = true;
    }
    if (g_nRainStreakVertexCount == 0) {
        return 1;
    }

    Unknown_004ae2c0* cache = g_pD3DEngine;
    if (cache->StreamSource1fb0 != g_pRainStreakVB || cache->StreamStride1fc0 != 0x20) {
        cache->StreamSource1fb0 = g_pRainStreakVB;
        cache->StreamStride1fc0 = 0x20;
        cache->Device->SetStreamSource(0, g_pRainStreakVB, 0x20);
    }
    cache->Device->SetVertexShader(0x1c4);

    GP4_GLOBAL(uint32_t, 0x00a661f4) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a661f0) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a661ec) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a661e8) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a66204) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a66200) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a661fc) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a661f8) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a66214) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a66210) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a6620c) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a66208) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a66224) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a66220) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a6621c) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a66218) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a66228) = 0;

    if ((cache->MaterialDirty1fac & 0x80) != 0 || cache->Material1fa8 != &DAT_00a661e8) {
        cache->Material1fa8 = &DAT_00a661e8;
        cache->MaterialDirty1fac = 1;
    }

    if (highDetail) {
        QueueRenderState_004ae2c0(cache, 7, 1);
        QueueRenderState_004ae2c0(cache, 0x0e, 0);
    } else {
        QueueRenderState_004ae2c0(cache, 7, 0);
    }
    QueueRenderState_004ae2c0(cache, 0x8d, 1);
    QueueRenderState_004ae2c0(cache, 0x91, 1);
    QueueRenderState_004ae2c0(cache, 0x1b, 1);
    QueueRenderState_004ae2c0(cache, 0x13, 5);
    QueueRenderState_004ae2c0(cache, 0x14, 6);
    QueueRenderState_004ae2c0(cache, 0x0f, 1);
    QueueRenderState_004ae2c0(cache, 0x18, 1);
    QueueRenderState_004ae2c0(cache, 0x19, 7);
    QueueTextureStage_004ae2c0(cache, 0, 0x0b, 0);
    QueueRenderState_004ae2c0(cache, 0x2f, 0);

    if (cache->TextureDirty1f9c[0] < 0 || cache->Texture1f7c[0] != DAT_00a70978) {
        cache->Texture1f7c[0] = DAT_00a70978;
        cache->TextureDirty1f9c[0] = 1;
        cache->TexturesDirty1fa4 = 1;
    }
    QueueTextureStage_004ae2c0(cache, 0, 4, 3);
    QueueTextureStage_004ae2c0(cache, 0, 6, 0);
    QueueTextureStage_004ae2c0(cache, 0, 5, 2);
    QueueTextureStage_004ae2c0(cache, 0, 1, 3);
    QueueTextureStage_004ae2c0(cache, 0, 3, 0);
    QueueTextureStage_004ae2c0(cache, 0, 2, 2);

    if (cache->TextureDirty1f9c[1] < 0 || cache->Texture1f7c[1] != 0) {
        cache->Texture1f7c[1] = 0;
        cache->TextureDirty1f9c[1] = 1;
        cache->TexturesDirty1fa4 = 1;
    }
    QueueTextureStage_004ae2c0(cache, 1, 4, 1);
    QueueTextureStage_004ae2c0(cache, 1, 1, 1);
    QueueTextureStage_004ae2c0(cache, 0, 0x18, 0);
    QueueRenderState_004ae2c0(cache, 0x16, 1);
    QueueRenderState_004ae2c0(cache, 0x1d, 1);
    QueueRenderState_004ae2c0(cache, 0x1c, 1);
    QueueRenderState_004ae2c0(cache, 0x89, 0);
    cache->Unknown24a0 = 0;

    if (g_dwGpuSupportsLineList != 0) {
        int32_t count = (g_nRainStreakVertexCount - (g_nRainStreakVertexCount < 0 ? -1 : 0)) >> 1;
        gp4::thiscall_<0x0044d440, int>(cache);
        cache->Device->DrawPrimitive(2, 0, count);
    } else {
        int32_t count = g_nRainStreakVertexCount / 3;
        gp4::thiscall_<0x0044d440, int>(cache);
        cache->Device->DrawPrimitive(4, 0, count);
    }

    QueueRenderState_004ae2c0(cache, 0x16, 3);
    QueueRenderState_004ae2c0(cache, 7, 1);
    return 0;
}
GP4_IMPL(0x004ae2c0, R2_DrawQueuedStream, "cdecl() -> i32; globals=layout=ptr_00679d30; gfields={0x00679bdc:i32{=0,1,1,2,4,5,5,6,8}, 0x009fa960:i32{=0,1}, 0x00a4dc28:ptr[0x24a4]:{0x08:ptr[16]:com=IDirect3DDevice8, 0x34*0x100/4:i32, 0x434*0x140/1:u8{0,0x80}, 0x574*0x100/1:u8{=0xff}, 0xe74:u8{=0}, 0xe78*0x100/4:i32, 0x1278*0x100/1:u8{0,0x80}, 0x1378*0x100/4:u32{=0xffffffff}, 0x1f78:u8{=0}, 0x1f7c*8/4:u32{=0,1}, 0x1f9c*8/1:u8{0,1,0x80,0xff}, 0x1fa4:u8{0,1}, 0x1fa8:u32{0x00a661e8,0}, 0x1fac:u8{0,1,0x80,0xff}, 0x1fb0:nptr[16]:com=IDirect3DVertexBuffer8, 0x1fc0:i32{=0x20,0}, 0x24a0:u32}, 0x00a66230:i32{=0,1,2,3,4,5,6,7,8,9,10,60}, 0x00a66234:ptr[16]:com=IDirect3DVertexBuffer8, 0x00a66238:u32{=0,0,0,0,1}, 0x00a69878:i32{=0,1}, 0x00a6e21c:u8{=0x80,0xb0,0xc0,0xc0,0xc0,0x00,0x40}, 0x00a70978:u32{=0}}; corr={0x00a66234:copy[0x00a4dc28*+0x1fb0],0x00a66238:nonzero_if[0x00a66234]}")
