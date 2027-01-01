#include <gp4/gp4.h>

// Calls MenuBg_RemovedLoadBitmapStub_EAX then NetLink_MarkLinkLostAndShowConnectionLost then
// NetLink_DisconnectAndShowMessage_PlusEmptyHook. The registers pass through.
// FUNCTION: GP4 0x00532567
void __cdecl FUN_00532567(gp4::Regs* r) {
    r->eax = 0x31a;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    gp4::call_regs(0x0054a3ba, *r);  // NetLink_MarkLinkLostAndShowConnectionLost
    gp4::call_regs(0x0054a25d, *r);  // NetLink_DisconnectAndShowMessage_PlusEmptyHook
}
GP4_IMPL(0x00532567, FUN_00532567, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; model=0x53c8af+0x53c8c8")
