#include <gp4/gp4.h>

// If *self is set: pushes a view rectangle taken from the floats at +0x84..+0x90 of `rect` on the view stack
// (0x005b9ea0), draws *self (0x005c4390) and pops the view (0x005b9fe0).
// FUNCTION: GP4 0x005c4710
void __fastcall FUN_005c4710(void** self, void* /*edx*/, void* rect) {
    if (*self != nullptr) {
        gp4::thiscall_<0x005b9ea0, void>(GP4_ARRAY(uint8_t, 0x00b475c8), GP4_FIELD(float, rect, 0x84),
                                         GP4_FIELD(float, rect, 0x88), GP4_FIELD(float, rect, 0x8c),
                                         GP4_FIELD(float, rect, 0x90), 0, 0, 0);
        gp4::thiscall_<0x005c4390, void>(*self);
        gp4::thiscall_<0x005b9fe0, void>(GP4_ARRAY(uint8_t, 0x00b475c8));
    }
}
GP4_IMPL(0x005c4710, FUN_005c4710, "thiscall(ptr[0x40]:{0:nptr[0x40]:{0xc:nptr[0x640]:{0x630:nptr[0x640]:{0x630:u32{=0}}}}}, ptr[0x100]:{0x84:f32[-30..120], 0x88:f32[-30..120], 0x8c:f32[0..900], 0x90:f32[0..900]}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8; comfail=off")
