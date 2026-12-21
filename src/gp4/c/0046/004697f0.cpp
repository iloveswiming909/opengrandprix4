#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define DAT_005f0518 GP4_GLOBAL(float, 0x005f0518)
#define DAT_009fb348 GP4_GLOBAL(uint32_t, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(uint32_t, 0x009fb3e4)
#define DAT_009fa964 GP4_GLOBAL(uint32_t, 0x009fa964)

#pragma pack(push, 1)
struct Unknown_4697f0 {
    uint8_t Unknown00[0x64];
    float Matrix64[16];       // +0x64: SetTransform source on the TexB0 == -1 path
    float ScaleA4;            // +0xa4: folded into the queued colour via __ftol
    uint8_t UnknownA8[8];
    int32_t TexB0;            // +0xb0: texture-slot index or -1
};
#pragma pack(pop)

// ecx = render-state cache block (DAT_009fb3e4) for every queueing callee.
static void QRS_004697f0(gp4::Regs& c, uint32_t idx, uint32_t val) {
    uint32_t a[2] = { idx, val };
    c.ecx = DAT_009fb3e4;
    gp4_call_regs_stdcall(0x0044d290, &c, a, 2);
}
static void TSS_004697f0(gp4::Regs& c, uint32_t stage, uint32_t state, uint32_t val) {
    uint32_t a[3] = { stage, state, val };
    c.ecx = DAT_009fb3e4;
    gp4_call_regs_stdcall(0x0044d310, &c, a, 3);
}

// Texture-slot table: [DAT_009fb348 + 0x24] -> records of stride 0x4c, +0x38 = id.
static int32_t SlotTex38_4697f0(int32_t slot) {
    uint32_t table = *(uint32_t*)(DAT_009fb348 + 0x24);
    return *(int32_t*)(table + 0x38 + slot * 0x4c);
}

// Dirty-check idiom on the cache block: cache slot 0 uses +0x1f80/+0x1f9d,
// slot 1 uses +0x1f84/+0x1f9e; +0x1fa4 is the shared pending flag.
static void CacheTex_4697f0(uint32_t rstate, int slot, int32_t texid) {
    uint8_t* r = (uint8_t*)rstate;
    if (*(int8_t*)(r + 0x1f9d + slot) < 0 || *(int32_t*)(r + 0x1f80 + slot * 4) != texid) {
        *(int32_t*)(r + 0x1f80 + slot * 4) = texid;
        *(uint8_t*)(r + 0x1f9d + slot) = 1;
        *(uint8_t*)(r + 0x1fa4) = 1;
    }
}

