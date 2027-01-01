#include <gp4/gp4.h>
#include <gp4/flags.h>

// Builds the tables of the highlights for the first set of light parameters, without the second table.
// FUNCTION: GP4 0x0050b633
void __cdecl Light_BuildSpecTable_Soft_Set1Only(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, 0x0098675c) = 0;    // g_nLight_SpecParamSet
    GP4_GLOBAL(uint8_t, 0x009beb69) = 0;     // g_bLight_SpecTab_D3DScale
    GP4_GLOBAL(uint8_t, 0x009beb6a) = 0xff;  // g_bLight_SpecTab_SkipTableB
    gp4::call_regs(0x0050b27e, *r);  // Light_BuildSpecularTables_256x256
}
GP4_IMPL(0x0050b633, Light_BuildSpecTable_Soft_Set1Only, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x50b27e")
