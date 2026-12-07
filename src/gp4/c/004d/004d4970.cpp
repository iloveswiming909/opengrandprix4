#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a7b20 {
    uint32_t Vptr00;
};
#pragma pack(pop)

// Scalar deleting destructor: runs the destructor body 0x004d4990 and, when bit 0 of the argument is
// set, frees the object itself (0x00446a60 = HeapFree on the process heap). Returns the object.
// FUNCTION: GP4 0x004d4970
Unknown_005a7b20* __fastcall FUN_004d4970(Unknown_005a7b20* self, void* /*edx*/, uint32_t flags)
{
    gp4::thiscall_<0x004d4990, void>(self);
    if ((flags & 1u) != 0u) {
        gp4::cdecl_<0x00446a60, int>(self);
    }
    return self;
}
GP4_IMPL(0x004d4970, FUN_004d4970, "thiscall(ptr[0x20]:{8:ptr[0x40]:bytes, 0xc:ptr[0x40]:bytes}, u32{=0,1,2,3}) -> u32")