// FUNCTION: GP4 0x004697f0
void __fastcall FUN_004697f0(Unknown_4697f0* self, void* /*edx*/, int32_t tex, int32_t arg8) {
    (void)arg8;
    if (tex == -1) {
        CacheTex_4697f0(DAT_009fb3e4, 0, 0);
    } else {
        CacheTex_4697f0(DAT_009fb3e4, 0, SlotTex38_4697f0(tex));
    }

    gp4::x87::Ext bright = gp4::x87::ext_f32(self->ScaleA4)
        * gp4::x87::ext_f32(DAT_005f0518)
        * gp4::x87::ext_f32(DAT_005f0448);
    gp4::Regs f = {};
    f.st_in = 1;
    gp4::x87::set_in_st(f, 0, bright);
    gp4::call_regs(0x005daabc, f);              // __ftol
    uint32_t b = f.eax;
    uint32_t col = ((b << 8 | b) << 8 | b) << 8 | b;

    gp4::Regs c = {};
    c.eflags = 0x202;
    QRS_004697f0(c, 0x3c, col);
    QRS_004697f0(c, 0xe, 1);
    QRS_004697f0(c, 0x8e, 0);
    if (self->TexB0 == -1) {
        QRS_004697f0(c, 0x8f, 0);
        IDirect3DDevice8* dev = *(IDirect3DDevice8**)(DAT_009fb3e4 + 8);
        dev->SetTransform(0x11, (const D3DMATRIX*)self->Matrix64);
        TSS_004697f0(c, 1, 0x18, 2);
        TSS_004697f0(c, 1, 0xb, 1);
        TSS_004697f0(c, 0, 0xd, 1);
        TSS_004697f0(c, 0, 0xe, 1);
        TSS_004697f0(c, 0, 0x19, 1);
        TSS_004697f0(c, 1, 0xd, 1);
        TSS_004697f0(c, 1, 0xe, 3);
        TSS_004697f0(c, 1, 0x19, 1);
    } else {
        uint32_t mtx[16];
        const uint32_t* src = (const uint32_t*)(DAT_009fb3e4 + 0x2420);
        for (int i = 0; i < 16; ++i) mtx[i] = src[i];
        mtx[12] = 0;
        mtx[13] = 0;
        mtx[14] = 0;
        TSS_004697f0(c, 1, 0xb, 0x30001);
        QRS_004697f0(c, 0x8f, 1);
        IDirect3DDevice8* dev = *(IDirect3DDevice8**)(DAT_009fb3e4 + 8);
        dev->SetTransform(0x11, (const D3DMATRIX*)mtx);
        TSS_004697f0(c, 1, 0x18, 3);
        int32_t t2 = self->TexB0 == -1 ? 0 : SlotTex38_4697f0(self->TexB0);
        CacheTex_4697f0(DAT_009fb3e4, 0, t2);
        TSS_004697f0(c, 0, 0xd, 1);
        TSS_004697f0(c, 0, 0xe, 1);
        TSS_004697f0(c, 0, 0x19, 1);
        TSS_004697f0(c, 1, 0xd, 2);
        TSS_004697f0(c, 1, 0xe, 2);
        TSS_004697f0(c, 1, 0x19, 2);
        QRS_004697f0(c, 0x80, 0);
        QRS_004697f0(c, 0x81, 0);
    }
    if (DAT_009fa964 == 0) {
        TSS_004697f0(c, 0, 2, 2);
        TSS_004697f0(c, 0, 1, 4);
        TSS_004697f0(c, 0, 3, 0);
        TSS_004697f0(c, 0, 5, 2);
        TSS_004697f0(c, 0, 4, 4);
        TSS_004697f0(c, 0, 6, 3);
        TSS_004697f0(c, 1, 2, 2);
        TSS_004697f0(c, 1, 1, 7);
        TSS_004697f0(c, 1, 3, 1);
        TSS_004697f0(c, 1, 5, 2);
        TSS_004697f0(c, 1, 4, 2);
        TSS_004697f0(c, 1, 6, 0);
    } else {
        TSS_004697f0(c, 0, 2, 2);
        TSS_004697f0(c, 0, 1, 4);
        TSS_004697f0(c, 0, 3, 0);
        TSS_004697f0(c, 0, 5, 2);
        TSS_004697f0(c, 0, 4, 4);
        TSS_004697f0(c, 0, 6, 3);
        TSS_004697f0(c, 1, 2, 1);
        TSS_004697f0(c, 1, 1, 0x12);
        TSS_004697f0(c, 1, 3, 2);
        TSS_004697f0(c, 1, 5, 1);
        TSS_004697f0(c, 1, 4, 2);
    }
    TSS_004697f0(c, 2, 1, 1);
    TSS_004697f0(c, 2, 4, 1);
    CacheTex_4697f0(DAT_009fb3e4, 1, 0);
}
GP4_IMPL(0x004697f0, FUN_004697f0, "thiscall(ptr[0x100]:{*bytes, 0x64*16/4:f32, 0xa4:f32, 0xb0:i32[-1..8]}, i32[-1..8], i32) -> void; gfields={0x009fb3e4:ptr[0x2460]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0xe74:u8, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f80:i32{=0,1,2}, 0x1f84:i32{=0,1,2}, 0x1f9d:u8{0,1,0xff}, 0x1f9e:u8{0,1,0xff}, 0x1fa4:u8, 0x2420*16/4:f32}, 0x009fb348:ptr[0x28]:{0x24:ptr[0x400]:{0x38*9/0x4c:i32{=0,1,2}}}, 0x009fa964:u32{=0,1}}")
