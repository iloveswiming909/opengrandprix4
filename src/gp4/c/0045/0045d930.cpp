#include <gp4/gp4.h>
#include <gp4/types/CGP4ReflectionShader.h>


// Constructor of the "CGP4ReflectionShader[Reflection Shader]" shader object: runs the base
// constructor 0x0045eeb0, then stores the vtable 0x005f05d8, sets the flag bytes +4 and +5 to 1,
// clears the byte +0x60, sets +0x64 to 0xff000000 and stores the constants 0x220/0x152/0x24 and the
// name string; returns this.
// FUNCTION: GP4 0x0045d930
CGP4ReflectionShader* __fastcall CGP4ReflectionShader_Constructor(CGP4ReflectionShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f05d8);
    self->unk_04 = 1;
    self->unk_05 = 1;
    self->field_60 = 0;
    self->field_64 = 0xff000000u;
    self->unk_08 = 0x220;
    self->unk_0c = 0x152;
    self->name = GP4_ARRAY(const char, 0x0063f2fc);
    self->unk_10 = 0x24;
    return self;
}
GP4_IMPL(0x0045d930, CGP4ReflectionShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
