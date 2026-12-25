#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d90e0 {
    uint8_t Unknown00[0x48];
    uint8_t* Unknown48;
};
#pragma pack(pop)

#define DAT_00a51fd8 GP4_ARRAY(uint8_t*, 0x00a51fd8)
#define DAT_00a955bc GP4_ARRAY(int32_t, 0x00a955bc)
#define DAT_00aa1b54 GP4_GLOBAL(uint8_t, 0x00aa1b54)

// For each of the 22 table entries that has both a car object and a non-zero 0x00a955bc entry, sets the
// enable byte of 13 of the object's slots (0x2a0 bytes apart from +0x2d4): to 1, or, when
// g_bCrewSys_TeamPitCrewMode is set, to the result of 0x0048e020(slot). It then writes the three bytes
// {0, 0, 0x3f} into the 0xa0-byte entry of the array at this+0x48.
// FUNCTION: GP4 0x004d90e0
void __fastcall FUN_004d90e0(Unknown_004d90e0* self) {
    for (int i = 0; i < 22; i++) {
        if (DAT_00aa1b54 != 0) {
            if (DAT_00a955bc[i] != 0 && DAT_00a51fd8[i] != 0) {
#define SLOT(offset, slot) \
    { \
        uint8_t value = gp4::thiscall_<0x0048e020, uint8_t>(DAT_00a51fd8[i], slot); \
        DAT_00a51fd8[i][offset] = value; \
    }
                SLOT(0x3214, 0x12)
                SLOT(0x3c94, 0x16)
                SLOT(0x41d4, 0x18)
                SLOT(0x3754, 0x14)
                SLOT(0x2254, 0xc)
                SLOT(0x24f4, 0xd)
                SLOT(0x2794, 0xe)
                SLOT(0x2a34, 0xf)
                SLOT(0x2cd4, 0x10)
                SLOT(0x17d4, 8)
                SLOT(0x1a74, 9)
                SLOT(0x1d14, 0xa)
                SLOT(0x1fb4, 0xb)
#undef SLOT
                self->Unknown48[i * 0xa0] = 0;
                self->Unknown48[i * 0xa0 + 1] = 0;
                self->Unknown48[i * 0xa0 + 2] = 0x3f;
            }
        } else {
            if (DAT_00a955bc[i] != 0 && DAT_00a51fd8[i] != 0) {
                DAT_00a51fd8[i][0x3214] = 1;
                DAT_00a51fd8[i][0x3c94] = 1;
                DAT_00a51fd8[i][0x41d4] = 1;
                DAT_00a51fd8[i][0x3754] = 1;
                DAT_00a51fd8[i][0x2254] = 1;
                DAT_00a51fd8[i][0x24f4] = 1;
                DAT_00a51fd8[i][0x2794] = 1;
                DAT_00a51fd8[i][0x2a34] = 1;
                DAT_00a51fd8[i][0x2cd4] = 1;
                DAT_00a51fd8[i][0x17d4] = 1;
                DAT_00a51fd8[i][0x1a74] = 1;
                DAT_00a51fd8[i][0x1d14] = 1;
                DAT_00a51fd8[i][0x1fb4] = 1;
                self->Unknown48[i * 0xa0] = 0;
                self->Unknown48[i * 0xa0 + 1] = 0;
                self->Unknown48[i * 0xa0 + 2] = 0x3f;
            }
        }
    }
}
GP4_IMPL(0x004d90e0, FUN_004d90e0, "thiscall(ptr[0x50]:{0x48:ptr[0xdc0]:bytes}) -> void; gfields={0x00aa1b54:u8{=0,1}, 0x00a955bc*22/4:u32{=0,1,1,1}, 0x00a51fd8*22/4:nptr[0x4400]:{0x2d4*25/0x2a0:u8{=0,1,0xff}, 0x414*24/0x2a0:u8{=0,1,1,0xff}, 0x408:u32{=0}, 0x6a8:u32[0..1], 0x948:u32[0..2], 0xbe8:u32[0..3], 0xe88:u32[0..4], 0x1128:u32[0..5], 0x13c8:u32[0..6], 0x1668:u32[0..7], 0x1908:u32[0..8], 0x1ba8:u32[0..9], 0x1e48:u32[0..10], 0x20e8:u32[0..11], 0x2388:u32[0..12], 0x2628:u32[0..13], 0x28c8:u32[0..14], 0x2b68:u32[0..15], 0x2e08:u32[0..16], 0x30a8:u32[0..17], 0x3348:u32[0..18], 0x35e8:u32[0..19], 0x3888:u32[0..20], 0x3b28:u32[0..21], 0x3dc8:u32[0..22], 0x4068:u32[0..23]}}")
