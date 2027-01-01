#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kCmdSaveTypeMenu = 0x6a };
enum { kSaveGame = 0, kSaveHotLap = 1, kSaveNothing = 2 };

// Whether only the game can be saved here, so no question is needed.
static bool OnlyGameCanBeSaved(uint32_t stage)
{
    return stage == 3 || stage == 4 || GP4_GLOBAL(uint8_t, 0x007aafd4) == 0xff  // driverStatusEnabled
           || GP4_GLOBAL(uint32_t, 0x007a9124) == 0;                            // g_nHotLap_StoredLapCount
}

// Options item "save": saves the game or, after a question, the hot lap.
// FUNCTION: GP4 0x00513c19
void __cdecl Options_SaveSelected(gp4::Regs* r)
{
    const uint32_t stage = GP4_GLOBAL(uint16_t, 0x0088f633);  // g_wGameFlow_StageId
    r->eax = stage;
    if (stage == 0) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(0u, 0u));
        return;
    }
    if (!OnlyGameCanBeSaved(stage)) {
        r->eax = (r->eax & 0xffff0000u) | kCmdSaveTypeMenu;
        gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
        const uint32_t answer = r->eax < kSaveNothing ? r->eax : kSaveNothing;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x00513c60 + answer * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(answer * 4, 0x00513c60u));
        if (answer == kSaveNothing) {
            return;
        }
        if (answer == kSaveHotLap) {
            gp4::call_regs(0x00513cc5, *r);  // Savegame_SaveHotLap_KeepExitBits
            return;
        }
    }
    gp4::call_regs(0x00513c83, *r);  // Savegame_SaveGameForStage
}
GP4_IMPL(0x00513c19, Options_SaveSelected, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5335ac+0x513cc5+0x513c83; gfields={0x0088f633:u16{=0,1,2,2,3,4,5,1,2}, 0x007aafd4:u8{=0,0,0,0xff}, 0x007a9124:u32{=0,1,1,2}}")
