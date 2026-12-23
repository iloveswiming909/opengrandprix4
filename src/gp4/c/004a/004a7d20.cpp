#include <gp4/gp4.h>
#include <gp4/d3d8.h>

// R2 renderer: flush the queued 2D quads. The staging buffer at 0x00a5ec20 holds
// vertex records of stride 0x1c (DAT_00a60664 records queued by R2_QueueTexturedQuad);
// DAT_00a60668 counts the queued quads, each with a texture key in the array at
// 0x00a5eb10. The function locks the vertex buffer at 0x00a60660, copies the queued
// records into it, then walks the keys: whenever the key changes it flushes the D3D
// state cache and draws the pending batch (DrawPrimitive, triangle list, 6 vertices
// per quad), updating the bound-texture cache in the renderer-state block. The
// original keeps a loop local ("B", stepping by 6 per item = the batch start vertex)
// in the caller's argument slot [esp+4]; the final value is replicated through the
// address of the self parameter (the build keeps frame pointers, so &self is that
// slot), after the last use of self.
#pragma pack(push, 1)
struct TexRec_004a7d20 {
    uint8_t  Pad00[0x38];
    uint32_t Val38;          // +0x38 texture id inside the 0x4c-byte record
    uint8_t  Pad3c[0x10];
};
struct TexObj_004a7d20 {
    uint8_t  Pad00[0x24];
    TexRec_004a7d20* Elems24;   // +0x24 record array (stride 0x4c)
};
struct RSBlock_004a7d20 {
    uint8_t  Pad00[4];
    TexObj_004a7d20* Obj04;         // +0x04 texture object
    IDirect3DDevice8* Device08;     // +0x08 device
    uint8_t  Pad0c[0x1f70];
    int32_t  CurTex1f7c;            // +0x1f7c bound-texture cache
    uint8_t  Pad1f80[0x1c];
    int8_t   Flag1f9c;              // +0x1f9c sign-tested dirty flag
    uint8_t  Pad1f9d[7];
    int8_t   Flag1fa4;              // +0x1fa4 dirty flag
    uint8_t  Pad1fa5[0xb];
    void*    VbCache1fb0;           // +0x1fb0 stream-source cache
    uint8_t  Pad1fb4[0xc];
    int32_t  Stride1fc0;            // +0x1fc0 stream stride cache
};
#pragma pack(pop)

// Bound-texture cache update shared by the pre-loop and in-loop blocks: the key
// selects an entry of the index table at 0x00a5ec10 (-1 means none), the entry
// picks a 0x4c-byte record inside obj, and its +0x38 field is the texture id.
static void update_texture(RSBlock_004a7d20* self, TexObj_004a7d20* obj, int32_t saved) {
    int32_t tex = GP4_ARRAY(int32_t, 0x00a5ec10)[saved];
    int32_t val = 0;
    if (tex != -1)
        val = (int32_t)obj->Elems24[tex].Val38;
    if (self->Flag1f9c < 0 || self->CurTex1f7c != val) {
        self->CurTex1f7c = val;
        self->Flag1f9c = 1;
        self->Flag1fa4 = 1;
    }
}

// The original keeps its "B" loop local in the caller's argument slot [esp+4];
// with frame pointers kept, that slot is [ebp+8] of this frame. The store goes
// through a noinline helper so it is always emitted.
static __declspec(noinline) void gp4_store_caller_slot(int32_t* slot, int32_t v) {
    *slot = v;
}

