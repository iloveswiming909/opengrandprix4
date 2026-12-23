#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nGrid_ScrollX GP4_GLOBAL(int32_t, 0x00822298)
#define g_nResultsDraw_RectX1 GP4_GLOBAL(uint32_t, 0x00831a83)
#define g_nResultsDraw_RectY1 GP4_GLOBAL(uint32_t, 0x00831a87)
#define g_nResultsDraw_RectX2 GP4_GLOBAL(uint32_t, 0x00831a8b)
#define g_nResultsDraw_RectY2 GP4_GLOBAL(uint32_t, 0x00831a8f)
#define g_bResults_NamesOnlyForHumans GP4_GLOBAL(uint8_t, 0x00831a97)
#define g_nGridDraw_BoxX GP4_GLOBAL(uint32_t, 0x00831ad0)
#define g_nGridDraw_BoxY GP4_GLOBAL(uint32_t, 0x00831ad4)
#define g_bGrid_QualiDoneLayout GP4_GLOBAL(uint8_t, 0x00831ad8)

// Draw routine of the starting grid (after gp4-decomp's note, deoka31). pushal/popal restore every
// register; the flags are those left by 0x0054cc96.
// FUNCTION: GP4 0x005477e4
void __cdecl ResultsScreen_DrawStartingGrid(gp4::Regs* r) {
    const uint16_t* rect = reinterpret_cast<const uint16_t*>(static_cast<uintptr_t>(r->esi));
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.ebx = rect[2];
    c.eax = rect[3];
    c.ebp = rect[4];
    c.ecx = rect[5];
    g_nResultsDraw_RectX1 = c.ebx;
    g_nResultsDraw_RectY1 = c.eax;
    g_nResultsDraw_RectX2 = c.ebp;
    g_nResultsDraw_RectY2 = c.ecx;
    gp4::call_regs(0x00531b05, c);
    gp4::call_regs(0x0054cd42, c);
    gp4::call_regs(0x00531b3d, c);
    gp4::call_regs(0x00549db9, c);

    for (g_nResults_RowIndex = 0; g_nResults_RowIndex < 0x16u; g_nResults_RowIndex = g_nResults_RowIndex + 1u) {
        c.eax = GP4_ARRAY(uint8_t, 0x007c31f2)[g_nResults_RowIndex] & 0x3fu;
        if (c.eax == 0) {
            continue;
        }
        c.eax -= 1u;
        g_nResults_CurDriverIdx = c.eax;
        if (g_bGrid_QualiDoneLayout != 0) {
            c.eax = *reinterpret_cast<const uint32_t*>(0x00831ad9u + g_nResults_RowIndex * 4u);
        } else {
            c.eax = 0;
        }
        c.eax += g_nResultsDraw_RectX1;
        c.eax += 0xfau;
        const bool hidden = static_cast<int32_t>(c.eax) < g_nGrid_ScrollX;
        c.eax -= static_cast<uint32_t>(g_nGrid_ScrollX);
        if (hidden) {
            continue;
        }
        c.eax -= 0xc8u;
        if (static_cast<int32_t>(c.eax) >= static_cast<int32_t>(g_nResultsDraw_RectX2)) {
            continue;
        }
        g_nGridDraw_BoxX = c.eax;
        if ((g_nResults_RowIndex & 1u) == 0 && (g_bGrid_QualiDoneLayout != 0 || g_nResults_RowIndex == 0)) {
            gp4::call_regs(0x0054792e, c);
        }
        c.edx = g_nResults_RowIndex & 1u;
        if ((GP4_GLOBAL(uint16_t, 0x007c2eba) & 0x8000u) != 0) {
            c.edx ^= 1u;
        }
        c.eax = g_nResultsDraw_RectY1;
        const uint32_t lower = c.edx & 1u;
        c.edx >>= 1;
        if (lower != 0) {
            c.eax += g_nResultsDraw_RectY2;
            c.eax -= 0x14u;
            c.eax >>= 1;
        }
        c.eax += 0x14u;
        g_nGridDraw_BoxY = c.eax;
        if (g_bResults_NamesOnlyForHumans != 0) {
            c.eax = g_nResults_CurDriverIdx;
            if ((*reinterpret_cast<const uint8_t*>(c.eax + 0x007c2a48u) & 0xc0u) == 0) {
                continue;
            }
        }
        gp4::call_regs(0x00547971, c);
        gp4::call_regs(0x00547a63, c);
    }

    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    gp4::cdecl_<0x0054cd61, void>();
    gp4::cdecl_<0x00531b04, void>();
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x005477e4, ResultsScreen_DrawStartingGrid, "regs(esi:ptr[0x40]:{*bytes, 4:u16[0..700], 6:u16[0..600], 8:u16[0..900], 10:u16[0..600]}, edi:ptr[8]:bytes) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_0054d798+script_0052ad37+textout_0054d211+slots_005388ed+cells_00527eae+slot8_005388ba+list_00549db9; gfields={0x007c31f2*22/1:u8{=0,1,2,3,0x40,0x41,0x85}, 0x00831ad8:u8{=0,1,0xff}, 0x00831a97:u8{=0,1}, 0x00822298:i32[0..900], 0x00831ad9*22/4:i32[-200..400], 0x007c2eba:u16{=0,0x8000,0x1234,0x9234}, 0x007c2a48*8/1:u8{=0,0x40,0x80,3,0xc1}, 0x007c2e7f:u8{=0,1,2,0x80,0xff}, 0x00838686*8/4:ptr[0x40]:u8{0x20,0x41,0x42,0}, 0x0083624e:ptr[0x40]:u8{=0,1,2,3,5,6,7,8,9,0xa,0xb,0xc,0xd,0xe,0xf,0x10,0x11,0x12,0x13,0x14,0x20,0x41,0x7f,0x80,0xff}}; maxinsn=20000000")
