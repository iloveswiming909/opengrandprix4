#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a94c0 { const uint32_t* Vptr00; uint8_t Unknown04[0x10]; uint32_t* Items14; uint8_t Unknown18[0x1e]; uint16_t Count36; uint8_t Unknown38[0x3c]; uint8_t Block74[0x8c]; uint32_t Args[9]; };
#pragma pack(pop)

// FUNCTION: GP4 0x005a94c0
int32_t __fastcall FUN_005a94c0(Unknown_005a94c0* self, void* /*edx*/) {
    gp4::thiscall_<0x005a9950, int32_t>(self, self->Args[0], self->Args[1], self->Args[2], self->Args[3], self->Args[4], self->Args[5], self->Args[6], self->Args[7], self->Args[8], (uint32_t)self->Block74);
    for (int32_t i = 0; i < (int32_t)self->Count36; i++) {
        uint32_t item = self->Items14[i];
        if (item != 0) {
            typedef int32_t(__fastcall * Slot)(Unknown_005a94c0*, void*, uint32_t);
            ((Slot)self->Vptr00[0xf4 / 4])(self, nullptr, item);
        }
    }
    return 0;
}
GP4_IMPL(0x005a94c0, FUN_005a94c0, "thiscall(ptr[0x130]:{0:ptr[0x100]:{0xf4:u32{=0x004cb030}}, 0x14:ptr[0x40]:u32{=0,0x11,0x22,0x33,0x44}, 0x36:u16[0..12]}) -> i32")
