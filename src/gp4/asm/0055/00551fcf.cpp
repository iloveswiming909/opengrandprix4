#include <gp4/gp4.h>
#include <gp4/flags.h>

// Flags-only test of the byte table at 0x00954e04: leaves the flags of
// `cmp byte ptr [eax + 0x954e04], dl`, except that when the byte equals dl the following
// `or eax, eax` replaces them with the logic flags of eax. Registers are unchanged.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00551fcf
void __cdecl RemovedCheck_Table954e04AtEAXisDL_Unreferenced(gp4::Regs* r) {
    const uint8_t* table = GP4_ARRAY(uint8_t, 0x00954e04);
    const uint32_t entry = table[r->eax];
    const uint32_t wanted = r->edx & 0xffu;
    uint32_t flags = gp4::flags::sub8(entry, wanted);
    if (entry == wanted) {
        flags = gp4::flags::logic32(r->eax);
    }
    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x00551fcf, RemovedCheck_Table954e04AtEAXisDL_Unreferenced, "regs(eax:u32[0..7], edx:u32[0..255]) -> (cf, pf, af, zf, sf, of)")
