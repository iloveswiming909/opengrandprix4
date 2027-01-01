#include <gp4/gp4.h>
#include <gp4/flags.h>

// Goes from the 3D game back to the menus: memory, screen, input and the network flag of the menus.
// FUNCTION: GP4 0x00532065
void __cdecl Menu_Op04_LeaveRaceReturnToMenus(gp4::Regs* r)
{
    const uint32_t noForce[4] = {0, 0, 1, 1};
    gp4::call_regs_stdcall(0x005069d0, *r, noForce);  // FF_SetEffect
    const uint32_t menuMode[1] = {1};
    gp4::call_regs_stdcall(0x005374d0, *r, menuMode);  // MemBlocks_SwitchMode
    gp4::call_regs(0x0053872f, *r);  // MemBlk_ResetImmWorkspaceAllocator
    GP4_GLOBAL(uint8_t, 0x00824648) = 0xff;  // g_bKeyQueue_Enabled
    GP4_GLOBAL(uint32_t, 0x007a9784) = 8;    // g_nScreenFade_StepCount
    gp4::call_regs(0x0052beab, *r);  // JoyCal_GetDevA_XYCalibrated_RetEAX
    GP4_GLOBAL(uint32_t, 0x007a93c8) = r->eax;  // g_dwJoyAxis_PollMask
    GP4_GLOBAL(uint8_t, 0x007a9796) = 0;
    gp4::call_regs(0x0054e180, *r);  // MenuScreen_Setup800x600x16
    gp4::call_regs(0x00530440, *r);  // GfxDetail_StoreActiveCockpitAngleInProfile
    r->ecx = 0;
    gp4::call_regs(0x00541e4d, *r);  // ScreenFade_FadeOutOrBlankPalette_ECX
    gp4::call_regs(0x00504c00, *r);  // GameFlow_PostMsg401_LeaveGame3DToMenu
    gp4::call_regs(0x0054faf7, *r);  // WinStack_ResetDepth
    gp4::call_regs(0x0053872f, *r);  // MemBlk_ResetImmWorkspaceAllocator
    r->eax = 0;
    gp4::call_regs(0x00549d26, *r);  // MenuScreen_FillWithColor_EAX
    gp4::call_regs(0x00549d12, *r);  // MenuScreen_PumpMsg404AndInvalidateCursorBg
    r->eax = 0xffffffff;
    gp4::call_regs(0x0053e626, *r);  // MenuBg_SetBitmapNo_EAX
    gp4::call_regs(0x0054ba8e, *r);  // Net_SetInMenusFlag
    gp4::call_regs(0x005419d7, *r);  // Net_IsSessionState1or2_ZF
    if (r->eflags & gp4::flags::ZF) {
        gp4::call_regs(0x00541be7, *r);  // Net_GetActivePlayerSlotMask_RetEAX
        GP4_GLOBAL(uint32_t, 0x007ab018) = r->eax;  // g_dwNet_ActivePlayerSlotMask
        GP4_GLOBAL(uint8_t, 0x0082fffc) = 0xff;     // g_bNet_InMenusFlag_NoReader
    }
    gp4::call_regs(0x0053e0e2, *r);  // Input_WaitUntilAllInputsReleased
    const uint8_t prompt = GP4_GLOBAL(uint8_t, 0x008270c9);  // g_bGfxCalib_PromptStarted
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(prompt, 0));
    if (prompt == 0) {
        gp4::call_regs(0x005ae990, *r);
        gp4::call_regs(0x005ae990, *r);
    }
}
GP4_IMPL(0x00532065, Menu_Op04_LeaveRaceReturnToMenus, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5069d0+0x5374d0+0x53872f+0x52beab+0x54e180+0x530440+0x541e4d+0x504c00+0x54faf7+0x549d26+0x549d12+0x53e626+0x54ba8e+0x541be7+0x53e0e2; gfields={0x007ab020:u8{=0,1,2,3}, 0x008270c9:u8{=0,0xff}}")
