#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kLoadHotLap = 0, kLoadPerformanceData = 1, kShowData = 2, kLeave = 3 };

static __declspec(noinline) void RunLapList(gp4::Regs* r)
{
    gp4::call_regs(0x00541fc0, *r);  // DatalogMenu_RunLapListMenu
}

// Menu "review performance": plays a saved hot lap, loads the performance data of a hot lap and shows it, or shows the
// data in memory; repeats until the player leaves.
// FUNCTION: GP4 0x005330b0
void __cdecl Menu_ReviewPerformance_RunMenu(gp4::Regs* r)
{
    for (;;) {
        r->eax = 0x2d4;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        gp4::Regs scratch = *r;
        gp4::call_regs(0x00503410, scratch);
        r->esi = 0x0084652c;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t item = r->eax < kLeave ? r->eax : kLeave;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x005330e0 + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x005330e0u));
        if (item == kLeave) {
            return;
        }
        if (item == kLoadHotLap) {
            gp4::call_regs(0x005133dc, *r);  // HotLap_LoadAndRunReviewMenu_CF
            continue;
        }
        if (item == kLoadPerformanceData) {
            gp4::call_regs(0x00531cc2, *r);  // ReviewPerf_LoadHotLapAndExtractData_CF
            if (r->eflags & gp4::flags::CF) {
                continue;
            }
        }
        RunLapList(r);
    }
}
GP4_IMPL(0x005330b0, Menu_ReviewPerformance_RunMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53c8af+0x5133dc+0x531cc2+0x541fc0; gfields={0x007ad894:i32, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,1,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
