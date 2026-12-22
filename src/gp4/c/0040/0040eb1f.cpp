#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040eb1f
// Tail wrapper: `call 0x0040ea7d ; ret`. The callee compares two records (ebx, esi) and
// answers in CF (clc/stc); every register is preserved by its push/pop frame.
void __cdecl Car_CalcGapBehind_ESI_EBX_CF(gp4::Regs* r) {
    gp4::call_regs(0x0040ea7d, *r);
}
GP4_IMPL(0x0040eb1f, Car_CalcGapBehind_ESI_EBX_CF, "regs(ebx:ptr[0xcc]:bytes, esi:ptr[0xcc]:bytes) -> (cf, pf, af, zf, sf, of)")
