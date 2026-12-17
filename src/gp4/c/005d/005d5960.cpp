#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Scalar deleting destructor of the class with vtable 0x005fa958: runs the destructor body 0x005d5980
// and, when bit 0 of the argument is set, frees the object (0x00446a60). Returns the object.
// FUNCTION: GP4 0x005d5960
Class_005fa958* __fastcall FUN_005d5960(Class_005fa958* self, void* /*edx*/, uint32_t flags) {
    gp4::thiscall_<0x005d5980, void>(self);
    if ((flags & 1u) != 0u) {
        gp4::cdecl_<0x00446a60, int>(self);
    }
    return self;
}
#define H_ "nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}"
#define V_ "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
#define MB_(b, d0, o158, o15c, o170, o138, o5cc, o174) \
    b ":" V_ ", " d0 ":" H_ ", " o15c ":u8{=0}, " o158 ":nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:" V_ ", 0x604:" V_ ", 0xbe4:" V_ ", 0x11c4:" V_ ", 0x17a4:" V_ "}, " \
    o170 ":u32{=0}, " o138 ":u32{=0}, " o5cc ":u32{=0}, " o174 ":nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:u32{=0}}}"
GP4_IMPL(0x005d5960, FUN_005d5960,
    "thiscall(ptr[0x2000]:{0xd0:" H_ ", 0xe0*4/4:nptr[0x20]:{0*4/4:ptr[0x20]:{8:u32{=0x0046b3c0}}}, 0x120*4/4:nptr[0x20]:{0*4/4:ptr[0x20]:{8:u32{=0x0046b3c0}}}, "
    MB_("0x160", "0x230", "0x2b8", "0x2bc", "0x2d0", "0x298", "0x72c", "0x2d4") ", "
    MB_("0x740", "0x810", "0x898", "0x89c", "0x8b0", "0x878", "0xd0c", "0x8b4") ", "
    MB_("0xd20", "0xdf0", "0xe78", "0xe7c", "0xe90", "0xe58", "0x12ec", "0xe94") ", "
    MB_("0x1300", "0x13d0", "0x1458", "0x145c", "0x1470", "0x1438", "0x18cc", "0x1474") ", "
    MB_("0x18e0", "0x19b0", "0x1a38", "0x1a3c", "0x1a50", "0x1a18", "0x1eac", "0x1a54")
    "}, u32{=0,1}) -> u32; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e5b4:u32{=0}}")
