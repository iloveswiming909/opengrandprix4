#include <gp4/gp4.h>
#include <gp4/types/CGP4WorldShader.h>


// Constructor of the "CGP4WorldShader[Shaded single texture]" shader object: runs the base constructor
// 0x0045eeb0, then sets the flag bytes at +4/+5/+0x61/+0x62 and the dword +0x5c to 1, stores the vtable
// 0x005f0740, the constants 0x220/0x152/0x24, the name string, and clears +0x58 and +0x68; returns this.
// FUNCTION: GP4 0x0046a610
CGP4WorldShader* __fastcall CGP4WorldShader_Constructor(CGP4WorldShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    self->unk_04 = 1;
    self->unk_05 = 1;
    self->unk_5c = 1;
    self->field_61 = 1;
    self->field_62 = 1;
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f0740);
    self->unk_08 = 0x220;
    self->unk_0c = 0x152;
    self->name = GP4_ARRAY(const char, 0x0063f718);
    self->unk_10 = 0x24;
    self->unk_58 = 0;
    self->field_68 = 0;
    return self;
}
GP4_IMPL(0x0046a610, CGP4WorldShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
