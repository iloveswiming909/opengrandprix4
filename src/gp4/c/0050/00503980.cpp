#include <gp4/gp4.h>

// Passes the dword at *value to 0x005b4b30 with id 0x19a, then calls 0x005b4930.
// FUNCTION: GP4 0x00503980
void __stdcall MenuBridge_SetProgressValueAndDraw(const int32_t* value) {
    gp4::cdecl_<0x005b4b30, void>(0x19a, *value);
    gp4::cdecl_<0x005b4930, void>();
}
GP4_IMPL(0x00503980, MenuBridge_SetProgressValueAndDraw, "stdcall(ptr[0x100]:bytes) -> void")
