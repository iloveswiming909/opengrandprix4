#include <gp4/gp4.h>
#include <gp4/types/CGP4SingleTextureShader.h>


// Constructor of the "CGP4SingleTextureShader[Shaded single texture]" shader object: runs the base
// constructor 0x0045eeb0, then stores the vtable 0x005f0664, sets the flag bytes +4, +5 and +0x60 to
// 1, the constants 0x220/0x152/0x24 and the name string; returns this.
// FUNCTION: GP4 0x00460100
CGP4SingleTextureShader* __fastcall CGP4SingleTextureShader_Constructor(CGP4SingleTextureShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f0664);
    self->unk_04 = 1;
    self->unk_05 = 1;
    self->field_60 = 1;
    self->unk_08 = 0x220;
    self->unk_0c = 0x152;
    self->name = GP4_ARRAY(const char, 0x0063f448);
    self->unk_10 = 0x24;
    return self;
}
GP4_IMPL(0x00460100, CGP4SingleTextureShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
