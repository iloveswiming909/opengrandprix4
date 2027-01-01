#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kNumDialogs = 8;

static __declspec(noinline) void RunDeleteDialog(gp4::Regs* r, uint32_t line)
{
    switch (line) {
    case 0: gp4::call_regs(0x005365cb, *r); break;  // saved games
    case 1: gp4::call_regs(0x00536622, *r); break;  // saved games, on both linked machines
    case 2: gp4::call_regs(0x00529f67, *r); break;  // car set-ups for one track
    case 3: gp4::call_regs(0x00529fb0, *r); break;  // car set-ups for all tracks
    case 4: gp4::call_regs(0x0052bed2, *r); break;  // control sets
    case 5: gp4::call_regs(0x0052cf1a, *r); break;  // driver names
    case 6: gp4::call_regs(0x0054397d, *r); break;  // performance files
    case 7: gp4::call_regs(0x0054facf, *r); break;  // lap records
    default: break;
    }
}

// Menu "delete files": opens the dialog of the chosen line until the player leaves the menu or chooses the last line.
// FUNCTION: GP4 0x0053272f
void __cdecl Menu_Utilities_RunDeleteFilesMenu(gp4::Regs* r)
{
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) {
        return;
    }
    for (;;) {
        r->esi = 0x0084c642;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        if (r->eax != 0) {
            break;
        }
        const uint32_t line = GP4_GLOBAL(uint32_t, 0x00827f7b);
        if (line >= kNumDialogs) {
            break;
        }
        RunDeleteDialog(r, line);
    }
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
}
GP4_IMPL(0x0053272f, Menu_Utilities_RunDeleteFilesMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54acd3+0x53c8af+0x54ad3c+0x5365cb+0x536622+0x529f67+0x529fb0+0x52bed2+0x52cf1a+0x54397d+0x54facf; gfields={0x00827f7b:u32[0..10]}")
