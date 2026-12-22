#include <gp4/gp4.h>
#include <gp4/flags.h>

// `cmp ebx, [0x891500] ; jb next ; ret`: the branch lands on the next instruction either way, so the
// routine only leaves the flags of the compare.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051001e
void __cdecl Dead_SegBelowPitArray_EBX_CF(gp4::Regs* r) {
    const uint32_t arith = gp4::flags::sub32(r->ebx, GP4_GLOBAL(uint32_t, 0x00891500));
    r->eflags = gp4::flags::merge(r->eflags, arith);
}
GP4_IMPL(0x0051001e, Dead_SegBelowPitArray_EBX_CF, "regs(ebx:u32) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
