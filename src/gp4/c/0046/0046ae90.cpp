#include <gp4/gp4.h>

typedef int(__stdcall* PostMessageA_t)(void* window, uint32_t message, uint32_t wparam, uint32_t lparam);

// Posts a message to a window and then runs the message pump 0x005086b0. The result is the dword at 0x00a0360c,
// which is cleared before posting (the window procedure sets it while the pump dispatches).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046ae90
int32_t __stdcall Win_PostMessageAndPump_RetResult(void* window, uint32_t message, uint32_t wparam, uint32_t lparam) {
    GP4_GLOBAL(int32_t, 0x00a0360c) = 0;
    GP4_IAT(PostMessageA_t, 0x005f02bc)(window, message, wparam, lparam);
    gp4::cdecl_<0x005086b0, int32_t>();
    return GP4_GLOBAL(int32_t, 0x00a0360c);
}
GP4_IMPL(0x0046ae90, Win_PostMessageAndPump_RetResult, "stdcall(u32, u32, u32, u32) -> i32; globals=fuzz:i32; emu=skip:win32 PeekMessageA")
