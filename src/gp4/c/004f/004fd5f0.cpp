#include <gp4/gp4.h>

#define g_nMenuBridge_TargetControlId GP4_GLOBAL(uint32_t, 0x00aa357c)

// Routes a text line to the menu control 0x12a4, restoring the previous target afterwards.
// FUNCTION: GP4 0x004fd5f0
void __stdcall FUN_004fd5f0(int text) {
    const uint32_t previous = g_nMenuBridge_TargetControlId;
    g_nMenuBridge_TargetControlId = 0x12a4;
    gp4::stdcall_<0x004fd820, int>(text, 0, 0);
    g_nMenuBridge_TargetControlId = previous;
}
GP4_IMPL(0x004fd5f0, FUN_004fd5f0, "stdcall(ptr[0x100]:u8{=0,0x0a,0x14,0x15,0x16,0x1f,0x20,0x41,0x42,0x61,0x7f}) -> void; globals=fuzz:i32")
