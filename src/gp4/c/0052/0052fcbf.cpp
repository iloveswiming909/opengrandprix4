#include <gp4/gp4.h>
#include <gp4/flags.h>

// Advanced graphics-detail menu loop. Selections 2 and 3 run the calibration test and re-enter
// the menu; 0 applies the settings and leaves, 1 leaves. No entry register is an input the body
// relies on: 0x00531803 loads ebx with the active detail profile before the items are rewired.
//
// The spec scripts a coherent two-pass input sequence rather than a single static click:
// queue slot 0 is a terminal item (code 1/2), slot 1 a loop-back item (code 3/4), and the
// active GUI control bridge regenerates the slot-0 terminal event through the pending
// control-event node 0x00b2dd1c. On the first pass the regenerated event is a duplicate
// after the loop-back event, so the final selection is 2/3; after the loop re-enters the
// menu the preloaded events have been consumed and the regenerated terminal event is the
// only one, so the second pass exits through case 0/1. The zeroed 0x00b471c4 table is a
// valid GUI state with no channel objects; the manager byte pair +0x2694/+0x2696 makes
// 0x005b6550 take its empty tail rather than rebuilding a screen.
//
// Only the eax>=4 clamp at 0x52fcee is uncovered: the first four radio items write
// item_id-1 (0..3) into the selection byte through 0x00538e1a, so the scripted menu never
// returns an out-of-range selection.
// FUNCTION: GP4 0x0052fcbf
void __cdecl GfxDetailMenu_RunAdvancedLoop(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x0053162a, c); // GfxDetail_RebuildAutoProfileAndApply

    for (;;) {
        c.eax = 0x2f4u;
        gp4::call_regs(0x00527f80, c); // MenuBg_RemovedLoadBitmapStub_EAX
        gp4::call_regs(0x00530022, c); // GfxDetailMenu_PointItemsAtActiveProfile

        {
            // pushal / call / popal: the register block survives 0x00503100.
            const uint32_t keep_eax = c.eax, keep_ebx = c.ebx, keep_ecx = c.ecx, keep_edx = c.edx;
            const uint32_t keep_esi = c.esi, keep_edi = c.edi, keep_ebp = c.ebp;
            gp4::cdecl_<0x00503100, void>(); // FUN_00503100
            c.eax = keep_eax; c.ebx = keep_ebx; c.ecx = keep_ecx; c.edx = keep_edx;
            c.esi = keep_esi; c.edi = keep_edi; c.ebp = keep_ebp;
        }

        c.esi = 0x00843849u; // g_abGfxDetailAdvancedMenu_Def
        gp4::call_regs(0x0053c8af, c); // Menu_RunMenuDef_ESI_RetEAX
        gp4::call_regs(0x005303f7, c); // GfxDetail_CopyProfileToActiveSettings

        uint32_t choice = c.eax;
        if (choice > 3u) {
            choice = 3u;
        }
        const uint32_t slot = choice << 2;
        c.eax = slot + 0x0052fd00u;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(slot, 0x0052fd00u));

        switch (choice) {
        case 0: {
            const uint32_t before_call_flags = c.eflags;
            gp4::Regs rr = c;
            gp4::call_regs(0x00501590, rr); // FUN_00501590
            *r = rr;
            r->eflags = before_call_flags;  // the original wraps the call in pushfd/popfd
            return;
        }
        case 1: {
            const uint32_t before_call_flags = c.eflags;
            gp4::Regs rr = c;
            gp4::call_regs(0x005ae990, rr); // FUN_005ae990
            *r = rr;
            r->eflags = before_call_flags;  // the original wraps the call in pushfd/popfd
            return;
        }
        case 2: {
            gp4::call_regs(0x005303f7, c); // GfxDetail_CopyProfileToActiveSettings
            gp4::call_regs(0x004781b0, c); // GfxCfg_ApplyDetailLevelsAndSave
            gp4::call_regs(0x0052fc9e, c); // GfxCalib_ApplySettingsAndRunTest

            const uint32_t saved_eax = c.eax;
            uint32_t measured = GP4_GLOBAL(uint32_t, 0x007a8df0u); // g_nGfxCalib_MeasuredFrameTime_fx16
            uint32_t clamp = c.ecx;
            uint32_t minv = GP4_GLOBAL(uint32_t, 0x007a8dcau); // g_nGfx_MinFrameTime_fx16
            uint32_t maxv = GP4_GLOBAL(uint32_t, 0x007a8dceu); // g_nGfx_MaxFrameTime_fx16
            if (clamp < minv) {
                clamp = minv;
            }
            if (clamp > maxv) {
                clamp = maxv;
            }
            c.eax = measured;
            c.ecx = clamp;
            gp4::call_regs(0x004126bc, c); // Math_Reciprocal16_Rounded_B
            GP4_GLOBAL(uint32_t, 0x007a8df4u) = c.eax; // g_nGfxAuto_TargetFrameRate_8to60

            c.eax = saved_eax;
            gp4::call_regs(0x0053077a, c); // GfxCalib_ShowRecommendedFrameRateBox
            GP4_GLOBAL(uint8_t, 0x0082fd30u) = 0xffu; // g_bMenu_ResetInputStateOnNextEnter
            break;
        }
        default: {
            GP4_GLOBAL(uint8_t, 0x0082fd31u) = 1u; // g_bGfxCalib_TestRunActive
            do {
                gp4::call_regs(0x0053162a, c); // GfxDetail_RebuildAutoProfileAndApply
                GP4_GLOBAL(uint8_t, 0x0082fd32u) = 0u; // g_bGfxCalib_RepeatTestRequest

                gp4::call_regs(0x0052fc9e, c); // GfxCalib_ApplySettingsAndRunTest

                uint32_t measured = GP4_GLOBAL(uint32_t, 0x007a8df0u); // g_nGfxCalib_MeasuredFrameTime_fx16
                uint32_t clamp = c.ecx;
                uint32_t minv = GP4_GLOBAL(uint32_t, 0x007a8dcau); // g_nGfx_MinFrameTime_fx16
                uint32_t maxv = GP4_GLOBAL(uint32_t, 0x007a8dceu); // g_nGfx_MaxFrameTime_fx16
                if (clamp < minv) {
                    clamp = minv;
                }
                if (clamp > maxv) {
                    clamp = maxv;
                }
                c.eax = measured;
                c.ecx = clamp;
                gp4::call_regs(0x004126bc, c); // Math_Reciprocal16_Rounded_B
                GP4_GLOBAL(uint32_t, 0x007a8df4u) = c.eax; // g_nGfxAuto_TargetFrameRate_8to60

                gp4::call_regs(0x00478c00, c); // GfxCalib_StoreTestedFpsAndPickPerfLevel
            } while (GP4_GLOBAL(uint8_t, 0x0082fd32u) == 1u);

            GP4_GLOBAL(uint8_t, 0x0082fd31u) = 0u; // g_bGfxCalib_TestRunActive
            gp4::call_regs(0x0053162a, c); // GfxDetail_RebuildAutoProfileAndApply
            GP4_GLOBAL(uint8_t, 0x0082fd30u) = 0xffu; // g_bMenu_ResetInputStateOnNextEnter
            break;
        }
        }
    }
}
GP4_IMPL(0x0052fcbf, GfxDetailMenu_RunAdvancedLoop, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32, cf:u32[0..1], pf:u32[0..1], af:u32[0..1], zf:u32[0..1], sf:u32[0..1], of:u32[0..1]) -> (edx); globals=fuzz:i32+layout=menu_00843849+case_0054fd4d+anim_0052822a+list_00549db9+pool_00549db9+heapslots_0052fcbf+surfcopy_00549d55+frame_0082fd70+script_all_00835846+items_0054d7c0+cb_00531648+bits_007ad844+sel_00531859+rsrec_007ad638+save_0053ddbb; gfields={0x0082fd34:u32{=0x00843849}, 0x00aa2d40:u32{=0x00843849}, 0x00831d7d:u32{=0}, 0x00831d81:u32{=0}, 0x00831d85:u32{=0x00831d89}, 0x0081e4fa:u8{=0}, 0x0081e4f8:u8{=0,1,2,3,4,5,0xff}, 0x007aafd3:u8{=0}, 0x007ab020:u8{=0}, 0x0082fd5f:u8{=0}, 0x0082fd60:u8{=0}, 0x0082fd61:u8{=2}, 0x0082fefb:u32{=1}, 0x00b1c8c8:u32{=1}, 0x0082fd6b:u8{=0}, 0x0082fd6a:u8{=0}, 0x007a9794:u8{=0}, 0x0082fd49:u8{=0xff}, 0x0082fd79:u8{=0xff}, 0x0082fd46:u8{=0xff}, 0x007ab003:u8{=0}, 0x00abc07c:u32{=1}, 0x00abc060:u32{=0}, 0x00abbf60:u32{=1,2,3,4}, 0x00abc068:u32{=2}, 0x00abc06c:u32{=0}, 0x00abbc90:u32{=1,2}, 0x00abbc94:u32{=0}, 0x00abbc98:u32{=0}, 0x00abbc9c:u32{=0}, 0x00abbca0:u32{=0}, 0x00abbca4:u32{=3,4}, 0x00abbca8:u32{=0}, 0x00abbcac:u32{=0}, 0x00abbcb0:u32{=0}, 0x00abbcb4:u32{=0}, 0x00b2dd0c:ptr[0x26d0]:{0x2694:u8{=1}, 0x2696:u8{=0}}, 0x00b2dd04:u32{=0}, 0x00b2dd1c:ptr[0x18]:{0:u32{=0}, 4:u32{=2}, 8:u32{=1}, 0xc:u32{=0}, 0x10:u32{=0}, 0x14:u32{=0}}, 0x00b47670:u32{=0}, 0x00b2dcf8:u8{=0}, 0x00b1d3dc:u32{=0}, 0x00b471c4:ptr[0x420]:{0x10:u32{=0}}, 0x00aa2d38:ptr[0x10]:{0:u32{=1}, 4:u32{=1,2}, 8:u32{=0}, 0xc:u32{=0}}, 0x007ad848:u32{=0}, 0x00829875:u8{=0x80}, 0x00829878:u32{=0x800000}, 0x0082987c:ptr[0x800000]:layout=heapbuf_0052fcbf, 0x0082fcac:u32{=0}, 0x0082fcb0:u32{=0}, 0x0082fcb4:u32{=1}, 0x00a539c0:ptr[0x100]:{4:ptr[0x100]:bytes}, 0x00a4dc28:ptr[0x20]:{4:ptr[0xbb0]:{0xb80:u32{=0}}, 8:ptr[0x10]:{0:ptr[0x10]:{4:u32{=0x005a82b0}, 8:u32{=0x005a82b0}}}}, 0x00a662b8:u32{=1}, 0x0082fd30:u8{=0}, 0x0082fd70:u32{=0xffffffff}, 0x0081cd90:u8{=0}, 0x007a8dca:u32{=1,0x30000000,0x30000000,0x30000000}, 0x007a8dce:u32{=0x100,0xffffffff}}; corr={0x00abbc90:copy_always[0x00aa2d38*+4],0x00abbf60:copy_always[0x00abbc90],0x0082fcac:copy_always[0x0082987c],0x0082fcb0:copy_always[0x0082987c*+0x7ffffc]}; maxinsn=8000000; wall=3600; cases=8")
