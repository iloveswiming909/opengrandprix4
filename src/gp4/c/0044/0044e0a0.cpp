#include <gp4/gp4.h>
#include <gp4/types/CGP4HeatShader.h>


// Constructor of the "CGP4HeatShader[Tex gen animated]" shader object: runs the base constructor
// 0x0045eeb0, then stores the vtable 0x005f04c0, sets the flag bytes +4 and +5 to 1, the constants
// 0x220/0x152/0x24, the name string and clears +0x60; returns this.
// FUNCTION: GP4 0x0044e0a0
CGP4HeatShader* __fastcall CGP4HeatShader_Constructor(CGP4HeatShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f04c0);
    self->unk_04 = 1;
    self->unk_05 = 1;
    self->unk_08 = 0x220;
    self->unk_0c = 0x152;
    self->name = GP4_ARRAY(const char, 0x0063e808);
    self->unk_10 = 0x24;
    self->field_60 = 0;
    return self;
}
GP4_IMPL(0x0044e0a0, CGP4HeatShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
