#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004779a0 { void* Slots[0x10]; };
#pragma pack(pop)

// Calls CGP4Font_SetCentered on the object in slot `index` of this pointer table, passing `value`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004779a0
void __fastcall CGP4FontMgr_SetFontCentered(Unknown_004779a0* self, void* /*edx*/, int index, int value) {
    gp4::thiscall_<0x00472d90, void>(self->Slots[index], value);
}
GP4_IMPL(0x004779a0, CGP4FontMgr_SetFontCentered, "thiscall(ptr[0xc]:layout=objs_004779a0, i32[0..2], i32) -> void")