// FUNCTION: GP4 0x004a7d20
int __cdecl FUN_004a7d20(RSBlock_004a7d20* self) {
    if (GP4_GLOBAL(uint32_t, 0x00a5ec1c) == 0)
        return 0;
    if (GP4_GLOBAL(int32_t, 0x00a60664) == 0)
        return 0;

    TexObj_004a7d20* obj = self->Obj04;   // the original caches [arg+4] in ebx at entry

    uint8_t* data = nullptr;
    int32_t hr = GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a60660)->Lock(0, 0, &data, 0x2800);
    if (hr < 0)
        return hr & ~0xff;            // the original zeroes only al on this path

    // copy DAT_00a60664 * 0x1c bytes (count*7 dwords; the byte remainder is always 0)
    int32_t count = GP4_GLOBAL(int32_t, 0x00a60664);
    uint32_t* d = reinterpret_cast<uint32_t*>(data);
    const uint32_t* s = GP4_ARRAY(uint32_t, 0x00a5ec20);
    for (int32_t k = 0; k < count * 7; ++k)
        d[k] = s[k];

    GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a60660)->Unlock();
    gp4::cdecl_<0x004a8230, void>(self);

    // re-bind the stream source only when the cached (buffer, stride) pair changed
    IDirect3DVertexBuffer8* vb = GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a60660);
    if ((void*)vb != self->VbCache1fb0 || self->Stride1fc0 != 0x1c) {
        self->VbCache1fb0 = vb;
        self->Stride1fc0 = 0x1c;
        self->Device08->SetStreamSource(0, vb, 0x1c);
    }

    int32_t saved = GP4_ARRAY(int32_t, 0x00a5eb10)[0];
    update_texture(self, obj, saved);

    int32_t b = 0;                    // the original's "B" loop local (caller slot)
    uint32_t count2 = GP4_GLOBAL(uint32_t, 0x00a60668);
    if (count2 != 0) {
        int32_t i = 0, n = 0, localA = 0, ebx = 0;
        for (;;) {
            int32_t k = GP4_ARRAY(int32_t, 0x00a5eb10)[i];
            if (k != saved) {
                gp4::Regs c{};
                c.eax = (uint32_t)k;
                c.edx = (uint32_t)saved;
                c.ecx = (uint32_t)(uintptr_t)self;
                gp4::call_regs(0x0044d440, c);          // D3DStateCache_Flush(self)
                self->Device08->DrawPrimitive(4, (uint32_t)ebx, (uint32_t)(n * 2));
                if (n != 0) {
                    saved = k;
                    update_texture(self, obj, saved);
                    ebx = b;
                    n = 0;
                    localA = i;
                }
            }
            ++n;
            ++i;
            b += 6;
            if ((uint32_t)i >= GP4_GLOBAL(uint32_t, 0x00a60668))
                break;
        }
        if (n != 0) {
            gp4::Regs c{};
            c.ecx = (uint32_t)(uintptr_t)self;
            gp4::call_regs(0x0044d440, c);              // D3DStateCache_Flush(self)
            self->Device08->DrawPrimitive(4, (uint32_t)(localA * 6), (uint32_t)(n * 2));
        }
    }

    GP4_GLOBAL(int32_t, 0x00a60664) = 0;
    GP4_GLOBAL(int32_t, 0x00a60668) = 0;
    int32_t r = gp4::thiscall_<0x0044d290, int>(self, 0x2f, 0);   // DeviceQueueRenderState
    if (count2 != 0)
        gp4_store_caller_slot(reinterpret_cast<int32_t*>(gp4_frame_base() + 8), b);
    return (r & ~0xff) | 1;                        // the original's mov al, 1
}
GP4_IMPL(0x004a7d20, FUN_004a7d20, "cdecl(ptr[0x2500]:{0x04:ptr[0x40]:{0x24:ptr[0x800]:{0x38*8/0x4c:u32{=0,0x40,0x80}}},0x08:ptr[16]:com=IDirect3DDevice8,0x34*8/4:i32{=0,1,2},0x8c:i32{=0,1,2,3},0x44a:u8{=0,0x80},0x434*256/1:i8[-1..1],0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*8/1:u8{0xff,0xff,0,1,2},0x58a:u8{=0xff,3},0x674*256/8:u32{=0,1},0xe74:u8[0..6],0xe78*256/4:u32{=0,1,2},0x1278*256/1:i8[-1..1],0x1378*256/4:u32{=0xffffffff,0,1,2},0x1778*256/8:u32{=0,1},0x177c*256/8:u8[0..7],0x177d*256/8:u8[0..31],0x1f78:u8[0..6],0x1f7c*8/4:u32{=0},0x1f9c*8/1:u8,0x1fa4:u8{=0,1},0x1fa8:u32{=0x00a5eac8,0x00a5ead0},0x1fac:u8{=0,1,0x80,0xff},0x1fb0:u32{=0,1},0x1fc0:i32{=0,0x1c}}) -> i32; gfields={0x00a5eb10*64/4:i32{=0xffffffff,0,1,2},0x00a5ec10*3/4:i32{=0xffffffff,0,1,2,3,4,5,6,7},0x00a5ec1c:nptr[0x28]:{0x24:ptr[0x150]:{0x18*4/0x4c:u32[1..4096],0x1c*4/0x4c:u32[1..4096]}},0x00a5ec20*1680/4:u32{=0,1,2,3},0x00a60660:ptr[16]:com=IDirect3DVertexBuffer8,0x00a60664:i32[0..1],0x00a60668:u32[0..8]}")
