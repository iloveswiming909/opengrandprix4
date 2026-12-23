#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bNetLink_LocalDialogActive GP4_GLOBAL(uint8_t, 0x007aafe0)
#define g_bNetLink_ThisMachineHasControl GP4_GLOBAL(uint8_t, 0x007ab1a0)
#define g_bMenu_FocusedItemNo GP4_GLOBAL(uint8_t, 0x0082fd45)
#define g_nResultsDraw_RectY1 GP4_GLOBAL(uint32_t, 0x00831a87)
#define g_nResultsDraw_RectX2 GP4_GLOBAL(uint32_t, 0x00831a8b)
#define g_nLapChartDraw_ItemNo GP4_GLOBAL(uint32_t, 0x00831a93)
#define g_bResults_NamesOnlyForHumans GP4_GLOBAL(uint8_t, 0x00831a97)
#define g_bLapChart_ColourNames GP4_GLOBAL(uint8_t, 0x00831d65)

// Draw routine of a lap chart driver-name item (esi): sets the item's copy and clip rectangles (words at +4..+0xa),
// highlights it when focused, sets the name colour and draws the name of the car in row [esi+0x26]; with
// "names only for humans" only for cars with flags C0h. pushal/popal keeps every register; the flags are those of
// the last callee. Both net-link branches of the highlight colour load 0x2108.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00549292
void __cdecl LapChart_DrawDriverNameItem(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    if (GP4_GLOBAL(uint8_t, 0x0081e4fe) != 0xff) {
        const uint8_t* item = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->esi));
        g_nLapChartDraw_ItemNo = item[0xc];
        c.ebx = *reinterpret_cast<const uint16_t*>(item + 4);
        c.eax = *reinterpret_cast<const uint16_t*>(item + 6);
        c.ebp = *reinterpret_cast<const uint16_t*>(item + 8);
        c.ecx = *reinterpret_cast<const uint16_t*>(item + 0xa);
        g_nResultsDraw_RectY1 = c.eax;
        g_nResultsDraw_RectX2 = c.ebp;
        gp4::call_regs(0x00549db9, c);
        gp4::call_regs(0x0054cd42, c);

        if (item[0xc] == g_bMenu_FocusedItemNo) {
            const uint32_t saved = c.eax;
            if (g_bNetLink_IsConnected == 0xff && g_bNetLink_ThisMachineHasControl != 0xff &&
                g_bNetLink_LocalDialogActive != 0xff) {
                c.eax = 0x2108u;
            } else {
                c.eax = 0x2108u;
            }
            gp4::call_regs(0x00531af4, c);
            c.eax = saved;
            gp4::call_regs(0x00531b2e, c);
        } else {
            gp4::call_regs(0x00531b3d, c);
        }
        gp4::call_regs(0x0054d70a, c);

        if (g_bLapChart_ColourNames == 0xff) {
            c.eax = *reinterpret_cast<const uint32_t*>(item + 0x26) & 0x3fu;
            gp4::call_regs(0x0054972f, c);
        } else {
            c.eax = 0x6318u;
        }
        gp4::stdcall_<0x004fe790, void>(g_nLapChartDraw_ItemNo, c.eax);
        gp4::call_regs(0x0054cc96, c);

        const uint32_t row = *reinterpret_cast<const uint32_t*>(item + 0x26);
        c.eax = GP4_FIELD(uint8_t, 0x00831d67u, row);
        if ((g_bResults_NamesOnlyForHumans == 0 || (GP4_FIELD(uint8_t, 0x007c2a47u, c.eax) & 0xc0) != 0) &&
            c.eax != 0u) {
            c.eax += 0xb8fu;
            c.esi = c.eax;
            gp4::call_regs(0x0054d1ad, c);
            c.ebx = g_nResultsDraw_RectX2;
            gp4::call_regs(0x0054d708, c);
            gp4::stdcall_<0x004fe7d0, void>(g_nLapChartDraw_ItemNo, c.esi);
            gp4::call_regs(0x0054d211, c);
        }
    }

    gp4::call_regs(0x0054cd61, c);
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00549292, LapChart_DrawDriverNameItem,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x30]:{4:u16, 6:u16, 8:u16, 0xa:u16, 0xc:u8{=13,14,27,28}, 0x26:u32{=1,2,3,4,5}}, edi:u32, ebp:u32) -> (cf, pf, af, zf, sf, of); "
         "globals=fuzz:i32+layout=cur_00549849+tabs_00831d1c+list_00549db9+script_all_00835846+textout_0054d211; "
         "gfields={0x0081e4fe:u8{=0xff,0,0,1}, 0x0082fd45:u8{=13,14,27}, 0x007aafd3:u8{=0,0xff}, 0x007ab1a0:u8{=0,0xff}, 0x007aafe0:u8{=0,0xff}, "
         "0x00831d65:u8{=0xff,0}, 0x00831a97:u8{=0,1}, 0x00831d67*22/1:u8{=0,1,2,5,22,63}, 0x007c2a47*64/1:u8{=0,0x40,0x80,0xc0,1}, "
         "0x00838682*64/4:ptr[0x40]:{0:u8{=0x41,0x42,0}, 1:u8{=0x20,0x41,0}, 2:u8{=0x42,0}}, "
         "0x00669ee8:u32, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b42964:ptr[0x400]:{0:ptr[0x50]:{0x20:u32{=0x005a8350}}, 0x30:i32{=0xf,0,1}, 0x3c4:i32[0..3], 0x3c8:ptr[0x10]:i32[0..0x38]}, 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 8:i32[0..40], 0x18:i32[0..5], 0x20:i32[-1..4], 0x28:nptr[0x40]:i32[0..31], 0x30:u8}}, 0x00b36b0c*0x80/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3aacc*0x10/4:nptr[0x10]:{0:u32{=0}}, 0x00b36ac8:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x00b3ab10:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}}")
