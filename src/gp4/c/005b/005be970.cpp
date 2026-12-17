#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005be970 {
    uint8_t Unknown00[0x28]; uint32_t Value28; uint8_t Unknown2c[0x58];
    uint32_t Value84; uint32_t Value88; uint8_t Unknown8c[0xac];
    uint32_t Value138; uint32_t Value13c; uint8_t Unknown140[0x58];
    uint8_t Flag198; uint8_t Flag199; uint8_t Unknown19a[2];
    uint32_t Flags19c; int32_t Count1a0; uint32_t Value1a4; uint32_t Value1a8; uint32_t Value1ac;
    int32_t Value1b0; uint8_t Unknown1b4[8]; uint32_t Value1bc; uint8_t Unknown1c0[0x401];
    uint8_t Flag5c1;
};
#pragma pack(pop)

#define g_fontManager_addr 0x00b2ec28
#define DAT_00b2ec38 GP4_GLOBAL(uint32_t, 0x00b2ec38)

// Returns eax in the low half; callers also read edx (the high half), which the original leaves
// as the font scale dword, the callee's edx, or the flag sum.
// FUNCTION: GP4 0x005be970
uint64_t __fastcall FUN_005be970(Unknown_005be970* self, void* /*edx*/, uint32_t p2, uint32_t p3, uint32_t p4,
                                 uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10,
                                 uint32_t p11, uint32_t p12, uint32_t p13, uint32_t p14) {
    self->Value28 = p2;
    self->Flag198 = 0;
    if ((p13 & 0x10000) == 0) {
        self->Flag198 = 0;
        self->Flag5c1 = 0;
        self->Flag199 = 0;
    } else {
        p13 ^= 0x10000;
        self->Flag198 = 1;
        self->Flag199 = 1;
        self->Flag5c1 = 1;
    }
    self->Flags19c = p13;
    self->Value84 = p3;
    self->Value88 = p4;
    self->Count1a0 = 0;
    self->Value1ac = 0;
    self->Value1a4 = 0;
    self->Value1a8 = 0;
    self->Value138 = gp4::thiscall_<0x005b9740, uint32_t>((void*)g_fontManager_addr, p7, p8);
    self->Value13c = gp4::thiscall_<0x005b9740, uint32_t>((void*)g_fontManager_addr, p14, p8);
    uint32_t edxv = DAT_00b2ec38;
    self->Value1bc = edxv;
    if (p9 != 0) {
        edxv = (uint32_t)(gp4::thiscall_<0x005beaa0, uint64_t>(self, p9, p10, p11, p5, p6, p12) >> 32);
    }
    if (self->Flag198 != 0) {
        self->Flags19c |= 0x10000;
    }
    uint32_t sum = self->Value1b0 + self->Flags19c;
    if (self->Count1a0 <= 0) {
        return ((uint64_t)edxv << 32) | sum;
    }
    return ((uint64_t)sum << 32) | (uint32_t)(sum + 1 + self->Count1a0);
}
GP4_IMPL(0x005be970, FUN_005be970, "thiscall(ptr[0x5d0]:{*bytes, 0xf4:nptr[16]:com=IDirect3DVertexBuffer8, 0xfc:u32{=0}, 0x198:u8{=0,1}}, i32[0..3], f32{=0,10.5}, f32{=0,7.25}, f32{=1,20}, f32{=1,30}, ptr[4]:layout=fontname_00b2ec28, f32[0.25..4], nptr[32]:layout=fonttext_00b2ec28, u32, u32, u32, u32{=0,1,2,0x10000,0x10001}, ptr[4]:layout=fontname_00b2ec28) -> i64; globals=layout=fontmgr_00b2ec28+d3ddev_00b2e808")
