#include <gp4/gp4.h>
#include <gp4/flags.h>

// Ends the link because the machines run different versions: tells the partner (command 14), closes the session, resets
// the menu state and shows the message.
// FUNCTION: GP4 0x0054bae4
void __cdecl NetLink_DisconnectOnVersionMismatch(gp4::Regs* r)
{
    r->eax = (r->eax & 0xffffff00u) | 0x14u;
    gp4::call_regs(0x0054ac8b, *r);  // NetLink_SendCommand_AL
    gp4::call_regs(0x0054ab3b, *r);  // NetLink_ResendCurrentPacket3x
    GP4_GLOBAL(uint8_t, 0x007aafd3) = 0;     // g_bNetLink_IsConnected
    GP4_GLOBAL(uint8_t, 0x007aafd8) = 0xff;  // g_bNetLink_LinkLostFlag
    gp4::call_regs(0x0053c374, *r);          // MenuInput_ResetEvents
    gp4::Regs scratch = *r;
    gp4::call_regs(0x005072f0, scratch);  // DPlay_CloseLinkSession; ebx, ecx and edx are kept
    scratch.ebx = r->ebx;
    scratch.ecx = r->ecx;
    scratch.edx = r->edx;
    *r = scratch;
    r->eax = 7;
    gp4::call_regs(0x0054eb33, *r);  // IconBar_SetItemsHiddenByMask_EAX
    r->eax = 0x302;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    gp4::call_regs(0x005356ef, *r);  // LinkMenu_ShowVersionMismatchBox
    gp4::call_regs(0x00530737, *r);  // GfxDetail_StoreTargetFrameTimeInProfile
}
GP4_IMPL(0x0054bae4, NetLink_DisconnectOnVersionMismatch, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0054b978+mode_007aafd3+keyq_008245c0+list_0054eaf7+links_0054eaf7+tail_0054eb10+script_all_00835846+sel_00531859+rsrec_007ad638+recip_005318d1; model=0x54ab3b+0x53c8c8+0x5072f0; gfields={0x00a562e9:u8{=0}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x00828f24:u32{=0xffffffff,0,1}, 0x00828f2c:u32[0..0x3ff], 0x00828f30:u32[0..0x3ff]}")
