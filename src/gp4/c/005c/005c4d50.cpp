#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

// Constructor of Class_005fa228 (size 0x3e0, built by the factory MenuElement_Create 0x005c0540): runs the
// base constructor 0x005ce0c0, the embedded member constructors, constructs the nine 12-byte holders at
// +0x2e4 through the CRT vector constructor iterator 0x005dbb2e (ctor 0x005c48f0, dtor 0x005ae990), the
// member at +0x350, stores the vtable 0x005fa228, initialises its own fields and resets each holder
// (0x005c4d00). Fields the header leaves as padding are reached with GP4_FIELD.
// FUNCTION: GP4 0x005c4d50
int32_t __fastcall Class_005fa228_Ctor(Class_005fa228* self, void* /*edx*/) {
    gp4::thiscall_<0x005ce0c0, int>(self);
    gp4::thiscall_<0x005cd290, uint32_t>(&self->member_128);
    gp4::thiscall_<0x005cd290, uint32_t>(&self->member_168);
    gp4::thiscall_<0x005bc2e0, int>(&self->member_1a8);
    gp4::thiscall_<0x005bc2e0, int>(&self->member_1d4);
    gp4::thiscall_<0x005bc2e0, int>(&self->member_200);
    gp4::thiscall_<0x005bc2e0, int>(&self->member_22c);
    gp4::thiscall_<0x005bc2e0, int>(&self->member_260);
    uint8_t* holders = reinterpret_cast<uint8_t*>(self) + 0x2e4;
    gp4::stdcall_<0x005dbb2e, int>(holders, 0xc, 9, 0x005c48f0, 0x005ae990);
    gp4::thiscall_<0x005cc800, int>(&self->member_350);
    self->vtable = reinterpret_cast<const void*>(0x005fa228);

    GP4_FIELD(uint32_t, self, 0x28c) = 0;
    GP4_FIELD(uint32_t, self, 0x290) = 0;
    GP4_FIELD(uint32_t, self, 0x388) = 0;
    GP4_FIELD(uint32_t, self, 0x38c) = 0;
    GP4_FIELD(uint32_t, self, 0x390) = 1;
    GP4_FIELD(uint32_t, self, 0x394) = 1;
    GP4_FIELD(float, self, 0x294) = 1.0f;
    GP4_FIELD(float, self, 0x29c) = 1.0f;
    GP4_FIELD(float, self, 0x298) = 0.0f;
    GP4_FIELD(float, self, 0x2a0) = 0.0f;
    GP4_FIELD(uint32_t, self, 0x2d4) = 0;
    GP4_FIELD(uint32_t, self, 0x2dc) = 0;
    GP4_FIELD(uint32_t, self, 0x2d8) = 0;
    GP4_FIELD(uint32_t, self, 0x2e0) = 0;
    GP4_FIELD(uint32_t, self, 0x2c4) = 0;
    GP4_FIELD(uint32_t, self, 0x2cc) = 0;
    GP4_FIELD(uint32_t, self, 0x2c8) = 0;
    GP4_FIELD(uint32_t, self, 0x2d0) = 0;
    GP4_FIELD(float, self, 0x2ac) = 1.0f;
    GP4_FIELD(float, self, 0x2b8) = 1.0f;
    GP4_FIELD(float, self, 0x2b0) = 0.0f;
    GP4_FIELD(float, self, 0x2bc) = 0.0f;
    GP4_FIELD(float, self, 0x2b4) = 1.0f;
    GP4_FIELD(float, self, 0x2c0) = 1.0f;
    GP4_FIELD(uint32_t, self, 0x374) = 0;
    self->field_38 = 0;
    self->field_3a0 = 0;
    self->field_3a4 = 0;
    GP4_FIELD(float, self, 0x384) = 1.0f;
    GP4_FIELD(float, self, 0x3d0) = 1.0f;
    GP4_FIELD(float, self, 0x3d4) = 1.0f;
    GP4_FIELD(float, self, 0x3d8) = 1.0f;
    GP4_FIELD(float, self, 0x3dc) = 1.0f;
    GP4_FIELD(uint8_t, self, 0x378) = 0;
    self->field_380 = 0;
    for (int i = 0; i < 8; ++i) {
        GP4_FIELD(uint32_t, self, 0x3ac + i * 4) = 0;
    }
    GP4_FIELD(uint32_t, self, 0x37c) = 0;
    GP4_FIELD(uint32_t, self, 0x124) = 0;
    uint8_t* text115 = reinterpret_cast<uint8_t*>(self) + 0x115;
    uint8_t* text10c = reinterpret_cast<uint8_t*>(self) + 0x10c;
    *text115 = 0;
    GP4_FIELD(uint8_t, self, 0x114) = 0;
    *text10c = 0;
    GP4_FIELD(uint32_t, self, 0x104) = 0;
    GP4_FIELD(uint8_t, self, 0x383) = 1;
    GP4_FIELD(uint8_t, self, 0x3cc) = 1;
    GP4_FIELD(uint8_t*, self, 0x120) = text115;
    GP4_FIELD(uint8_t*, self, 0x108) = text10c;

    for (int i = 0; i < 9; ++i) {
        gp4::thiscall_<0x005c4d00, int>(holders + i * 0xc);
    }
    return reinterpret_cast<int32_t>(self);
}
GP4_IMPL(0x005c4d50, Class_005fa228_Ctor, "thiscall(ptr[0x3e8]:bytes) -> i32")
