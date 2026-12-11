#include <gp4/gp4.h>

#pragma pack(push, 1)
struct WheelShaderLayout {
    const void* vtable;      // 0x00
    uint8_t byte04;
    uint8_t byte05;
    uint8_t pad06[2];
    uint32_t value08;
    uint32_t value0c;
    uint32_t value10;
    const char* name;        // 0x14
    uint8_t pad18[0x48];
    int32_t value60;
    uint8_t pad64[0x40];
    uint32_t value_a4;
    int32_t value_a8;
    uint32_t value_ac;
    int32_t value_b0;
    uint8_t byte_b4;
};
#pragma pack(pop)

// Wheel shader constructor: runs the CGP4Shader constructor 0x0045eeb0, sets the vtable 0x005f0728,
// the shader name "CGP4WheelShader[Shaded multi texture]" and its constants, and clears nine globals.
// Returns this.
// FUNCTION: GP4 0x004694d0
WheelShaderLayout* __fastcall CGP4WheelShader_Constructor(WheelShaderLayout* self) {
    gp4::thiscall_<0x0045eeb0, int>(self);
    self->byte04 = 2;
    self->byte05 = 2;
    self->vtable = reinterpret_cast<const void*>(0x005f0728);
    self->value60 = -1;
    self->value_a8 = -1;
    self->value_b0 = -1;
    self->value08 = 0x220;
    self->value0c = 0x252;
    self->name = GP4_ARRAY(const char, 0x0063f6f0);
    self->value10 = 0x2c;
    self->value_a4 = 0x3f800000;
    self->value_ac = 0;
    self->byte_b4 = 0;
    GP4_GLOBAL(uint32_t, 0x00a035ac) = 0;
    GP4_GLOBAL(uint32_t, 0x00a035a8) = 0;
    GP4_GLOBAL(uint32_t, 0x00a035a4) = 0;
    GP4_GLOBAL(uint32_t, 0x00a035a0) = 0;
    GP4_GLOBAL(uint32_t, 0x00a0359c) = 0;
    GP4_GLOBAL(uint32_t, 0x00a03598) = 0;
    GP4_GLOBAL(uint32_t, 0x00a03594) = 0;
    GP4_GLOBAL(uint32_t, 0x00a03590) = 0;
    GP4_GLOBAL(uint32_t, 0x00a035b0) = 0;
    return self;
}
GP4_IMPL(0x004694d0, CGP4WheelShader_Constructor, "thiscall(ptr[0x100]:bytes) -> u32")
