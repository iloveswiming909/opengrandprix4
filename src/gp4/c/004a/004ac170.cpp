#include <gp4/gp4.h>

// Calls the accepted regs routine 0x005367b9 with al = 1 (upper eax untouched) and returns its registers.
// FUNCTION: GP4 0x004ac170
void __cdecl FUN_004ac170(gp4::Regs* r) {
    gp4::Regs call = *r;
    call.eax = (call.eax & 0xffffff00u) | 1u;
    gp4::call_regs(0x005367b9, call);
    *r = call;
}
GP4_IMPL(0x004ac170, FUN_004ac170, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")
