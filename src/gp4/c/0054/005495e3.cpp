#include <gp4/gp4.h>

#define DAT_0081e4fe GP4_GLOBAL(uint8_t, 0x0081e4fe)
#define g_nLapChartDraw_ItemNo GP4_GLOBAL(uint32_t, 0x00831a93)
#define g_nResultsDraw_RectY1 GP4_GLOBAL(uint32_t, 0x00831a87)
#define g_nResultsDraw_RectX2 GP4_GLOBAL(uint32_t, 0x00831a8b)
#define g_bMenu_FocusedItemNo GP4_GLOBAL(uint8_t, 0x0082fd45)
#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bNetLink_ThisMachineHasControl GP4_GLOBAL(uint8_t, 0x007ab1a0)
#define g_bNetLink_LocalDialogActive GP4_GLOBAL(uint8_t, 0x007aafe0)
#define g_abRace_ResultOrder_22 GP4_ARRAY(uint8_t, 0x007c31dc)
#define g_anRace_TimeAtLine GP4_ARRAY(int32_t, 0x007c3208)
#define g_bLapChart_ColourNames GP4_GLOBAL(uint8_t, 0x00831d65)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(char, 0x00823100)

// Draws the finishing position item of the lap chart. esi points at the item record. All registers are
// preserved (pushal/popal); the flags are those left by the last call.
// Draws only for a classified car (time > -1000) (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x005495e3
void __cdecl LapChart_DrawFinishPosItem(gp4::Regs* r) {
    gp4::Regs s = *r;
    const uint8_t* item = reinterpret_cast<const uint8_t*>(r->esi);

    if (DAT_0081e4fe != 0xff) {
        g_nLapChartDraw_ItemNo = item[0xc];
        s.ebx = *reinterpret_cast<const uint16_t*>(item + 4);
        s.eax = *reinterpret_cast<const uint16_t*>(item + 6);
        s.ebp = *reinterpret_cast<const uint16_t*>(item + 8);
        s.ecx = *reinterpret_cast<const uint16_t*>(item + 0xa);
        g_nResultsDraw_RectY1 = s.eax;
        g_nResultsDraw_RectX2 = s.ebp;
        gp4::call_regs(0x00549db9, s);
        gp4::call_regs(0x0054cd42, s);
        if (item[0xc] == g_bMenu_FocusedItemNo) {
            const uint32_t saved = s.eax;
            if (g_bNetLink_IsConnected == 0xff && g_bNetLink_ThisMachineHasControl != 0xff &&
                g_bNetLink_LocalDialogActive != 0xff) {
                s.eax = 0x2108;
            } else {
                s.eax = 0x2108;
            }
            gp4::call_regs(0x00531af4, s);
            s.eax = saved;
            gp4::call_regs(0x00531b2e, s);
        } else {
            gp4::call_regs(0x00531b3d, s);
        }
        gp4::call_regs(0x0054d70a, s);

        const uint8_t* entry = g_abRace_ResultOrder_22 + *reinterpret_cast<const int32_t*>(item + 0x26);
        const uint8_t car = *entry;
        s.eax = (reinterpret_cast<uint32_t>(entry) & 0xffffff00u) | car;
        if (car != 0 && g_anRace_TimeAtLine[static_cast<int32_t>((s.eax & 0x3f) - 1)] > -1000) {
            uint32_t colour;
            if (g_bLapChart_ColourNames == 0xff) {
                const uint8_t* again = g_abRace_ResultOrder_22 + *reinterpret_cast<const int32_t*>(item + 0x26);
                s.eax = ((reinterpret_cast<uint32_t>(again) & 0xffffff00u) | *again) & 0x3f;
                gp4::call_regs(0x00549976, s);
                if (static_cast<uint8_t>(s.eax) != 0xff) {
                    gp4::call_regs(0x0054972f, s);
                    colour = s.eax;
                } else {
                    colour = 0x6318;
                }
            } else {
                colour = 0x6318;
            }
            s.eax = colour;
            gp4::stdcall_<0x004fe790, void>(g_nLapChartDraw_ItemNo, s.eax);
            gp4::call_regs(0x0054cc96, s);
            s.edi = 0x00823100;
            s.eax = *reinterpret_cast<const uint32_t*>(item + 0x26) + 1;
            gp4::call_regs(0x0054dac1, s);
            gp4::call_regs(0x0054d763, s);
            gp4::call_regs(0x0054d798, s);
            s.ebx = g_nResultsDraw_RectX2;
            s.esi = 0x00823100;
            gp4::call_regs(0x0054d708, s);
            gp4::stdcall_<0x004fe810, void>(g_nLapChartDraw_ItemNo, s.esi);
            gp4::call_regs(0x0054d211, s);
        }
    }
    gp4::call_regs(0x0054cd61, s);
    s.eax = 0x7fff;
    gp4::call_regs(0x0054cc96, s);
    r->eflags = s.eflags;
}
GP4_IMPL(0x005495e3, LapChart_DrawFinishPosItem, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, edi:u32, ebp:u32, esi:ptr[0x30]:{*bytes, 0xc:u8{=35,36,40,50}, 0x26:u32[0..21]}) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_0054d798+list_00549db9+keys_00831d67+cur_00549849+tabs_00831d1c; gfields={0x0083595e*22/4:ptr[0x40]:u8{0x73,0x74,0x20,0x41,0}, 0x0081e4fe:u8{=0xff,0,0,0}, 0x0082fd45:u8{=35,36,40,50}, 0x007aafd3:u8{=0xff,0}, 0x007ab1a0:u8{=0xff,0}, 0x007aafe0:u8{=0xff,0}, 0x007c31dc*22/1:u8{=0,1,2,0x41,0x96}, 0x007c3208*22/4:i32{=0,5000,-999,-1000,-1001,0x80000000}, 0x00831d65:u8{=0xff,0xff,0}, 0x00669ee8:u32, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b42cd0:ptr[0x400]:{0:ptr[0x50]:{0x20:u32{=0x005a8350}}, 0x30:i32{=0xf,0,1}, 0x3c4:i32[0..3], 0x3c8:ptr[0x10]:i32[0..0x38]}, 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 8:i32[0..40], 0x18:i32[0..5], 0x20:i32[-1..4], 0x28:nptr[0x40]:i32[0..31], 0x30:u8}}, 0x00b36b0c*0x80/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3aacc*0x10/4:nptr[0x10]:{0:u32{=0}}, 0x00b36ac8:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x00b3ab10:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}}")
