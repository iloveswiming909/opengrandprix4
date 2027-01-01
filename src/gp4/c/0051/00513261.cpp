#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kLoadError = 0x007a93e6;  // g_bFileLoad_ErrorFlag

// Loads the textures of the track. The registers are kept (pushal/popal); the flags are those of the test of the error flag,
// which has no effect here.
// FUNCTION: GP4 0x00513261
void __cdecl TexLoad_LoadTrackJamsAfterCamSection(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    GP4_GLOBAL(uint8_t, kLoadError) = 0;
    regs.esi = GP4_GLOBAL(uint32_t, 0x006975e4);  // g_dwTrackData_AfterCamSectionPtr
    gp4::call_regs(0x0051ce57, regs);             // TexLoad_LoadBuiltinAndTrackJams_ESI_CF
    r->eflags = gp4::flags::merge(regs.eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, kLoadError), 0u));
}
GP4_IMPL(0x00513261, TexLoad_LoadTrackJamsAfterCamSection, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x51ce57; gfields={0x006975e4:u32}")
