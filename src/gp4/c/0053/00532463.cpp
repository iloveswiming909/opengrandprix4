#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kGameMode = 0x007ad898;  // g_nGameMode

// The game mode menu. Item 0 selects mode 0, item 2 the quick laps mode 5; both then set
// or end the quick laps state. Returns the chosen item in eax.
// FUNCTION: GP4 0x00532463
void __cdecl FUN_00532463(gp4::Regs* r)
{
    gp4::call_regs(0x0052be10, *r);  // Controls_EnsureCalibratedOrFallBackToKeys
    r->eax = 0x2f6;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->esi = 0x0083e6a8;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
    const uint32_t item = r->eax;
    if (item == 0) {
        GP4_GLOBAL(uint32_t, kGameMode) = 0;
    } else {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(item, 2u));
        if (item != 2) {
            return;
        }
        GP4_GLOBAL(uint32_t, kGameMode) = 5;
    }
    gp4::call_regs(0x00532961, *r);  // Quicklaps_EnterOrLeaveAfterModeSelect
    r->eax = item;
}
GP4_IMPL(0x00532463, FUN_00532463, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x52be10+0x53c8af+0x532961")
