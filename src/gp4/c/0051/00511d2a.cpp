#include <gp4/gp4.h>

// "mov ax, 0x7f; call 0x00531f9c" and then falls straight through into the registered start 0x00511d33.
// The spec pins 0x007a93b6 to 0xff, the callee's short exit; its other paths are not exercised here.
// FUNCTION: GP4 0x00511d2a
void __cdecl FUN_00511d2a(gp4::Regs* r) {
    r->eax = (r->eax & 0xffff0000u) | 0x7fu;
    gp4::call_regs(0x00531f9c, *r);
    gp4::call_regs(0x00511d33, *r);
}
GP4_IMPL(0x00511d2a, FUN_00511d2a, "regs(eax:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); gfields={0x007a93b6:u8{=0xff}}")
