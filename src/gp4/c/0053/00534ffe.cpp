#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kIsConnected = 0x007aafd3;     // g_bNetLink_IsConnected
static const uint32_t kLinkMenu = 0x008479ae;        // g_abLinkMenu_Def
static const uint32_t kSettingsMenu = 0x00847dfd;    // g_abLinkSettingsMenu_Def
static const uint32_t kNoNameMenu = 0x00847d3b;      // shown while 0x007ab4bc is 0

// Link menu. Items: 0 and 1 leave it, 2 connects or disconnects (two-computer link or network session), 3 opens the
// settings, which only one of two linked machines may do at a time, 4 opens the phone book.
// FUNCTION: GP4 0x00534ffe
void __cdecl FUN_00534ffe(gp4::Regs* r)
{
    for (;;) {
        r->eax = 0x2fb;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        gp4::call_regs(0x005350e1, *r);  // LinkMenu_RefreshItemStates
        r->esi = kLinkMenu;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t item = r->eax < 4 ? r->eax : 4;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x0053502c + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x0053502cu));

        if (item == 4) {
            gp4::call_regs(0x005350cc, *r);  // phone book, then the original link menu again
            return;
        }
        if (item == 3) {
            gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
            if (r->eflags & gp4::flags::CF) {
                r->eax = 0x2fc;
                gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
                r->esi = kSettingsMenu;
                gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
                gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
            }
            continue;
        }
        if (item == 2) {
            const uint8_t connected = GP4_GLOBAL(uint8_t, kIsConnected);
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(connected, 0xffu));
            if (connected == 0xff) {
                gp4::call_regs(0x005357c7, *r);                     // LinkMenu_Disconnect
            } else if (GP4_GLOBAL(uint32_t, 0x007ab4b8) == 0) {     // g_dwNet_SessionKind_0Link_1Network
                gp4::call_regs(0x005353a5, *r);                     // LinkMenu_ConnectTwoPcLink_CF
                if (r->eflags & gp4::flags::CF) {
                    continue;
                }
            } else {
                while (GP4_GLOBAL(uint8_t, 0x007ab4bc) == 0) {
                    r->esi = kNoNameMenu;
                    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
                    const uint32_t answer = r->eax < 1 ? r->eax : 1;
                    r->eax = 0x00535088 + answer * 4;
                    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(answer * 4, 0x00535088u));
                    if (answer == 1) {
                        gp4::call_regs(0x00535090, *r);  // back to the (original) link menu
                        return;
                    }
                }
                r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, 0x007ab4bc), 0u));
                gp4::call_regs(0x0053f64d, *r);  // Net_RunSessionFromMenu
            }
        }
        gp4::call_regs(0x005350d6, *r);  // copies the link state to 0x007aafd4
        return;
    }
}
GP4_IMPL(0x00534ffe, FUN_00534ffe, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+idx_00535239+sel_0053aab9+mode_007aafd3; model=0x53c8af+0x53c8c8+0x54acd3+0x54ad3c+0x5353a5+0x53f64d+0x5350cc+0x535090; gfields={0x007aafd3:u8{=0,0,0,0xff}, 0x007ab4b8:u32{=1,1,1,0}, 0x007ab4bc:u8{=0,0x41}, 0x007ab4b4:u32{=0,1,2,2,3,3,4,4}, 0x007ab1a0:u8{=0,0xff}}")
