#include <gp4/gp4.h>

// FUNCTION: GP4 0x005cfef0
int __fastcall FUN_005cfef0(uint8_t* self) {
    return GP4_FIELD(int, self, 0x18) + GP4_FIELD(int, self, 4) * 2;
}
GP4_IMPL(0x005cfef0, FUN_005cfef0, "thiscall(ptr[0x20]:bytes) -> i32")
