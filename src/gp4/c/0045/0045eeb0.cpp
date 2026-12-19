#include <gp4/gp4.h>
#include <gp4/types/CGP4Shader.h>


// Constructor of the "CGP4Shader[Shaded, untextured]" shader object: clears the two flag bytes and
// +0x58, stores the vtable 0x005f05f4, the constants 0x220/0x52/0x1c, the name string, sets +0x5c to 1
// and fills the 16 slots at +0x18 with 0xffffffff; returns this.
// FUNCTION: GP4 0x0045eeb0
CGP4Shader* __fastcall CGP4Shader_Constructor(CGP4Shader* self, void* /*edx*/) {
    self->unk_04 = 0;
    self->unk_05 = 0;
    self->unk_58 = 0;
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f05f4);
    self->unk_08 = 0x220;
    self->unk_0c = 0x52;
    self->name = GP4_ARRAY(const char, 0x0063f328);
    self->unk_10 = 0x1c;
    self->unk_5c = 1;
    for (int i = 0; i < 16; i++) {
        self->unk_18[i] = 0xffffffffu;
    }
    return self;
}
GP4_IMPL(0x0045eeb0, CGP4Shader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
