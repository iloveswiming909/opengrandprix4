#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d8ff0 {
    uint8_t Unknown00[0x130];
    int32_t Value130;
    int32_t Value134;
};
#pragma pack(pop)

// Stores the first stack argument at +0x130 and the second at +0x134 (`ret 8`).
// FUNCTION: GP4 0x005d8ff0
void __fastcall FUN_005d8ff0(Unknown_005d8ff0* self, void* /*edx*/, int32_t first, int32_t second) {
    self->Value130 = first;
    self->Value134 = second;
}
GP4_IMPL(0x005d8ff0, FUN_005d8ff0, "thiscall(ptr[0x138]:bytes, i32, i32) -> void")
