#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>

#define g_bSave_IsReplayOnlyFile GP4_GLOBAL(uint8_t, 0x007c2e82)
#define g_bNet_SessionState GP4_GLOBAL(uint8_t, 0x007ab020)
#define driverStatusEnabled GP4_GLOBAL(uint8_t, 0x007aafd4)
#define playerDynamicData GP4_GLOBAL(CarDynamicData*, 0x0066d820)
#define driverStatusData GP4_GLOBAL(CarDynamicData*, 0x0066d828)
#define g_dwSkyMess_CurrentTextBlockPtr GP4_GLOBAL(uint32_t, 0x00852d38)
#define g_dwHudMsg_ActiveBits GP4_GLOBAL(uint32_t, 0x00852d64)
#define g_dwView_ScreenBufTopLeftPtr GP4_GLOBAL(uint32_t, 0x00874ee4)
#define g_dwView_2dBufferBasePtr GP4_GLOBAL(uint32_t, 0x00874ef0)
#define DAT_0088fd9d GP4_GLOBAL(uint8_t, 0x0088fd9d)
#define g_dwHudMsg_ActiveBitsAtFrameStart GP4_GLOBAL(uint32_t, 0x0088fdbc)
#define g_bSplitHud_BuiltThisFrame GP4_GLOBAL(uint8_t, 0x00891520)
#define g_wHudMsg_ClearAllShiftReg GP4_GLOBAL(uint16_t, 0x00852d68)
#define g_bView_Mode GP4_GLOBAL(uint8_t, 0x0066d7a4)
#define quickLapsMode GP4_GLOBAL(uint8_t, 0x007c2e75)
#define sessionType GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define g_dwView_FocusCarPtr GP4_GLOBAL(CarDynamicData*, 0x00679d30)
#define g_nPitStopClock_ElapsedMs GP4_GLOBAL(uint32_t, 0x0066d854)
#define g_nHudMsg0_ShowUntilTime GP4_GLOBAL(uint32_t, 0x00852d48)
#define g_nHudMsg_FastestLapShowUntil GP4_GLOBAL(uint32_t, 0x00852d44)
#define raceClock GP4_GLOBAL(uint32_t, 0x0066d814)
#define g_nHudMsg_CarIsOutShowUntil GP4_GLOBAL(uint32_t, 0x0066d84c)
#define g_wHudMsg_CarIsOutScanCarOfs GP4_GLOBAL(uint16_t, 0x0066d8a8)
#define g_dwHudMsg_RetiredCarPtr GP4_GLOBAL(CarDynamicData*, 0x0066d818)
#define g_nHudMsg_CarIsOutStartTime GP4_GLOBAL(uint32_t, 0x0066d858)
#define g_dwRace_WinnerCarPtr GP4_GLOBAL(uint32_t, 0x0066d824)
#define g_nHudMsg_InPitsShowUntil GP4_GLOBAL(uint32_t, 0x0066d850)
#define g_wHudMsg_InPitsScanCarOfs GP4_GLOBAL(uint16_t, 0x0066d8a6)
#define g_bSession_OverFlag GP4_GLOBAL(uint8_t, 0x0066d870)
#define g_bHudMsg_BlockNewMsgs GP4_GLOBAL(uint8_t, 0x0066d8a1)
#define g_bFrame_ForceFullRedraw GP4_GLOBAL(uint8_t, 0x006f3b7c)

static const uint32_t kCarArray = 0x0066fef0;

static inline CarDynamicData* CarAtOffset(uint32_t ofs) {
    return reinterpret_cast<CarDynamicData*>(GP4_ARRAY(uint8_t, 0x0066fef0) + ofs);
}

