#include <gp4/gp4.h>
#include <gp4/flags.h>

// Compares ebx with the address of the record 0x008947c0 (`cmp ebx, 0x8947c0`); when it is that record the
// flags are replaced by those of `or eax, eax`. Only the flags change.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00510028
void __cdecl Dead_IsSeg3OfArray8943a0_EBX_ZF(gp4::Regs* r) {
    uint32_t arith = gp4::flags::sub32(r->ebx, 0x008947c0u);
    if (r->ebx == 0x008947c0u) {
        arith = gp4::flags::logic32(r->eax);
    }
    r->eflags = gp4::flags::merge(r->eflags, arith);
}
GP4_IMPL(0x00510028, Dead_IsSeg3OfArray8943a0_EBX_ZF, "regs(eax:u32, ebx:u32{0x8947c0,0x8947c0,0x894920,0,1}) -> (cf, pf, af, zf, sf, of)")
