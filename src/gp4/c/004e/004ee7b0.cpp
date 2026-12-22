#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#pragma pack(push, 1)
// Dynamic vertex-buffer ring at this+0x89f0: cursor/capacity in vertices, vtxSize bytes each.
struct DynVB_ee7b0 {
    uint8_t _00[4];
    IDirect3DVertexBuffer8* vb;   // +04
    uint8_t _08[0xc];
    uint32_t capacity;            // +14
    uint32_t vtxSize;             // +18
    uint32_t cursor;              // +1c
    uint32_t lockStart;           // +20
    int32_t  lockCount;           // +24
};
// Render-state cache at this+0x20 (same object DeviceQueueRenderState/D3DStateCache_Flush
// use): device at +8, queued-state tables, then the cached stream/indices/texture/material
// bindings and a copy of the world matrix.
struct StateCache_ee7b0 {
    uint8_t _00[8];
    IDirect3DDevice8* dev;        // +08
    uint8_t _0c[0x528];
    uint32_t lightEnabled;        // +534
    uint8_t _538[0x1a44];
    uint32_t tex0;                // +1f7c
    uint32_t f_1f80;
    uint8_t _1f84[0x18];
    int8_t  tex0Dirty;            // +1f9c
    int8_t  f_1f9d;
    uint8_t _1f9e[6];
    uint8_t texAny;               // +1fa4
    uint8_t _1fa5[3];
    uint32_t material;            // +1fa8
    int8_t  materialDirty;        // +1fac
    uint8_t _1fad[3];
    uint32_t streamVB;            // +1fb0
    uint8_t _1fb4[0xc];
    uint32_t streamStride;        // +1fc0
    uint8_t _1fc4[0xc];
    uint32_t indexData;           // +1fd0
    uint32_t indexBase;           // +1fd4
    uint8_t _1fd8[0x40];
    float   world[16];            // +2018
};
struct Renderer_ee7b0 {
    uint8_t _00[0x20];
    StateCache_ee7b0* ctx;        // +20
    uint8_t _24[4];
    uint32_t* pTex0;              // +28  -> texture pointer bound into ctx->tex0
    uint8_t _2c[0x8958];
    uint8_t materialBlk[0x44];    // +8984 (address cached in ctx->material)
    uint8_t _89c8[0x28];
    DynVB_ee7b0* vbh;             // +89f0
    uint8_t _89f4[4];
    int16_t* idx;                 // +89f8
};
#pragma pack(pop)

