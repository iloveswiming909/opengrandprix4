#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kDriverMenuDef = 0x0083ef8c;
static const uint32_t kNextItem = 0;
static const uint32_t kItemText = 0x0e;

static inline uint32_t NextItem(uint32_t item)
{
    return GP4_GLOBAL(uint32_t, item + kNextItem);
}

// Driver selection menu: shows the names of the selected team, its second name line and the selected driver in the
// menu's items 3 to 5, then runs the menu.
// FUNCTION: GP4 0x0052cd60
void __cdecl FUN_0052cd60(gp4::Regs* r)
{
    uint32_t item = NextItem(NextItem(NextItem(kDriverMenuDef)));
    const uint32_t team = GP4_GLOBAL(uint32_t, 0x00823690);  // g_nDriverSelect_SelectedTeamIndex
    GP4_GLOBAL(uint32_t, item + kItemText) = 0x007c2d4c + team * 13;
    item = NextItem(item);
    GP4_GLOBAL(uint32_t, item + kItemText) = 0x007c2ddb + GP4_GLOBAL(uint32_t, 0x00823690) * 13;
    gp4::Regs scratch = *r;
    gp4::call_regs(0x00503500, scratch);  // DriverSelect_FetchSelectedDriverIndexFromGui
    item = NextItem(item);
    GP4_GLOBAL(uint32_t, item + kItemText) = 0x007c2b3c + GP4_GLOBAL(uint32_t, 0x00823694) * 24;
    r->ecx = 0;
    r->eax = 0x2ed;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->esi = kDriverMenuDef;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
}
GP4_IMPL(0x0052cd60, FUN_0052cd60, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53c8af+0x503500; gfields={0x00823690:u32[0..10], 0x00823694:u32[0..21]}")
