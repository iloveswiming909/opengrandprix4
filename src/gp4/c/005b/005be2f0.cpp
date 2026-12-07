#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005be2f0 {
    uint8_t Unknown00[0x140];
    int32_t Value140;
    uint8_t Unknown144[0x5c4 - 0x144];
    int32_t Value5c4;
};
#pragma pack(pop)

// Stores the first stack argument at +0x140 and the second at +0x5c4 (`ret 8`).
// FUNCTION: GP4 0x005be2f0
void __fastcall FUN_005be2f0(Unknown_005be2f0* self, void* /*edx*/, int32_t first, int32_t second) {
    self->Value140 = first;
    self->Value5c4 = second;
}
GP4_IMPL(0x005be2f0, FUN_005be2f0, "thiscall(ptr[0x5c8]:bytes, i32, i32) -> void")
