#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bc2b0 { uint8_t Unknown00[0x28]; uint8_t Flag28; };
#pragma pack(pop)

// When the byte at +0x28 is set, calls 0x005b4500(0xc, 0, 0, 0, 0) and clears the byte.
// FUNCTION: GP4 0x005bc2b0
void __fastcall FUN_005bc2b0(Unknown_005bc2b0* self, void* /*edx*/) {
    if (self->Flag28 != 0) {
        gp4::cdecl_<0x005b4500, void>(0xc, 0, 0, 0, 0);
        self->Flag28 = 0;
    }
}
GP4_IMPL(0x005bc2b0, FUN_005bc2b0, "thiscall(ptr[0x40]:{0x28:u8{=0,1}}) -> void")
