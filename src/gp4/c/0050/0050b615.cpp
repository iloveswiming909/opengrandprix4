#include <gp4/gp4.h>
#include <gp4/flags.h>

// Builds the first set of specular tables.
// FUNCTION: GP4 0x0050b615
void __cdecl Light_BuildSpecTables_Soft_Sets1and0(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, 0x0098675c) = 0;  // g_nLight_SpecParamSet
    GP4_GLOBAL(uint8_t, 0x009beb69) = 0;   // g_bLight_SpecTab_D3DScale
    GP4_GLOBAL(uint8_t, 0x009beb6a) = 0;   // g_bLight_SpecTab_SkipTableB
    gp4::call_regs(0x0050b27e, *r);        // Light_BuildSpecularTables_256x256
}
GP4_IMPL(0x0050b615, Light_BuildSpecTables_Soft_Sets1and0, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x50b27e")
