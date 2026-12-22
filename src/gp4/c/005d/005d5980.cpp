#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Destructor body of the class with vtable 0x005fa958: stamps the vtable, runs 0x005d6560, destroys
// the five embedded Class_005fa138 members from last to first (0x005bd470), the two embedded
// members at +0x120 and +0xe0 (0x005ae990), then the base destructor body 0x005ce1a0.
// FUNCTION: GP4 0x005d5980
void __fastcall Class_005fa958_Destructor(Class_005fa958* self) {
    self->vtable = (const void*)0x005fa958;
    gp4::thiscall_<0x005d6560, void>(self);
    for (int i = 4; i >= 0; i--) {
        gp4::thiscall_<0x005bd470, void>(&self->member_160[i]);
    }
    gp4::thiscall_<0x005ae990, void>(&self->member_120);
    gp4::thiscall_<0x005ae990, void>(&self->member_0e0);
    gp4::thiscall_<0x005ce1a0, void>(self);
}
// Each embedded member: vptr with slot 0x1c, and the state 0x005bd470 walks (its accepted spec, rebased).
#define H_ "nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}"
#define V_ "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
#define MB_(b, d0, o158, o15c, o170, o138, o5cc, o174) \
    b ":" V_ ", " d0 ":" H_ ", " o15c ":u8{=0}, " o158 ":nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:" V_ ", 0x604:" V_ ", 0xbe4:" V_ ", 0x11c4:" V_ ", 0x17a4:" V_ "}, " \
    o170 ":u32{=0}, " o138 ":u32{=0}, " o5cc ":u32{=0}, " o174 ":nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:u32{=0}}}"
GP4_IMPL(0x005d5980, Class_005fa958_Destructor,
    "thiscall(ptr[0x2000]:{0xd0:" H_ ", 0xe0*4/4:nptr[0x20]:{0*4/4:ptr[0x20]:{8:u32{=0x0046b3c0}}}, 0x120*4/4:nptr[0x20]:{0*4/4:ptr[0x20]:{8:u32{=0x0046b3c0}}}, "
    MB_("0x160", "0x230", "0x2b8", "0x2bc", "0x2d0", "0x298", "0x72c", "0x2d4") ", "
    MB_("0x740", "0x810", "0x898", "0x89c", "0x8b0", "0x878", "0xd0c", "0x8b4") ", "
    MB_("0xd20", "0xdf0", "0xe78", "0xe7c", "0xe90", "0xe58", "0x12ec", "0xe94") ", "
    MB_("0x1300", "0x13d0", "0x1458", "0x145c", "0x1470", "0x1438", "0x18cc", "0x1474") ", "
    MB_("0x18e0", "0x19b0", "0x1a38", "0x1a3c", "0x1a50", "0x1a18", "0x1eac", "0x1a54")
    "}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e5b4:u32{=0}}")
