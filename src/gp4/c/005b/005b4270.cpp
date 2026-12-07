#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b4270 {
    uint32_t Vptr00;
};
#pragma pack(pop)

// Scalar deleting destructor: runs the destructor body 0x005b4290 and, when bit 0 of the argument is
// set, frees the object itself (0x00446a60 = HeapFree on the process heap). Returns the object.
// FUNCTION: GP4 0x005b4270
Unknown_005b4270* __fastcall FUN_005b4270(Unknown_005b4270* self, void* /*edx*/, uint32_t flags)
{
    gp4::thiscall_<0x005b4290, void>(self);
    if ((flags & 1u) != 0u) {
        gp4::cdecl_<0x00446a60, int>(self);
    }
    return self;
}
GP4_IMPL(0x005b4270, FUN_005b4270, "thiscall(ptr[0x20]:{0xc:nptr[0x10]:{0:ptr[0x40]:{0x2c:u32{=0x0046b3c0}}}}, u32{=0,1,2,3}) -> u32")
