#include <gp4/gp4.h>

// Runs 0x005cd720 on the two sub-objects at +0xe0 and +0x120.
// FUNCTION: GP4 0x005d4c60
void __fastcall FUN_005d4c60(uint8_t* self, void* /*edx*/) {
    gp4::thiscall_<0x005cd720, void>(self + 0xe0);
    gp4::thiscall_<0x005cd720, void>(self + 0x120);
}
GP4_IMPL(0x005d4c60, FUN_005d4c60, "thiscall(ptr[0x200]:{0xe0*4/4:nptr[0x20]:{0*4/4:ptr[0x20]:{8:u32{=0x0046b3c0}}}, 0x120*4/4:nptr[0x20]:{0*4/4:ptr[0x20]:{8:u32{=0x0046b3c0}}}}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e5b4:u32{=0}}")
