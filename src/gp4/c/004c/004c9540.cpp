#include <gp4/gp4.h>

struct Unknown_004c9540 {
    const void* Table00;
    uint8_t Unknown04[8];
    const void* Table0c;
};

// Stores two static table pointers (0x005f0cc4 at +0, 0x005f0cbc at +0xc) and continues in the base
// destructor body 0x004d4990 (a jmp in the original).
// FUNCTION: GP4 0x004c9540
void __fastcall FUN_004c9540(Unknown_004c9540* self, void* /*edx*/) {
    self->Table00 = GP4_ARRAY(uint8_t, 0x005f0cc4);
    self->Table0c = GP4_ARRAY(uint8_t, 0x005f0cbc);
    gp4::thiscall_<0x004d4990, void>(self);
}
GP4_IMPL(0x004c9540, FUN_004c9540, "thiscall(ptr[0x40]:bytes) -> void")
