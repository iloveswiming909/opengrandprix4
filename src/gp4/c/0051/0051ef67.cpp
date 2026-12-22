#include <gp4/gp4.h>

// Tail wrapper: "mov ax, 0x6e; call 0x00531f9c; ret". The upper half of eax is untouched; the
// dispatcher's eax and flags are the result.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051ef67
void __cdecl Net_ReceivePacket_Op6E(gp4::Regs* r) {
    r->eax = (r->eax & 0xffff0000u) | 0x6eu;
    gp4::call_regs(0x00531f9c, *r);
}
GP4_IMPL(0x0051ef67, Net_ReceivePacket_Op6E, "regs(eax:u32) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32")
