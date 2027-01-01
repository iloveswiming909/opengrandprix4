#include <gp4/gp4.h>

// Calls Menu_RunMenuDef_ESI_RetEAX then JoyCal_ExtendAxisLimits. The registers pass through.
// FUNCTION: GP4 0x00534bbb
void __cdecl JoyCal_RunControlDrivenScreen(gp4::Regs* r) {
    GP4_GLOBAL(uint32_t, 0x00828293) = 0x8e;  // g_nJoyCal_ScriptStep
    r->esi = 0x852837;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
    gp4::call_regs(0x0053420b, *r);  // JoyCal_ExtendAxisLimits
}
GP4_IMPL(0x00534bbb, JoyCal_RunControlDrivenScreen, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; model=0x53c8af")
