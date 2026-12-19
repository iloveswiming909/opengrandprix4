#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00459770 {
    uint32_t Head[3];        // +0x00 .. +0x0b
    uint32_t Blocks[7][8];   // +0x0c .. +0xeb, seven 8-dword blocks at +0x0c,+0x2c,...,+0xcc
    uint32_t FieldEC;        // +0xec
    uint32_t FieldF0;        // +0xf0
    uint8_t  PadF4[0x18];    // +0xf4 .. +0x10b, untouched
    uint32_t Field10C;       // +0x10c
};
#pragma pack(pop)

// Zeroes the whole record (seven 8-dword blocks, three head dwords and the
// tail fields) and returns this.
// FUNCTION: GP4 0x00459770
Unknown_00459770* __fastcall FUN_00459770(Unknown_00459770* self, void* /*edx*/) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 8; j++) {
            self->Blocks[i][j] = 0;
        }
    }
    self->FieldEC = 0;
    self->FieldF0 = 0;
    self->Head[0] = 0;
    self->Head[1] = 0;
    self->Head[2] = 0;
    self->Field10C = 0;
    return self;
}
GP4_IMPL(0x00459770, FUN_00459770, "thiscall(ptr[0x114]:bytes) -> i32")
