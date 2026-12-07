#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b2cb0 {
    uint32_t Vptr00;
};
#pragma pack(pop)

// Scalar deleting destructor: runs the destructor body 0x005b2cd0 and, when bit 0 of the argument is
// set, frees the object itself (0x00446a60 = HeapFree on the process heap). Returns the object.
// FUNCTION: GP4 0x005b2cb0
Unknown_005b2cb0* __fastcall FUN_005b2cb0(Unknown_005b2cb0* self, void* /*edx*/, uint32_t flags)
{
    gp4::thiscall_<0x005b2cd0, void>(self);
    if ((flags & 1u) != 0u) {
        gp4::cdecl_<0x00446a60, int>(self);
    }
    return self;
}
GP4_IMPL(0x005b2cb0, FUN_005b2cb0, "thiscall(ptr[0x280]:{0x10:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 4:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 8:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 0x18:ptr[0x20]:{0*4/4:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 4:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 8:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}}, 0x36:u16[0..3]}, u32{=0,1,2,3}) -> u32")