// Per-frame manager of the HUD text messages: picks which message bit of g_dwHudMsg_ActiveBits is
// shown, with the builders drawing into the 2D buffer (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00517f79
void __cdecl HudMsg_UpdateAllPerFrame(gp4::Regs* regs) {
    // The original saves no registers: esi and edi leave with whatever it or its callees loaded last.
    gp4::Regs& r = *regs;
    if (g_bSave_IsReplayOnlyFile == 0xff) {
        return;
    }
    if (g_bNet_SessionState == 2) {
        gp4::call_regs(0x00517373, r);
    }
    if (driverStatusEnabled != 0) {
        CarDynamicData* car = playerDynamicData;
        r.esi = reinterpret_cast<uint32_t>(car);
        bool flag = car != 0 && (car->drivingAids & 0x80) != 0;
        if (!flag) {
            car = driverStatusData;
            r.esi = reinterpret_cast<uint32_t>(car);
            if (car != 0 && (car->drivingAids & 0x80) != 0) {
                gp4::call_regs(0x00481400, r);
                flag = true;
            }
        }
        if (flag) {
            gp4::call_regs(0x00481460, r);
            g_dwSkyMess_CurrentTextBlockPtr = r.eax;
        }
    }

    const uint32_t oldBits = g_dwHudMsg_ActiveBits;
    const uint32_t oldScreen = g_dwView_ScreenBufTopLeftPtr;
    g_dwView_ScreenBufTopLeftPtr = g_dwView_2dBufferBasePtr;
    DAT_0088fd9d = 1;
    g_dwHudMsg_ActiveBitsAtFrameStart = g_dwHudMsg_ActiveBits;
    g_bSplitHud_BuiltThisFrame = 0;
    g_wHudMsg_ClearAllShiftReg <<= 1;
    if ((int16_t)g_wHudMsg_ClearAllShiftReg < 0 && g_bView_Mode > 1) {
        g_dwHudMsg_ActiveBits = 0;
    }
    if (quickLapsMode == 0xff || sessionType == 0x44) {
        gp4::call_regs(0x00516e5b, r);
        if (!(r.eflags & gp4::CF)) {
            g_dwHudMsg_ActiveBits &= 0xfffffbff;
        }
    }

    do {
        CarDynamicData* focus = g_dwView_FocusCarPtr;
        r.esi = reinterpret_cast<uint32_t>(focus);
        if (focus->flags_0x7B & 0x20) {
            break;
        }
        if (g_bView_Mode == 0 && g_nPitStopClock_ElapsedMs != 0) {
            g_dwHudMsg_ActiveBits &= 0xfffffffe;
            g_dwHudMsg_ActiveBits &= 0xfffffff7;
            g_dwHudMsg_ActiveBits &= 0xffffff7f;
            g_dwHudMsg_ActiveBits &= 0xfffffeff;
            g_dwHudMsg_ActiveBits &= 0xfffffdff;
            gp4::call_regs(0x00517e98, r);
            break;
        }
        g_dwHudMsg_ActiveBits &= 0xffffffef;
        if (g_bSplitHud_BuiltThisFrame != 0) {
            gp4::call_regs(0x00517105, r);
            if (r.eflags & gp4::CF) {
                g_dwHudMsg_ActiveBits &= 0x400;
                g_dwHudMsg_ActiveBits |= 0x800;
                break;
            }
        }
        g_dwHudMsg_ActiveBits &= 0xfffff7ff;
        if (g_nHudMsg0_ShowUntilTime != 0) {
            g_dwHudMsg_ActiveBits &= 0xfffffff7;
            g_dwHudMsg_ActiveBits &= 0xffffff7f;
            g_dwHudMsg_ActiveBits &= 0xfffffeff;
            g_dwHudMsg_ActiveBits &= 0xfffffdff;
            gp4::call_regs(0x0051739a, r);
            break;
        }
        g_dwHudMsg_ActiveBits &= 0xfffffffe;
        if ((int8_t)sessionType >= 0) {
            break;
        }
        if (g_nHudMsg_FastestLapShowUntil != 0) {
            g_dwHudMsg_ActiveBits &= 0xffffff7f;
            g_dwHudMsg_ActiveBits &= 0xfffffff7;
            g_dwHudMsg_ActiveBits &= 0xfffffdff;
            gp4::call_regs(0x005175cc, r);
            if (g_nHudMsg_FastestLapShowUntil != 0 &&
                (int32_t)(raceClock - g_nHudMsg_FastestLapShowUntil) >= 0) {
                g_nHudMsg_FastestLapShowUntil = 0;
                g_dwHudMsg_ActiveBits &= 0xfffffeff;
                g_wHudMsg_ClearAllShiftReg = 0x6000;
            }
            break;
        }
        g_dwHudMsg_ActiveBits &= 0xfffffeff;

        bool carIsOut = g_nHudMsg_CarIsOutShowUntil != 0;
        if (!carIsOut) {
            g_dwHudMsg_ActiveBits &= 0xfffffff7;
            uint16_t ofs = (uint16_t)(g_wHudMsg_CarIsOutScanCarOfs + 0x41c);
            if (ofs >= 0x5a68) {
                ofs = 0;
            }
            g_wHudMsg_CarIsOutScanCarOfs = ofs;
            CarDynamicData* car = CarAtOffset((uint32_t)(int32_t)(int16_t)ofs);
            r.esi = reinterpret_cast<uint32_t>(car);
            if (!(car->pitFlags & 8) && (car->flags_0x7A & 0x20) && !(car->pitFlags & 4)) {
                car->pitFlags |= 8;
                g_dwHudMsg_RetiredCarPtr = car;
                g_nHudMsg_CarIsOutStartTime = raceClock;
                g_nHudMsg_CarIsOutShowUntil = raceClock;
                g_nHudMsg_CarIsOutShowUntil += 0x1388;
                carIsOut = true;
            }
        }
        if (carIsOut) {
            gp4::call_regs(0x0051754b, r);
            g_dwHudMsg_ActiveBits &= 0xffffff7f;
            if (g_nHudMsg_CarIsOutShowUntil != 0 &&
                (int32_t)(raceClock - g_nHudMsg_CarIsOutShowUntil) >= 0) {
                g_nHudMsg_CarIsOutShowUntil = 0;
                g_dwHudMsg_ActiveBits &= 0xfffffff7;
                g_wHudMsg_ClearAllShiftReg = 0x6000;
            }
            break;
        }
        if (g_dwRace_WinnerCarPtr != 0) {
            gp4::call_regs(0x0051769c, r);
            break;
        }
        g_dwHudMsg_ActiveBits &= 0xffffff7f;

        bool inPits = g_nHudMsg_InPitsShowUntil != 0;
        if (!inPits) {
            uint16_t ofs = (uint16_t)(g_wHudMsg_InPitsScanCarOfs + 0x41c);
            if (ofs >= 0x5a68) {
                ofs = 0;
            }
            g_wHudMsg_InPitsScanCarOfs = ofs;
            CarDynamicData* car = CarAtOffset(ofs);
            r.esi = reinterpret_cast<uint32_t>(car);
            if (!(car->flags_0x7A & 0x80) && !(car->flags_0x7A & 0x20) && !(car->pitFlags & 4) &&
                (car->flagsRaceFlags & 8)) {
                g_nHudMsg_InPitsShowUntil = raceClock;
                g_nHudMsg_InPitsShowUntil += 0xfa0;
                inPits = true;
            }
        }
        if (inPits) {
            gp4::call_regs(0x0051771d, r);
            if (g_nHudMsg_InPitsShowUntil == 0 ||
                (int32_t)(raceClock - g_nHudMsg_InPitsShowUntil) < 0) {
                break;
            }
            CarDynamicData* shown = CarAtOffset(g_wHudMsg_InPitsScanCarOfs);
            r.esi = reinterpret_cast<uint32_t>(shown);
            shown->flagsRaceFlags &= 0xf7;
        }
        g_nHudMsg_InPitsShowUntil = 0;
        g_dwHudMsg_ActiveBits &= 0xfffffdff;
    } while (false);

    if (g_bSession_OverFlag != 0) {
        g_dwHudMsg_ActiveBits &= 0xfffffffb;
        gp4::call_regs(0x005174cb, r);
    } else {
        g_dwHudMsg_ActiveBits &= 0xffffffdf;
        g_dwHudMsg_ActiveBits &= 0xffffffbf;
        if (g_dwSkyMess_CurrentTextBlockPtr != 0) {
            r.eax = 2;
            gp4::call_regs(0x0051d187, r);
        }
        g_dwHudMsg_ActiveBits &= 0xfffffffb;
    }
    DAT_0088fd9d = 0x80;
    g_dwView_ScreenBufTopLeftPtr = oldScreen;
    if (oldBits != g_dwHudMsg_ActiveBits) {
        g_bFrame_ForceFullRedraw = 0xff;
    }
}
GP4_IMPL(0x00517f79, HudMsg_UpdateAllPerFrame, "regs() -> (esi, edi); globals=fuzz:i32; gfields={0x007c2e82:u8{0xff,0,0,0,1}, 0x007ab020:u8{0,2}, 0x007aafd4:u8{0,1}, 0x0066d820:nptr[0x420]:{0x78:u8{0,0x80}}, 0x0066d828:nptr[0x420]:{0x78:u8{0,0x80}}, 0x00852d64:u32, 0x00852d68:u16{0,0x4000,0x6000,0x8000}, 0x0066d7a4:u8{0,1,2}, 0x007c2e75:u8{0xff,0}, 0x007c2ea9:u8{0x44,0,0x80,0x80,0xc0}, 0x00679d30:ptr[0x420]:{0x7b:u8{0,0,0,0x20}}, 0x00891520:u8{0,1}, 0x0066d854:u32{=0,1000}, 0x00852d48:u32{=0,0,1000}, 0x00852d44:u32{=0,0,1000,20000}, 0x0066d814:u32{=1000,6000,10000,20000}, 0x0066d84c:u32{=0,0,1000,20000}, 0x0066d850:u32{=0,0,1000,20000}, 0x0066d824:nptr[0x420]:bytes, 0x0066d870:u8{0,1}, 0x0066d818:ptr[0x420]:bytes,0x00852d38:u32{0,1}, 0x0066d8a1:u8{0,1}, 0x0066d8a6:u16{=0,0x41c,0x838,0x564c}, 0x0066d8a8:u16{=0,0x41c,0x838,0x564c}, 0x0066ff6a*22/1052:u8{0,0,0x20,0x80}, 0x0066ff73*22/1052:u8{0,8}, 0x0066ff7d*22/1052:u8{0,0,4,8}}")
