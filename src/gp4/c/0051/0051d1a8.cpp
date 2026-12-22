#include <gp4/gp4.h>

// Shows the frame: in D3D mode (flag byte 0x007ad869 set) runs Frame_PresentViaD3D_Bridge 0x00510037;
// otherwise posts the message 0x408 to the window handle in [0x00b1c7f0] through 0x0046ae90
// (PostMessageA + pump). The original wraps the body in pushal/popal, so every register comes
// back as it went in: callers read eax/ecx/edx after the call, hence the regs form.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051d1a8
void __cdecl Frame_PresentToScreen(gp4::Regs* r) {
    (void)r;
    if (GP4_GLOBAL(uint8_t, 0x007ad869) == 0u) {
        gp4::stdcall_<0x0046ae90, int>(GP4_GLOBAL(uint32_t, 0x00b1c7f0), 0x408, 0, 0);
    } else {
        gp4::Regs c = {};
        gp4::call_regs(0x00510037, c);
    }
}
GP4_IMPL(0x0051d1a8, Frame_PresentToScreen, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx); globals=fuzz:i32; gfields={0x00a6c0fc:ptr[4]:com=IDirect3DDevice8}; emu=skip:win32 PeekMessageA")
