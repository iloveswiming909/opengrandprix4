#include <gp4/gp4.h>
#include <gp4/types/CGP4CarShadowShader.h>

#define DAT_009fb348 GP4_GLOBAL(uint32_t, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(uint32_t, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(uint32_t, 0x009fb3ec)
#define MAT_009fa500 GP4_ARRAY(uint32_t, 0x009fa500)

// ecx = render-state cache block (DAT_009fb3e4) for every queueing callee.
static void QRS_00449070(gp4::Regs& c, uint32_t idx, uint32_t val) {
    uint32_t a[2] = { idx, val };
    c.ecx = DAT_009fb3e4;
    gp4_call_regs_stdcall(0x0044d290, &c, a, 2);   // DeviceQueueRenderState
}
static void TSS_00449070(gp4::Regs& c, uint32_t grp, uint32_t idx, uint32_t val) {
    uint32_t a[3] = { grp, idx, val };
    c.ecx = DAT_009fb3e4;
    gp4_call_regs_stdcall(0x0044d310, &c, a, 3);   // D3DEngine_SetTextureStageState
}
// Device vtable call; args[] includes the device `this` as arg0.
static uint32_t VCALL_00449070(gp4::Regs& c, uint32_t slot, const uint32_t* args, uint32_t n) {
    gp4_call_regs_stdcall(*(uint32_t*)(*(uint32_t*)args[0] + slot), &c, args, n);
    return c.eax;
}
// Texture-slot cache at block+0x1f7c/0x1f9c; also marks block+0x1fa4.
static void TexCache_00449070(uint32_t v) {
    uint32_t b = DAT_009fb3e4;
    if (*(int8_t*)(b + 0x1f9c) < 0 || *(uint32_t*)(b + 0x1f7c) != v) {
        *(uint32_t*)(b + 0x1f7c) = v;
        *(uint8_t*)(b + 0x1f9c) = 1;
        *(uint8_t*)(b + 0x1fa4) = 1;
    }
}
// -1 index -> 0; else texture pointer field of record idx in the +0x24 table.
static uint32_t TexOf_00449070(int32_t idx) {
    if (idx == -1) {
        return 0;
    }
    return *(uint32_t*)(*(uint32_t*)(DAT_009fb348 + 0x24) + (uint32_t)idx * 0x4c + 0x38);
}

