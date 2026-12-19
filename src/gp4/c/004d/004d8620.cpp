#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d8620_Tbl { uint8_t Unknown00[0x14]; uint32_t Kind14[256]; };
struct Unknown_004d8620 { uint8_t Unknown00[0x258]; Unknown_004d8620_Tbl* Tbl258; };
#pragma pack(pop)

// Maps the event kind at table[index] (and sub-code word at +0x3c) to a small code.
// FUNCTION: GP4 0x004d8620
uint8_t __fastcall FUN_004d8620(Unknown_004d8620* self, void* /*edx*/, uint32_t index) {
    uint32_t i = index & 0xff;
    Unknown_004d8620_Tbl* t = self->Tbl258;
    uint8_t r = 0;
    switch (t->Kind14[i]) {
    case 0x00: return 0;
    case 0x80: return 0xf;
    case 0xa0: return 1;
    case 0xb0: r = 2; break;
    case 0xc0: {
        int16_t sub = *(int16_t*)((uint8_t*)t + 0x3c + i * 2);
        if (sub >= 1 && sub <= 0xb) {
            return (uint8_t)(sub + 2);
        }
        break;
    }
    }
    return r;
}
GP4_IMPL(0x004d8620, FUN_004d8620, "thiscall(ptr[0x280]:{0x258:ptr[0x440]:{0x14*256/4:u32{=0,0x80,0xa0,0xb0,0xc0,0xc0,0xc0,0x100,1,2,3,4,5,6,7,8,9,10,11,12}}}, u32[0..0x1ff]) -> u8")
