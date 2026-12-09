#include <gp4/gp4.h>

// this = ecx. Calls 0x004fb030 with ecx = this->Child04 (+4), then tail-jumps to 0x004db820 with
// ecx = this (esi is saved and restored by the original, so it is unchanged). The second callee's
// eax, edx and flags are the result: the first callee's outputs flow into it.
// The original faults on a null Child04 (0x004fb03a), so the child is always a valid buffer.
// FUNCTION: GP4 0x004ddbe0
void __cdecl FUN_004ddbe0(gp4::Regs* r) {
    const uint32_t self = r->ecx;
    const uint32_t child = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(self + 4));
    gp4::Regs c = *r;
    c.ecx = child;
    gp4::call_regs(0x004fb030, c);
    gp4::Regs t = c;
    t.ecx = self;
    t.esi = r->esi;
    gp4::call_regs(0x004db820, t);
    *r = t;
}
GP4_IMPL(0x004ddbe0, FUN_004ddbe0, "regs(eax:u32, ebx:u32, ecx:ptr[0x100]:{4:ptr[0x100]:bytes}, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of)")
