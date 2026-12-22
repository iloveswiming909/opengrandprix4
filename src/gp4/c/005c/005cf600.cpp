#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005cf600 {
    uint8_t Unknown00[8];
    int32_t Value08;
    uint8_t Colour0c[0x44];
    Node_005cf600* Next50;
    int32_t Value54;
};
struct Unknown_005cf600 {
    uint8_t Unknown00[8];
    Node_005cf600* List08;
    Node_005cf600* Cursor0c;
    uint8_t Unknown10[0xc];
    int32_t Value1c;
};
#pragma pack(pop)

// Walks the node list at +8 (cursor kept at +0xc): stores `color` in each node's +8, unpacks it into the
// colour block at +0xc via 0x005cf020 and copies this+0x1c to node +0x54.
// FUNCTION: GP4 0x005cf600
void __fastcall MenuStyle_SetAllColors(Unknown_005cf600* self, void* /*edx*/, int32_t color) {
    self->Cursor0c = self->List08;
    while (self->Cursor0c != nullptr) {
        self->Cursor0c->Value08 = color;
        uint32_t args[2] = {(uint32_t)(uintptr_t)self->Cursor0c->Colour0c, (uint32_t)color};
        gp4::Regs r = {};
        gp4::call_regs_stdcall(0x005cf020, r, args);
        self->Cursor0c->Value54 = self->Value1c;
        self->Cursor0c = self->Cursor0c->Next50;
    }
}
GP4_IMPL(0x005cf600, MenuStyle_SetAllColors, "thiscall(ptr[0x40]:{8:nptr[0x60]:{0x50:nptr[0x60]:{0x50:nptr[0x60]:{0x50:u32{=0}}}}}, i32) -> void")
