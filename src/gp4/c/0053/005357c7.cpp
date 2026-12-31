#include <gp4/gp4.h>

// Forwards to NetLink_DisconnectAndShowMessage_PlusEmptyHook. The registers pass through.
// FUNCTION: GP4 0x005357c7
void __cdecl LinkMenu_Disconnect(gp4::Regs* r) {
    gp4::call_regs(0x0054a25d, *r);  // NetLink_DisconnectAndShowMessage_PlusEmptyHook
}
GP4_IMPL(0x005357c7, LinkMenu_Disconnect, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; model=0x53c8af+0x53c8c8")
