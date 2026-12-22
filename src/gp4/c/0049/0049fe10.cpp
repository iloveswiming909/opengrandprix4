#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0049fe10 {
    uint8_t Unknown00[8];
    uint32_t Count08;
    uint8_t* Records0c;
    uint8_t Flag10;
    uint8_t Unknown11[3];
    uint32_t Value14;
    uint32_t Value18;
};
#pragma pack(pop)

// Clears the dword at +0x10 of each of the Count08 0x70-byte records at +0xc, then clears the dwords at +0x14
// and +0x18 and sets the byte at +0x10 to 1. (The count is re-read on every pass, as the original does.)
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0049fe10
void __fastcall CDropletManager_ClearAll(Unknown_0049fe10* self, void* /*edx*/) {
    uint32_t i = 0;
    if (self->Count08 != 0) {
        uint32_t offset = 0;
        do {
            ++i;
            *reinterpret_cast<uint32_t*>(self->Records0c + offset + 0x10) = 0;
            offset += 0x70;
        } while (i < self->Count08);
    }
    self->Value14 = 0;
    self->Value18 = 0;
    self->Flag10 = 1;
}
GP4_IMPL(0x0049fe10, CDropletManager_ClearAll, "thiscall(ptr[0x40]:{8:u32[0..4], 0xc:ptr[0x300]:bytes}) -> void")
