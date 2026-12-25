#include <gp4/gp4.h>
#include <gp4/x87.h>

#define g_apGuiControlById GP4_ARRAY(uint8_t*, 0x00b3d52c)

#pragma pack(push, 1)
struct Unknown_005d5440 {
    uint8_t Unknown00[0x84];
    float Value84;
    float Value88;
    uint8_t Unknown8c[0x94];
    uint8_t Sub120[0x48];
    int32_t Index168;
    uint8_t Unknown16c[4];
    int32_t Flag170;
    float Value174;
    uint8_t Unknown178[0x20];
    int32_t Value198;
    int32_t Value19c;
    uint8_t Unknown1a0[8];
    float Value1a8;
    float Value1ac;
    uint8_t Unknown1b0[4];
    float Value1b4;
    float Value1b8;
    float Value1bc;
};
#pragma pack(pop)

// Recomputes the split offset at +0x174 as -(ctrl[0x110|0x114] / (+0x1b8 - +0x1b4) * +0x1bc),
// picking the control's +0x110 when +0x170 is 1 else +0x114 (the control comes from
// g_apGuiControlById[+0x168]); refreshes via 0x005d50e0 and forwards +0x198/+0x19c to the
// embedded member at +0x120 (0x005cd400). eax is that call's return.
// FUNCTION: GP4 0x005d5440
int32_t __fastcall FUN_005d5440(Unknown_005d5440* self, void* /*edx*/) {
    gp4::x87::Ext diff = gp4::x87::ext_f32(self->Value1b8) - gp4::x87::ext_f32(self->Value1b4);
    uint8_t* control = g_apGuiControlById[self->Index168];
    float num = self->Flag170 == 1 ? GP4_FIELD(float, control, 0x110)
                                 : GP4_FIELD(float, control, 0x114);
    self->Value174 = gp4::x87::narrow_f32(
        gp4::x87::fchs(gp4::x87::ext_f32(num) / diff * gp4::x87::ext_f32(self->Value1bc)));
    gp4::thiscall_<0x005d50e0, void>(self);
    return gp4::thiscall_<0x005cd400, int32_t>(self->Sub120, self->Value198, self->Value19c);
}
GP4_IMPL(0x005d5440, FUN_005d5440,
         "thiscall(ptr[0x1c0]:{0x84:f32, 0x88:f32, 0x168:i32[0..3], 0x170:i32{=0,1,2}, 0x174:f32, 0x198:i32{=0,1}, 0x19c:i32{=0,1}, 0x1a8:f32, 0x1ac:f32, 0x1b4:f32, 0x1b8:f32, 0x1bc:f32}) -> i32; gfields={0x00b3d52c*4/4:ptr[0x120]:{0x110:f32, 0x114:f32}}")