// FUNCTION: GP4 0x004ee7b0
int __fastcall Overlay_RenderSlots(Renderer_ee7b0* self, void* /*edx*/) {
    int8_t enabled[11];
    int count = 0;
    for (int i = 0; i < 0xb; i++) {
        if (GP4_ARRAY(uint8_t, 0x00a97bdc)[i] != 0 && GP4_ARRAY(uint8_t, 0x00a96bc4)[i] != 0)
            enabled[count++] = (int8_t)i;
    }
    if (count == 0)
        return 0;

    DynVB_ee7b0* vbh = self->vbh;
    uint8_t* lockOut = 0;
    uint8_t* locked;
    if (vbh->cursor + 0x672 <= vbh->capacity) {
        HRESULT_ hr = vbh->vb->Lock(vbh->cursor * vbh->vtxSize, vbh->vtxSize * 0x672, &lockOut, 0x1800);
        locked = hr == 0 ? lockOut : 0;
        vbh->lockStart = vbh->cursor;
        vbh->cursor += 0x672;
    } else {
        HRESULT_ hr = vbh->vb->Lock(0, vbh->vtxSize * 0x672, &lockOut, 0x2800);
        locked = hr == 0 ? lockOut : 0;
        vbh->lockStart = 0;
        vbh->cursor = 0x672;
    }
    vbh->lockCount++;
    if (locked == 0)
        return (int)0x80004005;

    uint32_t* w = (uint32_t*)locked;
    for (int i = 0; i < count; i++) {
        int base = (int)enabled[i] * 0x1e;
        for (int j = 0; j < 0x96; j++) {
            int ix = self->idx[j];
            int v = ix + base;
            w[0] = GP4_ARRAY(uint32_t, 0x00a96c58)[v * 3];
            w[1] = GP4_ARRAY(uint32_t, 0x00a96c5c)[v * 3];
            w[2] = GP4_ARRAY(uint32_t, 0x00a96c60)[v * 3];
            int m = ix % 5;
            w[3] = GP4_ARRAY(uint32_t, 0x0066472c)[m * 3];
            w[4] = GP4_ARRAY(uint32_t, 0x00664730)[m * 3];
            w[5] = GP4_ARRAY(uint32_t, 0x00664734)[m * 3];
            int n = j % 0x1e;
            w[6] = GP4_ARRAY(uint32_t, 0x00664768)[n * 2];
            w[7] = GP4_ARRAY(uint32_t, 0x0066476c)[n * 2];
            w += 8;
        }
    }

    DynVB_ee7b0* vbh2 = self->vbh;
    vbh2->vb->Unlock();
    vbh2->lockCount--;

    StateCache_ee7b0* ctx = self->ctx;
    ctx->dev->SetVertexShader(0x112);
    uint32_t material = (uint32_t)(uintptr_t)((uint8_t*)self + 0x8984);
    if (ctx->materialDirty < 0 || ctx->material != material) {
        ctx->material = material;
        ctx->materialDirty = 1;
    }
    IDirect3DVertexBuffer8* vb = self->vbh->vb;
    if ((uint32_t)(uintptr_t)vb != ctx->streamVB || ctx->streamStride != 0x20) {
        ctx->streamVB = (uint32_t)(uintptr_t)vb;
        ctx->streamStride = 0x20;
        ctx->dev->SetStreamSource(0, vb, 0x20);
    }
    if (ctx->indexData != 0 || ctx->indexBase != 0) {
        ctx->indexData = 0;
        ctx->indexBase = 0;
        ctx->dev->SetIndices(0, 0);
    }
    if (ctx->dev->LightEnable(0, 1) >= 0)
        ctx->lightEnabled = 1;

    gp4::thiscall_<0x0044d290, int>(ctx, 0x89, 1);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x8d, 1);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x91, 1);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x93, 0);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x92, 0);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x94, 0);
    if (ctx->f_1f9d < 0 || ctx->f_1f80 != 0) {
        ctx->f_1f80 = 0;
        ctx->f_1f9d = 1;
        ctx->texAny = 1;
    }
    gp4::thiscall_<0x0044d310, int>(ctx, 1, 1, 1);
    gp4::thiscall_<0x0044d310, int>(ctx, 1, 4, 1);
    gp4::thiscall_<0x0044d310, int>(ctx, 0, 0xb, 0);
    gp4::thiscall_<0x0044d310, int>(ctx, 0, 2, 2);
    gp4::thiscall_<0x0044d310, int>(ctx, 0, 1, 4);
    gp4::thiscall_<0x0044d310, int>(ctx, 0, 3, 0);
    gp4::thiscall_<0x0044d310, int>(ctx, 0, 5, 2);
    gp4::thiscall_<0x0044d310, int>(ctx, 0, 4, 2);
    gp4::thiscall_<0x0044d310, int>(ctx, 0, 6, 0);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x18, 0x80);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x19, 7);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x13, 2);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x14, 1);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x2f, 0);
    gp4::thiscall_<0x0044d310, int>(ctx, 0, 0x18, 0);
    gp4::thiscall_<0x0044d310, int>(ctx, 0, 0xd, 1);
    gp4::thiscall_<0x0044d310, int>(ctx, 0, 0xe, 1);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x80, 0);
    gp4::thiscall_<0x0044d290, int>(ctx, 0x1b, 0);
    gp4::thiscall_<0x0044d290, int>(ctx, 0xf, 0);

    uint32_t tex0 = *self->pTex0;
    if (ctx->tex0Dirty < 0 || ctx->tex0 != tex0) {
        ctx->tex0 = tex0;
        ctx->tex0Dirty = 1;
        ctx->texAny = 1;
    }

    float mtx[16] = {0};
    mtx[0] = 1.0f;
    mtx[5] = 1.0f;
    mtx[10] = 1.0f;
    mtx[15] = 1.0f;
    for (int k = 0; k < 16; k++)
        ctx->world[k] = mtx[k];
    HRESULT_ hrT = ctx->dev->SetTransform(0x100, (const D3DMATRIX*)mtx);

    gp4::Regs rr = {};
    rr.eax = (uint32_t)hrT;
    rr.ecx = (uint32_t)(uintptr_t)ctx;
    gp4::call_regs(0x0044d440, rr);

    IDirect3DDevice8* dev = self->ctx->dev;
    if (dev->DrawPrimitive(4, 0, (uint32_t)count * 50) != 0) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x00664988));
        return (int)0x80004005;
    }
    return 0;
}
GP4_IMPL(0x004ee7b0, Overlay_RenderSlots,
         "thiscall(ptr[0x8a10]:{0x20:ptr[0x2060]:{8:ptr[16]:com=IDirect3DDevice8, 0x1f7c:u32{=0,1}, 0x1f80:u32{=0,1}, 0x1f9c:u8{=0,0x80}, 0x1f9d:u8{=0,0x80}, 0x1fa8:u32{=0,1}, 0x1fac:u8{=0,0x80}, 0x1fb0:u32{=0,1}, 0x1fc0:u32{=0,0x20}, 0x1fd0:u32{=0,1}, 0x1fd4:u32{=0,1}}, 0x28:ptr[8]:{0:nptr[16]:com=IDirect3DTexture8}, 0x89f0:ptr[0x28]:{4:ptr[16]:com=IDirect3DVertexBuffer8, 0x14:u32{=0x672}, 0x18:u32{=0}, 0x1c:u32{=0,0x672}}, 0x89f8:ptr[0x200]:i16[0..29]}) -> i32; gfields={0x00a97bdc*11/1:u8{0,1}, 0x00a96bc4*11/1:u8{0,1}}")
