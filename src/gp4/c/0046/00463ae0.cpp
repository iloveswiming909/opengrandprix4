#include <gp4/gp4.h>
#include <gp4/types/CGP4TrackShader.h>


// Constructor of the "CGP4TrackShader[Shaded single texture with blend]" shader object: runs the
// base constructor 0x0045eeb0, then stores the vtable 0x005f06c0, sets the flag bytes +4 and +5 to
// 1, the constants 0x220/0x152/0x24, the name string and clears +0x60; returns this.
// FUNCTION: GP4 0x00463ae0
CGP4TrackShader* __fastcall CGP4TrackShader_Constructor(CGP4TrackShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f06c0);
    self->unk_04 = 1;
    self->unk_05 = 1;
    self->unk_08 = 0x220;
    self->unk_0c = 0x152;
    self->name = GP4_ARRAY(const char, 0x0063f5dc);
    self->unk_10 = 0x24;
    self->field_60 = 0;
    return self;
}
GP4_IMPL(0x00463ae0, CGP4TrackShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
