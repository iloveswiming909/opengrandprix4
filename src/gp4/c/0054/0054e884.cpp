#include <gp4/gp4.h>

// Frame item wrapper: the record at esi is queued by 0x0054e8e7 with edx = 0xdf as the base value.
// Every register and the flags come back from the callee.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054e884
void __cdecl IconBar_Draw6_Minimise(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.edx = 0xdfu;
    gp4::call_regs(0x0054e8e7, c);
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0054e884, IconBar_Draw6_Minimise, "regs(esi:ptr[0x40]:layout=item_0054e8e7, eax:u32, ebx:u32, ecx:u32, ebp:u32) -> (eax, ebx, ecx, edx, ebp, cf, pf, af, zf, sf, of); globals=layout=list_00549db9+item_0054e8e7")
