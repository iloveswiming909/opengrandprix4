#include <gp4/gp4.h>
#include <gp4/flags.h>

__declspec(noinline) static void SendIdle(gp4::Regs* r)
{
    gp4::call_regs(0x0054ac83, *r);  // NetLink_SendIdle_Cmd03
}

__declspec(noinline) static void SendInput(gp4::Regs* r)
{
    gp4::call_regs(0x0054a894, *r);  // NetLink_MenuFrame_SendInputOrIdle_CF
}

// One frame of the choice list: keeps the animation and the link going, then stores the selected value in the menu
// item's variable.
// FUNCTION: GP4 0x0052d670
void __cdecl MenuChoice_TakeGuiValueAndSetVar(gp4::Regs* r)
{
    gp4::call_regs(0x005ae990, *r);
    gp4::call_regs(0x005281fe, *r);  // MenuAnim_TickEvery2Ticks
    if (GP4_GLOBAL(uint8_t, 0x007aafd3) != 0xff) {  // g_bNetLink_IsConnected
        gp4::call_regs(0x0054032a, *r);  // Net_PollPerFrame
    } else {
        if (GP4_GLOBAL(uint8_t, 0x007aafd9) != 0xff) {  // g_bNetLink_HoldsTurnToken
            SendIdle(r);
        } else {
            SendInput(r);
        }
        gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
    }

    r->eax = GP4_GLOBAL(uint32_t, 0x00abc084);  // g_nGuiChoice_SelectedValue
    GP4_GLOBAL(uint32_t, 0x0081e4c0) = r->eax;  // g_nMenuChoice_Value
    GP4_GLOBAL(uint32_t, 0x0081e4c4) = r->eax;
    GP4_GLOBAL(uint8_t, 0x0081e4e6) = 0xff;
    GP4_GLOBAL(uint8_t, 0x0081e4e7) = 0;  // g_bMenuChoice_Cancelled
    r->esi = GP4_GLOBAL(uint32_t, 0x0081e49c);  // g_dwMenuChoice_ItemPtr
    r->ebx = *reinterpret_cast<uint32_t*>(r->esi + 0xe);
    gp4::call_regs(0x00539a13, *r);  // MenuItem_SetVar_EBX_EAX
}
GP4_IMPL(0x0052d670, MenuChoice_TakeGuiValueAndSetVar, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0054b978+mode_007aafd3+keyq_008245c0+menu_0084300a+state_0053d9a6+mouse_0053c500+sel_0053d8c5+key_0053c600+ctl_007ab548+mask_005345c1+hot_0054ede8+tip_0054ee4f+pool_00538a24+hover_0054ec8b+list_00549db9+pool_00549db9+anim_005282fb+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba; model=0x54a2c3+0x54032a; gfields={0x00b1c8c8:u32{=1,2}, 0x0082fd34:u32{=0,0xa38000}, 0x0082fd49:u8{=0}, 0x007aafd3:u8{=0xff,0xff,0xff,0}, 0x007aafd9:u8{=0xff,0xff,0xff,0}, 0x007aafe0:u8{=0xff,0,0}, 0x007ab1a0:u8{=0xff,0xff,0}, 0x007aafda:u8{=0,0,1}, 0x0082fd6a:u8{=1,0xff,3,4}, 0x0082fd6c:u8{=0,0,1}, 0x0082fd6b:u8{=7}, 0x007ab00e:u16{=0x8452,0x8452,0x8448,0x1234}, 0x008331d8:i32{=-1,0}, 0x008331e0:u32[0..0x3ff], 0x008331e4:u32[0..0x3ff], 0x00833190:i32{=-1,0}, 0x00833198:u32[0..0x3ff], 0x0083319c:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0,0,0x1234}, 0x0081e49c:ptr[0x40]:{0*0x40/1:u8, 0xe:ptr[8]:bytes}, 0x00abc084:u32}; corr={0x007ab00e:const_if_nonzero[0x00b2cf04,0x844d,2], 0x0082fd6c:const_if_nonzero[0x00b2cf04,1,1]}")