// Vtable slot 5 of CGP4CarShadowShader: installs this shader, resets the cached
// render-state/texture-stage state to the shadow defaults when the current
// shader changes, caches the single texture, then draws the accumulated 0x40-byte
// records with one DrawIndexedPrimitive (slot +0x11c on the device at block+8).
// FUNCTION: GP4 0x00449070
int32_t __fastcall CGP4CarShadowShader_Draw(CGP4CarShadowShader* self, void* edx_, int32_t* param_2,
                               int32_t param_3, uint32_t param_4) {
    (void)edx_;
    gp4::Regs c = {};
    c.eflags = 0x202;
    const uint32_t p4 = param_4 & 0xff;
    if (self->unk_5c <= p4) {
        return static_cast<int32_t>(p4);
    }
    DAT_009fb3ec = reinterpret_cast<uint32_t>(param_2);
    const uint32_t dev = DAT_009fb3e4;
    if (*(uint32_t*)(dev + 0x24a0) != reinterpret_cast<uint32_t>(self)) {
        *(uint32_t*)(dev + 0x24a0) = reinterpret_cast<uint32_t>(self);
        if (*(int8_t*)(dev + 0x1f9d) < 0 || *(uint32_t*)(dev + 0x1f80) != 0) {
            *(uint32_t*)(dev + 0x1f80) = 0;
            *(uint8_t*)(dev + 0x1f9d) = 1;
            *(uint8_t*)(dev + 0x1fa4) = 1;
        }
        QRS_00449070(c, 0xf, 0);
        QRS_00449070(c, 0x1b, 0);
        QRS_00449070(c, 7, 0);
        QRS_00449070(c, 0xe, 0);
        c.ecx = DAT_009fb3e4;
        gp4::call_regs(0x0044cb50, c);   // FUN_0044cb50
        TSS_00449070(c, 0, 0xb, 0);
        QRS_00449070(c, 0x2f, 0);
        QRS_00449070(c, 0x1d, 0);
        TSS_00449070(c, 0, 2, 2);
        TSS_00449070(c, 0, 1, 2);
        TSS_00449070(c, 0, 3, 0);
        TSS_00449070(c, 0, 5, 2);
        TSS_00449070(c, 0, 4, 2);
        TSS_00449070(c, 1, 1, 1);
        TSS_00449070(c, 1, 4, 1);
        TSS_00449070(c, 0, 0x18, 0);
        TSS_00449070(c, 1, 0x18, 0);
        for (int i = 0; i < 8; i++) {
            MAT_009fa500[i] = 0x3f800000;
        }
        for (int i = 8; i < 0x11; i++) {
            MAT_009fa500[i] = 0;
        }
        if ((*(uint8_t*)(dev + 0x1fac) & 0x80) != 0 ||
            *(uint32_t*)(dev + 0x1fa8) != 0x009fa500) {
            *(uint32_t*)(dev + 0x1fa8) = 0x009fa500;
            *(uint8_t*)(dev + 0x1fac) = 1;
        }
    }
    TexCache_00449070(TexOf_00449070(self->unk_60));
    if (param_3 != 0) {
        int32_t first = *reinterpret_cast<int32_t*>(DAT_009fb3ec + 0x2c);
        uint32_t total = 0;
        uint32_t mn = 0xffffffff;
        uint32_t mx = 0;
        int32_t* p = reinterpret_cast<int32_t*>(DAT_009fb3ec);
        int32_t n = param_3;
        do {
            total += static_cast<uint32_t>(p[0xc]);
            uint32_t v = static_cast<uint32_t>(p[0xd]);
            if (v < mn) {
                mn = v;
            }
            uint32_t endv = v + static_cast<uint32_t>(p[0xe]);
            if (mx < endv) {
                mx = endv;
            }
            p += 0x10;
            DAT_009fb3ec = reinterpret_cast<uint32_t>(p);
            n = n - 1;
        } while (n != 0);
        c.eax = reinterpret_cast<uint32_t>(p);
        c.edx = 0;
        c.ecx = DAT_009fb3e4;
        gp4::call_regs(0x0044d440, c);   // D3DStateCache_Flush
        uint32_t dev8 = *(uint32_t*)(DAT_009fb3e4 + 8);
        uint32_t a[6] = { dev8, 4, mn, mx - mn, static_cast<uint32_t>(first) * 3, total };
        VCALL_00449070(c, 0x11c, a, 6);  // IDirect3DDevice8::DrawIndexedPrimitive
        return static_cast<int32_t>(c.eax);
    }
    return static_cast<int32_t>(dev);
}
GP4_IMPL(0x00449070, CGP4CarShadowShader_Draw,
         "thiscall(ptr[0x70]:{0x5c:u32{=0,1,2,3}, 0x60:i32{=-1,0,1,2}}, ptr[0x80]:{0x2c:i32[0..4], 0x30*2/0x40:i32[0..300], 0x34*2/0x40:i32[0..300], 0x38*2/0x40:i32[0..300]}, i32{=0,1,2}, i32{=0,1,2,3}) -> i32; comfail=off; gfields={0x009fb3e4:ptr[0x24a4]:{8:ptr[0x10]:com=IDirect3DDevice8, 0x1f7c:u32{=0,0x1234,0x5678}, 0x1f80:u32{=0,0x1234}, 0x1f9c:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, 0x1fa4:u8{=0,1,0x80}, 0x1fa8:u32{=0x009fa500,0x1234}, 0x1fac:u8{=0,1,0x80}, 0x24a0:u32}, 0x009fb348:ptr[0x28]:{0x24:ptr[0xe0]:{0x38*3/0x4c:u32{=0,0x1234,0x5678}}}}")
