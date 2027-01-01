#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kCockpitCar = 0x00679d2c;     // g_dwView_CockpitCarPtr
static const uint32_t kPlayerCar = 0x0066d820;      // playerDynamicData
static const uint32_t kFadeInStart = 0x0088f5ec;    // g_nScreenFade_FadeInStartTime
static const uint32_t kClutchBits = 0x00679d1b;     // DAT_00679d1b
enum { kExitSession = 0x20, kButtonPressed = 0x10, kKeySpace = 0x20 };

static __declspec(noinline) bool PlayerInCockpit()
{
    return GP4_GLOBAL(uint32_t, kCockpitCar) == GP4_GLOBAL(uint32_t, kPlayerCar);
}

// Input and screen fade of one tick while the pit display holds the picture.
static void HandleInput(gp4::Regs* r)
{
    gp4::call_regs(0x0051d4e5, *r);  // Input_ResetControlBits
    if (GP4_GLOBAL(uint8_t, 0x0066d8b8) & 0x20) {
        GP4_GLOBAL(uint8_t, kClutchBits) = 0xff;
        r->ecx = (r->ecx & 0xffffff00u) | kKeySpace;
        gp4::call_regs(0x00510e04, *r);  // Input_IsKeyDown_ZF
        if (r->eflags & gp4::flags::ZF)
            GP4_GLOBAL(uint8_t, kClutchBits) &= 0xef;
    }
    gp4::call_regs(0x00521711, *r);  // Pause_HandleKeysInReplayOrFrozen
    const int32_t fadeStart = GP4_GLOBAL(int32_t, kFadeInStart);
    if (fadeStart != 0 && static_cast<int32_t>(GP4_GLOBAL(uint32_t, 0x0066d814) - static_cast<uint32_t>(fadeStart)) >= 0) {
        GP4_GLOBAL(int32_t, kFadeInStart) = 0;
        gp4::call_regs(0x00510f05, *r);  // ScreenFade_StartFadeInFromSavedPalette
    }
    gp4::call_regs(0x0051d7e2, *r);  // Input_ReapplyControlSetsAtSessionStartTime
    gp4::call_regs(0x0051d801, *r);  // Input_PollJoystickButtonsOnly
    gp4::call_regs(0x0051d856, *r);  // Input_UpdatePlayerCarControls
}

// Runs the simulation while the player looks at the pit display in the cockpit, until the display has to be drawn again
// (g_bPitLcd_FreezeScreenActive), the player does something else or the session ends.
// FUNCTION: GP4 0x00524273
void __cdecl FUN_00524273(gp4::Regs* r)
{
    const uint32_t cockpit = GP4_GLOBAL(uint32_t, kCockpitCar);
    const uint32_t player = GP4_GLOBAL(uint32_t, kPlayerCar);
    r->esi = cockpit;
    r->eflags = gp4::flags::merge(r->eflags, cockpit != player ? gp4::flags::sub32(cockpit, player) : gp4::flags::logic32(cockpit));
    if (cockpit == player && cockpit != 0) {
        gp4::call_regs(0x0040fa01, *r);  // Player_ClearInputsAndLinkGarageRequest
        while (PlayerInCockpit()) {
            HandleInput(r);
            gp4::call_regs(0x0040f943, *r);  // Sim_Tick
            if (GP4_GLOBAL(uint8_t, 0x007c2ead) & kExitSession) break;  // g_bSession_ExitReasonBits
            if (!PlayerInCockpit()) break;
            r->esi = GP4_GLOBAL(uint32_t, kCockpitCar);
            gp4::call_regs(0x00521eb0, *r);  // PitLcd_ReadCursorKeysNoAutoRepeat
            if (GP4_GLOBAL(uint8_t, 0x0066d8e4) == 0xff && (GP4_GLOBAL(uint8_t, r->esi + 0x6f) & kButtonPressed)) break;
            const uint8_t redraw = GP4_GLOBAL(uint8_t, 0x00852d70);  // g_bHud_RedrawRequest
            if (redraw != 0) {
                r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(redraw));
                GP4_GLOBAL(uint8_t, 0x00852d99) = 0xff;  // g_bPitLcd_FreezeScreenActive
                return;
            }
        }
        gp4::call_regs(0x005208f8, *r);  // HotLapInput_WriteTimeMarker
    }
    GP4_GLOBAL(uint8_t, 0x0066d8e5) = 0xff;  // g_bPitLcd_KeyHeld
}
GP4_IMPL(0x00524273, FUN_00524273, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+keys_008245a0; model=0x40fa01+0x51d4e5+0x521711+0x510f05+0x51d7e2+0x51d801+0x51d856+0x40f943+0x521eb0+0x5208f8; gfields={0x00679d2c:u32{=0x0066fef0,0x0066fef0,0x0066fef0,0x0067020c,0}, 0x0066d820:u32{=0x0066fef0,0x0066fef0,0x0066fef0,0}, 0x0066d8b8:u8{=0,0x20}, 0x0088f5ec:u32{=0,0,1000,0x10000,900000}, 0x0066d814:u32{=1000,5000,0x10001}}")
