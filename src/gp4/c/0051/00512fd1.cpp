#include <gp4/gp4.h>
#include <gp4/flags.h>

// Packs the game state into the save buffer and opens the save dialog for a hot lap (menu command 33).
// FUNCTION: GP4 0x00512fd1
void __cdecl HotLap_PackAndRunSaveDialog(gp4::Regs* r)
{
    gp4::call_regs(0x00512f2a, *r);  // Savegame_PackStateToBuffer
    r->eax = (r->eax & 0xffff0000u) | 0x33u;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}
GP4_IMPL(0x00512fd1, HotLap_PackAndRunSaveDialog, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x512f2a+0x532a25")
