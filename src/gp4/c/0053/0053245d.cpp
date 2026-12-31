#include <gp4/gp4.h>

// Forwards to Menu_Op19_StartupControlPrompt. The registers pass through.
// FUNCTION: GP4 0x0053245d
void __cdecl FUN_0053245d(gp4::Regs* r) {
    gp4::call_regs(0x0052bd40, *r);  // Menu_Op19_StartupControlPrompt
}
GP4_IMPL(0x0053245d, FUN_0053245d, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; model=0x53c8af+0x53c8c8")
