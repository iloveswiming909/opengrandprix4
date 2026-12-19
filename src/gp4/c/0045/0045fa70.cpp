#include <gp4/gp4.h>
#include <gp4/types/CGP4ShadowShader.h>


// Constructor of the "CGP4ShadowShader[Shadow (single texture, unlit, no colour)]" shader object: runs
// the base constructor 0x0045eeb0, then stores the vtable 0x005f0644, sets both flag bytes to 1, the
// constants 0x220/0x102/0x14, the name string, clears +0x60 and stores 1.0f (0x3f800000) at +0x64;
// returns this.
// FUNCTION: GP4 0x0045fa70
CGP4ShadowShader* __fastcall CGP4ShadowShader_Constructor(CGP4ShadowShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f0644);
    self->unk_04 = 1;
    self->unk_05 = 1;
    self->unk_08 = 0x220;
    self->unk_0c = 0x102;
    self->name = GP4_ARRAY(const char, 0x0063f40c);
    self->unk_10 = 0x14;
    self->field_60 = 0;
    self->field_64 = 0x3f800000;
    return self;
}
GP4_IMPL(0x0045fa70, CGP4ShadowShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
