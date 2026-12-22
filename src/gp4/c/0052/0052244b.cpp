#include <gp4/gp4.h>
#include <gp4/flags.h>
#include <gp4/types/CarDynamicData.h>

#define currentView                 GP4_GLOBAL(uint32_t, 0x00645950)
#define raceClock                   GP4_GLOBAL(uint32_t, 0x0066d814)
#define playerDynamicData           GP4_GLOBAL(uint32_t, 0x0066d820)
#define DAT_0066d89e                GP4_GLOBAL(uint8_t,  0x0066d89e)
#define DAT_0066d89f                GP4_GLOBAL(uint8_t,  0x0066d89f)
#define g_wDrvAid_HotkeyHeldLatch   GP4_GLOBAL(uint16_t, 0x0066d8b0)
#define g_abControlBits             GP4_GLOBAL(uint8_t,  0x00679d18)
#define DAT_00679d19                GP4_GLOBAL(uint8_t,  0x00679d19)
#define DAT_00679d1a                GP4_GLOBAL(uint8_t,  0x00679d1a)
#define DAT_00679d1b                GP4_GLOBAL(uint8_t,  0x00679d1b)
#define DAT_00679d1c                GP4_GLOBAL(uint8_t,  0x00679d1c)
#define g_dwView_CockpitCarPtr      GP4_GLOBAL(uint32_t, 0x00679d2c)
#define g_dwView_FocusCarPtr        GP4_GLOBAL(uint32_t, 0x00679d30)
#define g_bDrvAid_LaunchCtrlOffRequest GP4_GLOBAL(uint8_t, 0x007a8e01)
#define g_wDrvAid_UserSelectedMask  GP4_GLOBAL(uint16_t, 0x007ad892)
#define sessionType                 GP4_GLOBAL(uint8_t,  0x007c2ea9)
#define g_nHudMsg0_ShowUntilTime    GP4_GLOBAL(uint32_t, 0x00852d48)
#define g_bReplay_PlaybackActive    GP4_GLOBAL(uint8_t,  0x00852d8c)
#define DAT_00852dfa                GP4_GLOBAL(uint8_t,  0x00852dfa)
#define DAT_00852dfb                GP4_GLOBAL(uint8_t,  0x00852dfb)
#define g_bSim_FastTickMode         GP4_GLOBAL(uint8_t,  0x0088f63a)
#define g_dwView_SecondViewActive   GP4_GLOBAL(uint32_t, 0x00a53ad0)

// Active-low hotkey edge detection, word latch/mask: the key is down while its bit of `key` is
// clear. On a fresh press (latch bit clear) the mask bit is toggled, the latch bit is set and cl
// is cleared so the merge's jne is not taken (returns true = run the toggled body). On release
// the latch bit is cleared and cl gets bit 7 so the jne is taken (returns false). While held the
// word test itself is non-zero, so the call is skipped with cl unchanged.
static bool KeyEdgeWord(uint8_t& key, uint8_t keyBit, uint16_t& latch, uint16_t& mask,
                        uint16_t bit, gp4::Regs* r) {
    if ((key & keyBit) == 0u) {
        if ((latch & bit) != 0u) return false;
        mask = static_cast<uint16_t>(mask ^ bit);
        latch = static_cast<uint16_t>(latch | bit);
        r->ecx &= 0xffffff00u;              // and cl, 0 -> ZF=1
        return true;
    }
    latch = static_cast<uint16_t>(latch & static_cast<uint16_t>(~bit));
    r->ecx |= 0x80u;                        // or cl, 0x80 -> ZF=0
    return false;
}

// Same for the byte-wide latch/mask pairs (pit request, G key).
static bool KeyEdgeByte(uint8_t& key, uint8_t keyBit, uint8_t& latch, uint8_t& mask,
                        uint8_t bit, gp4::Regs* r) {
    if ((key & keyBit) == 0u) {
        if ((latch & bit) != 0u) return false;
        mask = static_cast<uint8_t>(mask ^ bit);
        latch = static_cast<uint8_t>(latch | bit);
        r->ecx &= 0xffffff00u;
        return true;
    }
    latch = static_cast<uint8_t>(latch & static_cast<uint8_t>(~bit));
    r->ecx |= 0x80u;
    return false;
}

