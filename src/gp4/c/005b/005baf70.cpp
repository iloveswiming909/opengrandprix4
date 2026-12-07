#include <gp4/gp4.h>

// Runs the stub 0x005ae990 on the sub-object at +0x20 and then on the object itself (an unwinding-protected
// destructor body: the SEH frame is compiler scaffolding).
// FUNCTION: GP4 0x005baf70
void __fastcall FUN_005baf70(uint8_t* self, void* /*edx*/) {
    gp4::thiscall_<0x005ae990, void>(self + 0x20);
    gp4::thiscall_<0x005ae990, void>(self);
}
GP4_IMPL(0x005baf70, FUN_005baf70, "thiscall(ptr[0x100]:bytes) -> void")
