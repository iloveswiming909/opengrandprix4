#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457060 {
    uint8_t Unknown00[0x1ac];
    void* Device1ac;
    uint32_t Count1b0;
    uint8_t* Records1b4;   // 0x34-byte records, +0x10 = index into Records1f0
    uint8_t Unknown1b8[8];
    uint8_t* Records1c0;   // 0x94-byte records, 0x40-byte block at +0x4c, flag at +0x90
    uint8_t Unknown1c4[0x20];
    uint32_t* Clear1e4;
    uint32_t ClearCount1e8;
    uint32_t Count1ec;
    uint8_t* Records1f0;   // 0x1cc-byte records
    uint8_t Unknown1f4[4];
    uint8_t Flag1f8;
    uint8_t Unknown1f9[3];
    uint32_t Index1fc;
};
#pragma pack(pop)

// FUNCTION: GP4 0x00457060
void __fastcall FUN_00457060(Unknown_00457060* self, void* /*edx*/, uint32_t index, const uint32_t* block, char flag) {
    if (self->Records1b4 == 0) {
        return;
    }
    if (index == 0xffffffffu) {
        for (uint32_t n = 0; n < self->ClearCount1e8; n++) {
            self->Clear1e4[n] = 0;
        }
    }
    uint32_t state;
    if (block == 0) {
        gp4::thiscall_<0x00457e70, int>(self, 0xffffffffu, 0);
        uint32_t sel;
        if (self->Flag1f8 != 0) {
            sel = self->Index1fc;
        } else {
            if (index == 0xffffffffu) goto loop;
            sel = index;
        }
        const uint32_t* src = (const uint32_t*)(self->Records1c0 + sel * 0x94 + 0x4c);
        uint32_t* dst = &GP4_GLOBAL(uint32_t, 0x009fb3a0);
        for (int i = 0; i < 16; i++) dst[i] = src[i];
        state = self->Records1c0[sel * 0x94 + 0x90] != 0 ? 1 : 0;
    } else {
        uint32_t* dst = &GP4_GLOBAL(uint32_t, 0x009fb3a0);
        for (int i = 0; i < 16; i++) dst[i] = block[i];
        state = flag != 0 ? 1 : 0;
    }
    gp4::thiscall_<0x0044d290, int>(self->Device1ac, 0x8f, state);
    if (index != 0xffffffffu) {
        uint8_t* rec = index < self->Count1b0 ? self->Records1b4 + index * 0x34 : 0;
        uint32_t k = *(uint32_t*)(rec + 0x10);
        if (k == 0xffffffffu) return;
        gp4::thiscall_<0x00467e20, int>(self->Records1f0 + k * 0x1cc, index);
        return;
    }
loop:
    for (uint32_t i = 0; i < self->Count1ec; i++) {
        gp4::thiscall_<0x00467e20, int>(self->Records1f0 + i * 0x1cc, 0xffffffffu);
    }
}
GP4_IMPL(0x00457060, FUN_00457060, "thiscall(ptr[0x200]:{0x1ac:ptr[0xe80]:{0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0xe74:u8}, 0x1b0:u32{=4}, 0x1b4:nptr[0x100]:{0x10*4/0x34:i32{=0,1,0xffffffff}}, 0x1c0:ptr[0x280]:bytes, 0x1e4:ptr[0x40]:bytes, 0x1e8:u32[0..16], 0x1ec:u32[0..2], 0x1f0:ptr[0x400]:{0x170*2/0x1cc:u32{=0}}, 0x1f8:u8{=0,1}, 0x1fc:u32[0..3]}, i32{=0xffffffff,0,1,2,3}, nptr[0x40]:bytes, i32) -> void")
