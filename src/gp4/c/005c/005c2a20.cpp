#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c2a20 {
    uint8_t Unknown00[4];
    uint32_t Field04;
    uint32_t Field08;
    uint8_t Unknown0c[0xc];
    uint32_t Field18;
    uint32_t Field1c;
    uint8_t Field20;
    uint8_t Unknown21[3];
    uint32_t Field24;
    uint32_t Field28;
    uint32_t Field2c;
    uint32_t Field30;
    uint32_t Field34;
    uint32_t Field38;
    uint8_t Unknown3c[0x1c];
    uint32_t Field58;
    uint32_t Field5c;
    uint8_t Unknown60[0x28];
    uint32_t Field88;
    uint32_t Field8c;
    uint32_t Field90;
    uint32_t Field94;
    uint32_t Field98;
    uint32_t Field9c;
    uint32_t FieldA0;
    uint8_t UnknownA4[8];
    uint32_t FieldAc;
    uint32_t FieldB0;
    uint8_t UnknownB4[8];
    uint32_t FieldBc;
    uint32_t FieldC0;
    uint32_t FieldC4;
    uint32_t FieldC8;
    uint8_t UnknownCc[8];
    uint32_t FieldD4;
    uint32_t FieldD8;
    uint32_t FieldDc;
    uint32_t FieldE0;
    uint32_t FieldE4;
    uint32_t FieldE8;
    uint32_t FieldEc;
};
#pragma pack(pop)

// Resets the record to its initial state (all zero except +0xc4 = 1 and +0xc8 = 100); returns this.
// FUNCTION: GP4 0x005c2a20
Unknown_005c2a20* __fastcall FUN_005c2a20(Unknown_005c2a20* self) {
    self->FieldE8 = 0;
    self->FieldEc = 0;
    self->Field04 = 0;
    self->Field08 = 0;
    self->Field18 = 0;
    self->Field1c = 0;
    self->Field28 = 0;
    self->Field2c = 0;
    self->Field30 = 0;
    self->Field34 = 0;
    self->Field38 = 0;
    self->Field24 = 0;
    self->Field58 = 0;
    self->Field5c = 0;
    self->Field88 = 0;
    self->Field90 = 0;
    self->Field8c = 0;
    self->Field94 = 0;
    self->Field98 = 0;
    self->Field9c = 0;
    self->FieldA0 = 0;
    self->FieldAc = 0;
    self->FieldB0 = 0;
    self->FieldBc = 0;
    self->FieldC0 = 0;
    self->FieldC4 = 1;
    self->FieldC8 = 100;
    self->FieldD4 = 0;
    self->FieldD8 = 0;
    self->FieldDc = 0;
    self->FieldE0 = 0;
    self->FieldE4 = 0;
    self->Field20 = 0;
    return self;
}
GP4_IMPL(0x005c2a20, FUN_005c2a20, "thiscall(ptr[0x100]:bytes) -> u32")
