#include <gp4/gp4.h>
#include <gp4/types/CGP4AdvancedCarShader.h>


// Constructor of the "CGP4AdvancedCarShader[Specialised tri-texture (glossmapped ...)]" shader
// object: runs the base constructor 0x0045eeb0, then stores the vtable 0x005f0430, the two flag
// bytes 3, the constants 0x220/0x352/0x34, the name string, +0x5c = 1, the float 1.0 in the global
// at 0x0063e198, flag bytes +0x61 = 1 and +0x60 = 0 and the two -1 words at +0x64/+0x68.
// Returns this.
// FUNCTION: GP4 0x00446a80
CGP4AdvancedCarShader* __fastcall CGP4AdvancedCarShader_Constructor(CGP4AdvancedCarShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, int>(self);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f0430);
    self->unk_04 = 3;
    self->unk_05 = 3;
    self->unk_08 = 0x220;
    self->unk_0c = 0x352;
    self->name = GP4_ARRAY(const char, 0x0063e1a0);
    self->unk_10 = 0x34;
    self->unk_5c = 1;
    GP4_GLOBAL(uint32_t, 0x0063e198) = 0x3f800000;
    self->field_61 = 1;
    self->field_60 = 0;
    self->field_68 = -1;
    self->field_64 = -1;
    return self;
}
GP4_IMPL(0x00446a80, CGP4AdvancedCarShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
