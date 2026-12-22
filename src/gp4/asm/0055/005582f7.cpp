#include <gp4/gp4.h>
#include <gp4/flags.h>

// Skips a dword in the cursor esi (`add esi, 4; ret`); the flags are those of the addition.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005582f7
void __cdecl TrackCmd_OpC7_Removed_Skip4(gp4::Regs* r) {
    const uint32_t before = r->esi;
    r->esi = before + 4u;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(before, 4u));
}
GP4_IMPL(0x005582f7, TrackCmd_OpC7_Removed_Skip4, "regs(esi:u32) -> (esi, cf, pf, af, zf, sf, of)")
