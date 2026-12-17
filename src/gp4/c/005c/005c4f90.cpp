#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

// Scalar deleting destructor of Class_005fa228: runs the destructor body 0x005c4fb0 and, when bit 0 of
// the flags is set, frees the object (0x00446a60). Returns the object.
// FUNCTION: GP4 0x005c4f90
Class_005fa228* __fastcall FUN_005c4f90(Class_005fa228* self, void* /*edx*/, uint32_t flags) {
    gp4::thiscall_<0x005c4fb0, void>(self);
    if ((flags & 1u) != 0u) {
        gp4::cdecl_<0x00446a60, int>(self);
    }
    return self;
}
#define P_ "nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}, 0x1c:u32{=0x005cb680}}}"
#define L_ "nptr[0x40]:{0x2c:u32{=0}, 0x30:u32{=0}}"
#define H_ "nptr[0x40]:{0x2c:u32{=0}, 0x30:" L_ "}"
GP4_IMPL(0x005c4f90, FUN_005c4f90, "thiscall(ptr[0x3e0]:{0xd0*4/4:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x104:nptr[0x80]:{0:nptr[0x80]:{8:u32{=0}}, 0x3c:nptr[0x80]:{0:nptr[0x80]:{8:u32{=0}}, 0x3c:u32{=0}}}, 0x28c:" H_ ", 0x290:" H_ ", 0x2e4:" P_ ", 0x2e8:" P_ ", 0x2f0:" P_ ", 0x2f4:" P_ ", 0x2fc:" P_ ", 0x300:" P_ ", 0x308:" P_ ", 0x30c:" P_ ", 0x314:" P_ ", 0x318:" P_ ", 0x320:" P_ ", 0x324:" P_ ", 0x32c:" P_ ", 0x330:" P_ ", 0x338:" P_ ", 0x33c:" P_ ", 0x344:" P_ ", 0x348:" P_ "}, u32{=0,1,2,3}) -> u32; globals=layout=d3ddev_00b2e808; comfail=off")
