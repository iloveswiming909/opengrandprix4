#include <gp4/gp4.h>

// Forwards to Menu_Op7D_ShowMsgBoxWithTimeHMS. The registers pass through.
// FUNCTION: GP4 0x0053376b
void __cdecl Menu_Op7D_MsgBoxWithTime(gp4::Regs* r) {
    gp4::call_regs(0x00537750, *r);  // Menu_Op7D_ShowMsgBoxWithTimeHMS
}
GP4_IMPL(0x0053376b, Menu_Op7D_MsgBoxWithTime, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; model=0x53c8c8")
