#include <gp4/gp4.h>
#include <gp4/types/CGP4SteeringWheelShader.h>


// Constructor of the "CGP4SteeringWheelShader[Shaded single texture]" shader object: runs the base
// constructor 0x0045eeb0, then stores the vtable 0x005f067c, sets the flag bytes +4 and +5 to 1, the
// constants 0x220/0x112/0x20, the name string and +0x60 to 0xffffffff; returns this.
// FUNCTION: GP4 0x00460860
CGP4SteeringWheelShader* __fastcall CGP4SteeringWheelShader_Constructor(CGP4SteeringWheelShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f067c);
    self->unk_04 = 1;
    self->unk_05 = 1;
    self->unk_08 = 0x220;
    self->unk_0c = 0x112;
    self->name = GP4_ARRAY(const char, 0x0063f478);
    self->unk_10 = 0x20;
    self->field_60 = 0xffffffffu;
    return self;
}
GP4_IMPL(0x00460860, CGP4SteeringWheelShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
