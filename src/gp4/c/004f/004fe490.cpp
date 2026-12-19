#include <gp4/gp4.h>

// Reads the two bytes 0x008312d4/0x008312d5 as booleans and calls the regs wrapper 0x005b4af0
// twice with selector 0xbd: once with the first boolean, once with the second. The pushed
// values and the incoming eax keep their upper 24 bits from the caller (the original only
// rewrites the low byte), so eax/ecx are real register inputs; the caller wraps the call in
// pushal/popal and consumes nothing back.
// FUNCTION: GP4 0x004fe490
void __cdecl FUN_004fe490(gp4::Regs* r) {
    const uint32_t entry_eax = r->eax;
    const uint32_t entry_ecx = r->ecx;
    const uint32_t flag_d4 = (GP4_GLOBAL(uint8_t, 0x008312d4) != 0u) ? 1u : 0u;
    const uint32_t flag_d5 = (GP4_GLOBAL(uint8_t, 0x008312d5) != 0u) ? 1u : 0u;
    gp4::Regs c = *r;
    c.eax = (entry_eax & 0xffffff00u) | flag_d5;
    const uint32_t args1[2] = {0xbdu, (entry_ecx & 0xffffff00u) | flag_d4};
    gp4::call_regs_cdecl(0x005b4af0, c, args1);
    const uint32_t args2[2] = {0xbdu, (entry_ecx & 0xffffff00u) | flag_d5};
    gp4::call_regs_cdecl(0x005b4af0, c, args2);
    *r = c;
}
GP4_IMPL(0x004fe490, FUN_004fe490, "regs(eax:u32, ecx:u32) -> (); globals=fuzz:i32")
