#include <gp4/gp4.h>

// When the object pointer at +4 is set, tail-jumps to 0x005cd090 on the sub-object at that pointer + 4;
// otherwise returns at once (edx untouched).
// FUNCTION: GP4 0x005bb250
void __cdecl FUN_005bb250(gp4::Regs* r) {
    const uint32_t child = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(r->ecx + 4));
    if (child == 0) {
        r->eax = 0;
        return;
    }
    gp4::Regs c = *r;
    c.eax = child;
    c.ecx = child + 4;
    gp4::call_regs(0x005cd090, c);
    *r = c;
}
// The callee body is pinned to its short path (its record pointer at +0 is null): strengthen with a layout for the record.
GP4_IMPL(0x005bb250, FUN_005bb250, "regs(eax:u32, ecx:ptr[0x20]:{4:nptr[0x40]:{4:u32{=0}}}, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of)")
