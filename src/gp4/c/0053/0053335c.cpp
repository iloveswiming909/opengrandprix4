#include <gp4/gp4.h>

// Calls MenuBg_RemovedLoadBitmapStub_EAX then Menu_RunMenuDef_ESI_RetEAX. The registers pass through.
// FUNCTION: GP4 0x0053335c
void __cdecl Menu_Op60_RunSession3PractiseMenu(gp4::Regs* r) {
    r->eax = 0x31d;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->esi = 0x84d1b6;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
}
GP4_IMPL(0x0053335c, Menu_Op60_RunSession3PractiseMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; model=0x53c8af")
