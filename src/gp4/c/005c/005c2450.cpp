#include <gp4/gp4.h>

// If the object's first byte is set, tail-calls FUN_005cd4d0 on the sub-object at +0x1c.
// FUNCTION: GP4 0x005c2450
void __fastcall FUN_005c2450(char* self, void* /*edx*/) {
    if (*self == '\0') {
        return;
    }
    gp4::thiscall_<0x005cd4d0, int>(self + 0x1c);
}
GP4_IMPL(0x005c2450, FUN_005c2450, "thiscall(ptr[0x100]:bytes) -> void")
