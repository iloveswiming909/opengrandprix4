#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005c54e0 {
    uint8_t Unknown00[0x3ac];
    int32_t ControlId3ac;
    int32_t ControlId3b0;
};
#pragma pack(pop)

#define g_apGuiControlById GP4_ARRAY(void*, 0x00b3d52c)
#define DAT_005fa2a8 GP4_GLOBAL(float, 0x005fa2a8)

// Passes a scaled step to the control at +0x3ac (when the flag is set and that id is non-zero), else
// the negated step to the control at +0x3b0, through 0x005d4c80.
// FUNCTION: GP4 0x005c54e0
uint8_t __fastcall FUN_005c54e0(Unknown_005c54e0* self, void* /*edx*/, int32_t amount, char up) {
    using namespace gp4::x87;
    if (up != 0 && self->ControlId3ac != 0) {
        gp4::thiscall_<0x005d4c80, void>(g_apGuiControlById[self->ControlId3ac],
                                         narrow_f32(ext_i32(amount) * ext_f32(DAT_005fa2a8)));
        return 1;
    }
    if (self->ControlId3b0 != 0) {
        gp4::thiscall_<0x005d4c80, void>(g_apGuiControlById[self->ControlId3b0],
                                         narrow_f32(fchs(ext_i32(amount) * ext_f32(DAT_005fa2a8))));
    }
    return 1;
}
GP4_IMPL(0x005c54e0, FUN_005c54e0, "thiscall(ptr[0x3c0]:{0x3ac:u32[0..3], 0x3b0:u32[0..3]}, i32[-100000..100000], i32{=0,1,0x100}) -> u8; gfields={0x00b3d52c*4/4:ptr[0x220]:{0x84:f32[0..40], 0x88:f32[0..40], 0x160:nptr[0x120]:{0x11c:u32{=0,1}}, 0x164:nptr[0x120]:{0x11c:u32{=0,1}}, 0x170:u32{=0,1}, 0x174:f32{=-1.0,0.5,2.0}, 0x198:i32, 0x19c:i32, 0x1a8:f32[0..8], 0x1ac:f32[0..8], 0x1b4:f32{=-1.0,0.0,1.0}, 0x1b8:f32{=-2.0,0.5,3.0}, 0x1bc:f32{=-1.0,0.0,2.0}, 0x1d9:u8{=0,1}}}")
