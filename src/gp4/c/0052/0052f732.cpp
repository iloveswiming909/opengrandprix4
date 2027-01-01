#include <gp4/gp4.h>

// Removes the saved-game scratch file "f1gstate.tmp" when the busy flag [0x007aafd8] is 0xff. All registers are
// saved (pushal/popal) so the caller sees them unchanged. The file record [0x00826d11] is set to the name string
// and the state restored by 0x0052f7ad when 0x0053c8c8 reports 0; the flag [0x00826e61] marks a pending file that
// is deleted through the DeleteFileA thunk 0x005a4942 after selecting the drive.
// FUNCTION: GP4 0x0052f732
void __cdecl GState_OfferRestoreOptionsAfterLinkLost(gp4::Regs* r)
{
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    if (GP4_GLOBAL(uint8_t, 0x007aafd8) == 0xffu) {
        gp4::call_regs(0x0054ad66, c);
        if (GP4_GLOBAL(uint8_t, 0x00826e61) == 0xffu) {
            c.esi = 0x00826fb2u;
            gp4::call_regs(0x0053c8c8, c);
            if ((c.eax & 0xffu) == 0u) {
                GP4_GLOBAL(uint32_t, 0x00826d11) = 0x00826f1au;
                c.esi = GP4_GLOBAL(uint32_t, 0x00826d11);
                c.eax = (c.eax & 0xffffff00u) | *reinterpret_cast<uint8_t*>(c.esi + 0x55u);
                gp4::call_regs(0x00536823, c);
                gp4::call_regs(0x0052f7ad, c);
            }
        }
        GP4_GLOBAL(uint8_t, 0x007aafd8) = 0u;
        gp4::call_regs(0x0052be10, c);
        if (GP4_GLOBAL(uint8_t, 0x00826e61) == 0xffu) {
            c.eax = 1u;
            gp4::call_regs(0x005367b9, c);
            gp4::stdcall_<0x005a4942, uint32_t>(0x00826f1au);
        }
        GP4_GLOBAL(uint8_t, 0x00826e61) = 0u;
    }
}
GP4_IMPL(0x0052f732, GState_OfferRestoreOptionsAfterLinkLost, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx); globals=fuzz:i32+layout=surfcopy_00549d55+pool_005389b9; gfields={0x007aafd3:u8{=0,0xff}, 0x0081e4f8:u8{=0,1}, 0x007aafd8:u8{=0,0xff}, 0x00826e61:u8{=0,0xff}, 0x00826fb6:u32{=0xffffffff,0,1}, 0x00826fbe:u32[0..0x3ff], 0x00826fc2:u32[0..0x3ff], 0x00a562e9:u8{=0,1}, 0x0082fcc0:u32{=0,1,0xffffffff}, 0x0082fcc8:u32[0..7], 0x0082fccc:u32[0..7], 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}; model=0x53c8af+0x53c8c8+0x54a2c3+0x54acd3+0x54ad3c")
