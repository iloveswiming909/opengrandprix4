#include <gp4/gp4.h>
#include <gp4/flags.h>

// Calibration record of a graphics device (arrays of five resolutions).
enum {
    kDevice = 0,  // 0 = software, else the Direct3D device + 1
    kState = 5,
    kTested = 6,  // one bit per resolution
    kLowSlot = 0xc,
    kHighSlot = 0x10,
    kModes = 0x14,
    kFrameTimes = 0x28
};
enum { kStateNoMode = 2, kStateDone = 4, kStateRunning = 5 };

static __declspec(noinline) void SaveConfig(gp4::Regs* r)
{
    gp4::call_regs(0x0053118d, *r);  // SaveGConfigTxt
}

// Plays the calibration replay in the resolution of a slot and stores the measured frame time.
static __declspec(noinline) uint32_t TestSlot(gp4::Regs* r, uint32_t slotField)
{
    const uint32_t record = r->ebx;
    const uint32_t mode = GP4_GLOBAL(uint32_t, record + kModes + GP4_GLOBAL(uint32_t, record + slotField) * 4);
    GP4_GLOBAL(uint32_t, 0x007ad87c) = mode;  // g_nGfx_CurrentResolutionMode
    const uint32_t device = GP4_GLOBAL(uint32_t, record + kDevice);
    if (device == 0) {
        GP4_GLOBAL(uint32_t, 0x007ad870) = mode;  // g_anGfx_ChosenModeByDevRecord_3
        GP4_GLOBAL(uint8_t, 0x007ad869) = 0;      // g_bGfx_D3DModeFlag_AlwaysFF
    } else {
        GP4_GLOBAL(uint32_t, 0x007ad86c) = device - 1;  // g_nGfx_SelectedD3DDeviceIndex
        GP4_GLOBAL(uint32_t, 0x007ad874 + (device - 1) * 4) = mode;
        GP4_GLOBAL(uint8_t, 0x007ad869) = 0xff;
    }
    gp4::call_regs(0x00530dda, *r);  // GfxDetail_LoadCalibTestSettingsToActive
    gp4::call_regs(0x00538a96, *r);  // MemBlocks_CalcSizesForCurrentSettings
    GP4_GLOBAL(uint8_t, record + kState) = kStateRunning;
    SaveConfig(r);
    gp4::call_regs(0x005134c4, *r);  // GfxCalib_LoadAndPlayCalibReplay_CF
    const uint32_t frameTime = GP4_GLOBAL(uint32_t, 0x007a8df0);  // g_nGfxCalib_MeasuredFrameTime_fx16
    const uint32_t slot = GP4_GLOBAL(uint32_t, record + slotField);
    GP4_GLOBAL(uint32_t, record + kFrameTimes + slot * 4) = frameTime;
    GP4_GLOBAL(uint8_t, record + kTested) |= GP4_GLOBAL(uint8_t, 0x008273de + slot);  // g_abGfxCalib_SlotBit_5
    return frameTime;
}

// Measures a graphics device (record in ebx) in a low and a high resolution. All registers are kept (pushal/popal).
// FUNCTION: GP4 0x00530c2d
void __cdecl GfxCalib_AutoTestRecord_EBX(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    const uint32_t record = regs.ebx;
    gp4::call_regs(0x00530d81, regs);  // GfxCalib_PickLowRefSlotAvailable_CF
    if (regs.eflags & gp4::flags::CF) {
        GP4_GLOBAL(uint8_t, record + kState) = kStateNoMode;
        r->eflags = regs.eflags;
        return;
    }
    gp4::call_regs(0x00530dab, regs);  // GfxCalib_PickHighRefSlotAvailable_CF
    if (regs.eflags & gp4::flags::CF) {
        GP4_GLOBAL(uint32_t, record + kHighSlot) = GP4_GLOBAL(uint32_t, record + kLowSlot);
    }
    const uint32_t frameTime = TestSlot(&regs, kLowSlot);
    // The original compares the frame time, not the number of the high slot, with the low slot.
    if (frameTime != GP4_GLOBAL(uint32_t, record + kLowSlot)) {
        TestSlot(&regs, kHighSlot);
    }
    GP4_GLOBAL(uint8_t, record + kState) = kStateDone;
    SaveConfig(&regs);
    r->eflags = regs.eflags;
}
GP4_IMPL(0x00530c2d, GfxCalib_AutoTestRecord_EBX, "regs(eax:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32, ebx:ptr[0x440]:{0:u32[0..3], 4:u32, 8:u32, 0xc:u32[0..4], 0x10:u32[0..4], 0x14:u32{0,0,0,1,5}, 0x18:u32{0,0,0,1,5}, 0x1c:u32{0,0,0,1,5}, 0x20:u32{0,0,0,1,5}, 0x24:u32{0,0,0,1,5}, 0x28:u32, 0x2c:u32, 0x30:u32, 0x34:u32, 0x38:u32, 0x3c:u32, 0x40:u32}) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+order_008273f7; model=0x530dda+0x538a96+0x53118d+0x5134c4; gfields={0x00827401:u8{=3}, 0x00827402:u8{=4}, 0x00827403:u8{=2}, 0x00827404:u8{=1}, 0x00827405:u8{=0}, 0x00827406:u8{=0}, 0x00827407:u8{=0}, 0x008273de:u8{=1}, 0x008273df:u8{=2}, 0x008273e0:u8{=4}, 0x008273e1:u8{=8}, 0x008273e2:u8{=16}, 0x008273e3:u8{=0}, 0x008273e4:u8{=2}}")
