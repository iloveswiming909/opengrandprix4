#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kGraphicsMenu = 0x00843404;  // g_abGraphicsMenu_Def
enum { kMenuAccept = 0, kMenuCancel = 1, kMenuAdvanced = 2 };

// Graphics menu without a link: refreshes and runs the menu until it is accepted or cancelled; the advanced item opens
// the detail menus. Accepting copies the settings back and rebuilds the replay buffer when its length changed.
// FUNCTION: GP4 0x0052faa1
void __cdecl GfxMenu_RunLocalLoop(gp4::Regs* r)
{
    gp4::call_regs(0x0052fe4b, *r);  // GfxMenu_SetupRenderDeviceItem
    for (;;) {
        r->eax = 0x2f5;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        gp4::call_regs(0x0052fe95, *r);  // GfxMenu_RefreshItems
        r->esi = kGraphicsMenu;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t choice = r->eax < kMenuAdvanced ? r->eax : kMenuAdvanced;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x0052fad4 + choice * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(choice * 4, 0x0052fad4u));
        if (choice == kMenuAdvanced) {
            gp4::call_regs(0x0052fcbf, *r);  // GfxDetailMenu_RunAdvancedLoop
            continue;
        }

        if (choice == kMenuCancel) {
            const uint32_t flags = r->eflags;
            gp4::call_regs(0x005012a0, *r);  // GfxMenu_CopyCfgTogglesToMenuBytes
            r->eflags = flags;
            return;
        }

        const uint32_t replaySeconds = GP4_GLOBAL(uint16_t, 0x007ad88c);  // g_nReplay_LengthSeconds
        r->eax = replaySeconds / 3u;
        r->edx = replaySeconds % 3u;
        r->ecx = 3;
        const uint32_t slotCount = GP4_GLOBAL(uint32_t, 0x007a8e1c);  // g_nReplaySnap_PeriodicSlotCount
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->eax, slotCount));
        if (r->eax != slotCount) {
            gp4::call_regs(0x00537508, *r);  // ReplaySnap_ReallocBufferAndInitLayout
        }
        const uint32_t flags = r->eflags;
        gp4::call_regs(0x00501260, *r);  // copies the menu's choices to the settings
        r->eflags = flags;
        return;
    }
}
GP4_IMPL(0x0052faa1, GfxMenu_RunLocalLoop, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+count_007a97a4+flag_00827164+dev_0053106d+cb_00531648+bits_007ad844+menu_0052fe95; model=0x53c8af+0x52fcbf+0x501260; gfields={0x007ad830:u8, 0x007ad832:u8{=0,1,2,3}, 0x00a662b8:u32{=0,1}, 0x007ad835*6/1:u8{=0,1}, 0x007ad87c:u32{=0,1,2,3}, 0x007ad88c:u16{=0,15,30,60,90}, 0x007a8e1c:u32{=0,5,10,20,30}}")
