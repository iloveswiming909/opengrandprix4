#include <gp4/gp4.h>
#include <gp4/flags.h>

// Runs one text input step: box in ebx/eax/ebp/ecx, destination in edi, maximum length in dh. The input buffer is
// copied to the destination with a terminator.
// FUNCTION: GP4 0x0053393b
void __cdecl TextInput_RunField_EDIdest(gp4::Regs* r)
{
    gp4::call_regs(0x0053398b, *r);  // TextInput_Init_RectDestMaxLen
    gp4::call_regs(0x005281fe, *r);  // MenuAnim_TickEvery2Ticks
    const uint32_t linked = GP4_GLOBAL(uint8_t, 0x007aafd3);  // g_bNetLink_IsConnected
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(linked, 0xffu));
    if (linked != 0xffu) {
        gp4::call_regs(0x005ae990, *r);
        gp4::call_regs(0x0054032a, *r);  // Net_PollPerFrame
    }
    gp4::call_regs(0x0054a894, *r);  // NetLink_MenuFrame_SendInputOrIdle_CF
    gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
    gp4::call_regs(0x005339d2, *r);  // TextInput_ProcessMouseAndKeys

    const uint32_t maxLength = GP4_GLOBAL(uint32_t, 0x008280f1);
    const uint32_t length = maxLength - 1;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::dec32(maxLength, r->eflags));
    GP4_GLOBAL(uint32_t, 0x008280f5) = length;  // g_nTextInput_Length
    const uint8_t* from = reinterpret_cast<const uint8_t*>(0x0082811f);  // g_szTextInput_Buffer
    uint8_t* to = GP4_GLOBAL(uint8_t*, 0x008280fd);  // g_dwTextInput_DestStrPtr
    for (uint32_t i = 0; i < length; ++i) {
        *to++ = *from++;
    }
    *to = 0;
    r->ecx = 0;
    r->esi = reinterpret_cast<uint32_t>(from);
    r->edi = reinterpret_cast<uint32_t>(to);
}
GP4_IMPL(0x0053393b, TextInput_RunField_EDIdest, "regs(eax:u32[0..500], ebx:u32[0..700], ecx:u32[0..500], edx:u32{=0x100,0x200,0x1000,0x1801}, esi:u32, edi:ptr[0x40]:bytes, ebp:u32[0..700]) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0054b978+mode_007aafd3+keyq_008245c0+menu_0084300a+state_0053d9a6+mouse_0053c500+sel_0053d8c5+key_0053c600+ctl_007ab548+mask_005345c1+hot_0054ede8+tip_0054ee4f+pool_00538a24+hover_0054ec8b+list_00549db9+pool_00549db9+anim_005282fb+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+span_00533dc5+font_005339ed+chars_00828108+keys_00533ae7; model=0x54a2c3+0x54032a; gfields={0x00b1c8c8:u32{=1,2}, 0x0082fd34:u32{=0,0xa38000}, 0x0082fd49:u8{=0}, 0x007aafd3:u8{=0xff,0xff,0xff,0}, 0x007aafd9:u8{=0xff,0xff,0xff,0}, 0x007aafe0:u8{=0xff,0,0}, 0x007ab1a0:u8{=0xff,0xff,0}, 0x007aafda:u8{=0,0,1}, 0x0082fd6a:u8{=1,0xff,3,4}, 0x0082fd6c:u8{=0,0,1}, 0x0082fd6b:u8{=7}, 0x007ab00e:u16{=0x8452,0x8452,0x8448,0x1234}, 0x008331d8:i32{=-1,0}, 0x008331e0:u32[0..0x3ff], 0x008331e4:u32[0..0x3ff], 0x00833190:i32{=-1,0}, 0x00833198:u32[0..0x3ff], 0x0083319c:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0,0,0x1234}}; corr={0x007ab00e:const_if_nonzero[0x00b2cf04,0x844d,2], 0x0082fd6c:const_if_nonzero[0x00b2cf04,1,1]}")
