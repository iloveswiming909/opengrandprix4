#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kCmdOptionsMenu = 8, kLeave = 7 };

static __declspec(noinline) void RunItem(gp4::Regs* r, uint32_t item)
{
    switch (item) {
    case 0: gp4::call_regs(0x00513be7, *r); break;  // Options_RunControlsMenu
    case 1: gp4::call_regs(0x00513c0f, *r); break;  // Options_RunDrivingAidsMenu
    case 2: gp4::call_regs(0x00513c05, *r); break;  // Options_RunRaceOptionsMenu
    case 3: gp4::call_regs(0x00513bf1, *r); break;  // Options_RunGraphicsMenu
    case 4: gp4::call_regs(0x00513bfb, *r); break;  // Options_RunSoundMenu
    case 5: gp4::call_regs(0x00513c19, *r); break;  // Options_SaveSelected
    case 6: gp4::call_regs(0x00513c79, *r); break;  // Options_QuitGame_NoReturn
    default: break;
    }
}

// Options menu loop: runs the chosen item until the player leaves. The registers are kept (pushal/popal).
// FUNCTION: GP4 0x00513b74
void __cdecl Menu_RunOptionsMenuLoop(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    for (;;) {
        regs.eax = (regs.eax & 0xffff0000u) | kCmdOptionsMenu;
        gp4::call_regs(0x00531f9c, regs);  // DispatchCommand_ByOpcodeTable
        if (regs.eax >= kLeave) {
            break;
        }
        RunItem(&regs, regs.eax);
    }
    // The flags of the original's jump table address.
    r->eflags = gp4::flags::merge(regs.eflags, gp4::flags::add32(kLeave * 4, 0x00513b94u));
}
GP4_IMPL(0x00513b74, Menu_RunOptionsMenuLoop, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x532258+0x513be7+0x513c0f+0x513c05+0x513bf1+0x513bfb+0x513c19+0x513c79")
