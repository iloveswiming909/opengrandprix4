#include <gp4/gp4.h>
#include <gp4/flags.h>

// Saves the last hot lap of category 1 without its performance data (menu command 34): the lap runs from the first
// snapshot of the category to the end of the recorded input.
// FUNCTION: GP4 0x00512fe0
void __cdecl HotLap_PackAndSaveWithoutPerfData(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, 0x007a9144) = GP4_GLOBAL(uint32_t, 0x00679ba0);  // g_anReplaySnap_CatStartIdx[1]
    GP4_GLOBAL(uint32_t, 0x007a9148) = 0;                                 // g_dwHotLap_LastDoneLapStartInputPos
    r->eax = GP4_GLOBAL(uint32_t, 0x006975bc);                            // g_dwHotLapInput_EndPos
    GP4_GLOBAL(uint32_t, 0x007a914c) = r->eax;                            // g_dwHotLap_LastDoneLapEndInputPos
    GP4_GLOBAL(uint8_t, 0x007c2e73) = 0xff;                               // g_bSave_HotLapWithoutPerfData
    gp4::call_regs(0x00512f2a, *r);                                       // Savegame_PackStateToBuffer
    r->eax = (r->eax & 0xffff0000u) | 0x34u;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
    GP4_GLOBAL(uint8_t, 0x007c2e73) = 0;
}
GP4_IMPL(0x00512fe0, HotLap_PackAndSaveWithoutPerfData, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x512f2a+0x532a30; gfields={0x00679ba0:u32, 0x006975bc:u32}")
