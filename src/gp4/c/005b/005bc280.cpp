#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bc280 { uint8_t Unknown00[0x20]; int32_t State20; uint8_t Unknown24[4]; uint8_t Flag28; };
#pragma pack(pop)

// Unless the state at +0x20 is 10000 or the flag at +0x28 is set, calls 0x005b4500(0xb, 0, 0, 0, 0) and sets the flag.
// FUNCTION: GP4 0x005bc280
void __fastcall FUN_005bc280(Unknown_005bc280* self, void* /*edx*/) {
    if (self->State20 != 10000 && self->Flag28 == 0) {
        gp4::cdecl_<0x005b4500, void>(0xb, 0, 0, 0, 0);
        self->Flag28 = 1;
    }
}
GP4_IMPL(0x005bc280, FUN_005bc280, "thiscall(ptr[0x40]:{0x20:i32{=0,10000}, 0x28:u8{=0,1}}) -> void")
