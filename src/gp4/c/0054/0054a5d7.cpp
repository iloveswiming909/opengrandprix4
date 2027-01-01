#include <gp4/gp4.h>

// Calls NetLink_AdvanceSeqNo then NetLink_DisconnectQuestion_ALcontrol_CF. The registers pass through.
// FUNCTION: GP4 0x0054a5d7
void __cdecl FUN_0054a5d7(gp4::Regs* r) {
    gp4::call_regs(0x0054ba6b, *r);  // NetLink_AdvanceSeqNo
    r->eax = (r->eax & 0xffffff00) | 0x0;
    gp4::call_regs(0x0054aab4, *r);  // NetLink_DisconnectQuestion_ALcontrol_CF
    r->eflags &= ~1u;
}
GP4_IMPL(0x0054a5d7, FUN_0054a5d7, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; model=0x53c8af+0x53c8c8+0x54a2c3")
