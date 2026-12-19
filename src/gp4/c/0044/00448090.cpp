#include <gp4/gp4.h>
#include <gp4/types/CGP4CarShader.h>


// Constructor of the "CGP4CarShader[Specialised tri-texture (glossmapped specmap ...)]" shader
// object: runs the base constructor 0x0045eeb0, then stores the vtable 0x005f044c, sets the flag
// bytes +4 and +5 to 3, the constants 0x220/0x352/0x34, the name string, the float global
// 0x0063e1fc to 1.0f, +0x60 to 0, +0x61 to 1 and +0x64 to 0xffffffff; returns this.
// FUNCTION: GP4 0x00448090
CGP4CarShader* __fastcall CGP4CarShader_Constructor(CGP4CarShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f044c);
    self->unk_04 = 3;
    self->unk_05 = 3;
    self->unk_08 = 0x220;
    self->unk_0c = 0x352;
    self->name = GP4_ARRAY(const char, 0x0063e200);
    self->unk_10 = 0x34;
    GP4_GLOBAL(uint32_t, 0x0063e1fc) = 0x3f800000u;
    self->field_60 = 0;
    self->field_61 = 1;
    self->field_64 = 0xffffffffu;
    return self;
}
GP4_IMPL(0x00448090, CGP4CarShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
