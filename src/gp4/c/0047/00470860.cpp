#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00470860 {
    uint8_t Unknown000[0xa81];
    uint8_t F81, P82, F83, P84, F85, P86, F87, P88, F89, P8a, F8b, P8c, F8d, P8e, F8f, P90, F91, P92, F93;
};
#pragma pack(pop)

// Clears ten one-byte flags (odd offsets 0xa81..0xa93) and sets pairs from bits 0..4 of the mask
// (bit n sets +0xa81+2n and +0xa8b+2n). A mask of 0xffff or 0 leaves them cleared.
// FUNCTION: GP4 0x00470860
void __fastcall FUN_00470860(Unknown_00470860* self, void* /*edx*/, uint32_t mask) {
    self->F81 = 0;
    self->F83 = 0;
    self->F85 = 0;
    self->F87 = 0;
    self->F89 = 0;
    self->F8b = 0;
    self->F8d = 0;
    self->F8f = 0;
    self->F91 = 0;
    self->F93 = 0;
    if (static_cast<uint16_t>(mask) != 0) {
        if (mask & 1) { self->F81 = 1; self->F8b = 1; }
        if (mask & 2) { self->F83 = 1; self->F8d = 1; }
        if (mask & 4) { self->F85 = 1; self->F8f = 1; }
        if (mask & 8) { self->F87 = 1; self->F91 = 1; }
        if (mask & 0x10) { self->F89 = 1; self->F93 = 1; }
    }
}
GP4_IMPL(0x00470860, FUN_00470860, "thiscall(ptr[0xaa0]:bytes, i32{0xffff,0,1,2,4,8,0x10,0x1f,0x3}) -> void")