// Per-frame driving-aid hotkeys. Works on view 2 first when the second view is active and back on
// view 1 at the end. cl is threaded through the edge tests; eax ends as the raceClock value from
// entry and the flags are those of `cmp <entry clock>, raceClock` with CF forced to "clock changed".
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052244b
void __cdecl RaceKeys_HandleDrivingAidToggles(gp4::Regs* r) {
    const uint32_t savedClock = raceClock;
    if (g_dwView_SecondViewActive != 0u) {
        currentView = 2;
        r->eax = 2;
        gp4::call_regs(0x0051006c, *r);         // ViewCtx_LoadSlotToLive_CF
    }
    gp4::call_regs(0x00522387, *r);             // PitLcd_UpdatePerFrame_PlayerCar

    if (g_bSim_FastTickMode == 0u && g_bReplay_PlaybackActive == 0u) {
        if (KeyEdgeWord(DAT_00679d1a, 0x40, g_wDrvAid_HotkeyHeldLatch, g_wDrvAid_UserSelectedMask, 0x100, r)) {
            r->eax = 8;
            gp4::call_regs(0x005223fe, *r);     // DrvAid_OnToggled_RecalcAndShowHud
            gp4::call_regs(0x00520190, *r);     // DrvAid_ApplyBestLineRenderFlag
        }
    }

    if (g_bSim_FastTickMode == 0u || g_bReplay_PlaybackActive != 0u) {
        if (KeyEdgeWord(DAT_00679d1c, 0x80, g_wDrvAid_HotkeyHeldLatch, g_wDrvAid_UserSelectedMask, 0x0001, r)) {
            r->eax = 0;
            gp4::call_regs(0x005223fe, *r);
        }
        if (KeyEdgeWord(DAT_00679d1c, 0x40, g_wDrvAid_HotkeyHeldLatch, g_wDrvAid_UserSelectedMask, 0x0002, r)) {
            r->eax = 1;
            gp4::call_regs(0x005223fe, *r);
        }
        if (KeyEdgeWord(DAT_00679d1c, 0x20, g_wDrvAid_HotkeyHeldLatch, g_wDrvAid_UserSelectedMask, 0x0004, r)) {
            r->eax = 2;
            gp4::call_regs(0x005223fe, *r);
        }
        bool skipGear = false;
        if (KeyEdgeWord(DAT_00679d1c, 0x10, g_wDrvAid_HotkeyHeldLatch, g_wDrvAid_UserSelectedMask, 0x0008, r)) {
            r->eax = 3;
            gp4::call_regs(0x005223fe, *r);
            skipGear = g_bReplay_PlaybackActive != 0u;   // replay test sits on the fired path only
        }
        if (!skipGear &&
            KeyEdgeWord(DAT_00679d1a, 0x20, g_wDrvAid_HotkeyHeldLatch, g_wDrvAid_UserSelectedMask, 0x0200, r)) {
            r->eax = 9;
            gp4::call_regs(0x005223fe, *r);
            gp4::call_regs(0x0040f8d9, *r);     // DrvAid_UpdateSuggestedGearForCorner
        }
        if (KeyEdgeWord(DAT_00679d1c, 0x01, g_wDrvAid_HotkeyHeldLatch, g_wDrvAid_UserSelectedMask, 0x0010, r)) {
            r->eax = 4;
            gp4::call_regs(0x005223fe, *r);
        }

        r->esi = playerDynamicData;
        if (r->esi != 0u) {
            gp4::call_regs(0x004080d1, *r);     // Car_IsSteeringHelpBlocked_FlagE6_08Clear_CF
            if ((r->eflags & gp4::flags::CF) == 0u &&
                KeyEdgeWord(DAT_00679d1c, 0x08, g_wDrvAid_HotkeyHeldLatch, g_wDrvAid_UserSelectedMask, 0x0020, r)) {
                r->eax = 5;
                gp4::call_regs(0x005223fe, *r);
            }
        }

        if (g_bDrvAid_LaunchCtrlOffRequest != 0u) {
            GP4_GLOBAL(uint8_t, 0x007ad892) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x007ad892) & 0xbfu);
            g_bDrvAid_LaunchCtrlOffRequest = 0;
            r->eax = 6;
            gp4::call_regs(0x005223fe, *r);
        } else if (KeyEdgeWord(DAT_00679d1c, 0x04, g_wDrvAid_HotkeyHeldLatch, g_wDrvAid_UserSelectedMask, 0x0040, r)) {
            r->eax = 6;
            gp4::call_regs(0x005223fe, *r);
        }
    }

    if (g_bSim_FastTickMode == 0u && (DAT_00679d19 & 0x04u) == 0u) {
        g_nHudMsg0_ShowUntilTime = raceClock + 0x7d0;
    }

    if (g_bSim_FastTickMode == 0u || g_bReplay_PlaybackActive != 0u) {
        if (KeyEdgeByte(DAT_00679d1b, 0x20, DAT_0066d89f, DAT_0066d89e, 0x80, r)) {
            gp4::call_regs(0x00411295, *r);     // RaceKeys_TogglePitRequestKey
        }
    }

    if (g_bSim_FastTickMode == 0u) {
        if (KeyEdgeByte(g_abControlBits, 0x04, DAT_00852dfa, DAT_00852dfb, 0x80, r)) {
            r->esi = g_dwView_FocusCarPtr;
            if (r->esi == g_dwView_CockpitCarPtr && sessionType == 0x80u) {
                CarDynamicData* car = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));
                car->flagsLeds |= 4u;
                car->flagsLeds |= 1u;
                car->flagsLeds &= 0xdfu;
            }
        }
    }

    if (g_dwView_SecondViewActive != 0u) {
        currentView = 1;
        r->eax = 1;
        gp4::call_regs(0x0051006c, *r);         // ViewCtx_LoadSlotToLive_CF
    }

    const uint32_t now = raceClock;
    uint32_t f = gp4::flags::sub32(savedClock, now);
    f = (f & ~gp4::flags::CF) | (savedClock != now ? gp4::flags::CF : 0u);   // clc/stc
    r->eflags = gp4::flags::merge(r->eflags, f);
    r->eax = savedClock;                        // pop eax
}
GP4_IMPL(0x0052244b, RaceKeys_HandleDrivingAidToggles,
    "regs() -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x0088f63a:u32{=0,1}, 0x00852d8c:u32{=0,1}, 0x00a53ad0:u32{=0,1}, 0x007a8e01:u32{=0,1}, 0x007c2ea9:u32{0x80,0x20,0x40}, 0x0066d820:nptr[0xee]:bytes, 0x00679d30:u32{=0x0066d820,0x0066d824}, 0x00679d2c:u32{=0x0066d820,0x0066d824}}")
