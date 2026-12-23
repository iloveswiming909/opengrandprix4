#include <gp4/gp4.h>

// Sets the byte flag at +0xe8 of the object.
// FUNCTION: GP4 0x005a9e80
void __fastcall FUN_005a9e80(uint8_t* self) {
    self[0xe8] = 1;
}
GP4_IMPL(0x005a9e80, FUN_005a9e80, "thiscall(ptr[0x100]:bytes) -> void")
