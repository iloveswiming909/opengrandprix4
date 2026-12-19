#include <gp4/gp4.h>
#include <gp4/types/CGP4LightMapShader.h>


// Constructor of the "CGP4LightMapShader[Composite Light map shader]" shader object: runs the base
// constructor 0x0045eeb0, then stores the vtable 0x005f04ec, sets the flag bytes +4, +5 and +0x60 to
// 1, the constants 0x220/0x152/0x24 and the name string; returns this.
// FUNCTION: GP4 0x0044e750
CGP4LightMapShader* __fastcall CGP4LightMapShader_Constructor(CGP4LightMapShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f04ec);
    self->unk_04 = 1;
    self->unk_05 = 1;
    self->field_60 = 1;
    self->unk_08 = 0x220;
    self->unk_0c = 0x152;
    self->name = GP4_ARRAY(const char, 0x0063e82c);
    self->unk_10 = 0x24;
    return self;
}
GP4_IMPL(0x0044e750, CGP4LightMapShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
