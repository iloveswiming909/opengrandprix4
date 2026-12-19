#include <gp4/gp4.h>
#include <gp4/types/CGP4VertexBlendShader.h>


// Constructor of the "CGP4VertexBlendShader[Vertex diffuse alpha - blendable]" shader object: runs
// the base constructor 0x0045eeb0, then stores the vtable 0x005f06f8, sets the flag bytes +4, +5 and
// +0x60 to 1, the constants 0x220/0x152/0x24 and the name string; returns this.
// FUNCTION: GP4 0x004688a0
CGP4VertexBlendShader* __fastcall CGP4VertexBlendShader_Constructor(CGP4VertexBlendShader* self, void* /*edx*/) {
    gp4::thiscall_<0x0045eeb0, void>(self);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f06f8);
    self->unk_04 = 1;
    self->unk_05 = 1;
    self->field_60 = 1;
    self->unk_08 = 0x220;
    self->unk_0c = 0x152;
    self->name = GP4_ARRAY(const char, 0x0063f688);
    self->unk_10 = 0x24;
    return self;
}
GP4_IMPL(0x004688a0, CGP4VertexBlendShader_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
