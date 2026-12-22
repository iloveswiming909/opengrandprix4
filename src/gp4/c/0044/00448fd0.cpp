#include <gp4/gp4.h>
#include <gp4/types/CGP4CarShadowShader.h>


// Constructor of the "CGP4CarShadowShader[Shadow (single texture, unlit, no colour...)]" shader
// object: runs the base constructor 0x0045eeb0, then stores the vtable 0x005f0488, sets the flag
// bytes +4 and +5 to 1, the constants 0x220/0x102/0x14, the name string and +0x60 to 0xffffffff;
// returns this.
// FUNCTION: GP4 0x00448fd0
CGP4CarShadowShader* __fastcall CGP4CarShadowShader_Constructor(CGP4CarShadowShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    (*reinterpret_cast<const void**>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = GP4_ARRAY(const uint32_t, 0x005f0488);
    self->unk_04 = 1;
    self->unk_05 = 1;
    self->unk_08 = 0x220;
    self->unk_0c = 0x102;
    (*reinterpret_cast<const char**>(const_cast<void*>(static_cast<const void*>(&self->name)))) = GP4_ARRAY(const char, 0x0063e2b8);
    self->unk_10 = 0x14;
    self->unk_60 = 0xffffffffu;
    return self;
}
GP4_IMPL(0x00448fd0, CGP4CarShadowShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
