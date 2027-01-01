#include <gp4/gp4.h>
#include <gp4/flags.h>

// Saves the game: packs the state into the save buffer, then opens the save dialog that fits the game stage (none at
// stage 0).
// FUNCTION: GP4 0x00513c83
void __cdecl Savegame_SaveGameForStage(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x007c2e80) = 0;  // g_bGame_UnsavedProgress
    gp4::call_regs(0x00512f2a, *r);       // Savegame_PackStateToBuffer
    r->eax = GP4_GLOBAL(uint16_t, 0x0088f633);  // g_wGameFlow_StageId
    uint32_t command = 0x10;
    switch (r->eax) {
    case 0:
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0u));
        return;
    case 3:
        command = 0x16;
        break;
    case 4:
        command = 0x17;
        break;
    }
    r->eax = (r->eax & 0xffff0000u) | command;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}
GP4_IMPL(0x00513c83, Savegame_SaveGameForStage, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x512f2a+0x532379+0x532424+0x532431; gfields={0x0088f633:u16{=0,1,2,3,4,5}}")
