#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nResults_CurDriverIdx GP4_GLOBAL(uint32_t, 0x00822278)
#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_nResults_CurPoints GP4_GLOBAL(int32_t, 0x00822284)
#define g_nResultsDraw_RectX1 GP4_GLOBAL(uint32_t, 0x00831a83)
#define g_nResultsDraw_RectY1 GP4_GLOBAL(uint32_t, 0x00831a87)
#define g_nResultsDraw_RectX2 GP4_GLOBAL(uint32_t, 0x00831a8b)
#define g_nResultsDraw_RectY2 GP4_GLOBAL(uint32_t, 0x00831a8f)

static const uint32_t kTextBuf = 0x00823100u;

// Recalculates the championship standings and draws the first six into the rectangle at esi (words at +4..+0xa):
// 18 px rows of position (text 0x8e for a full tie), driver name and points. A driver with no points draws nothing;
// one with bit 15 set gets no points text. pushal/popal keeps every register.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00546913
void __cdecl ChampMenu_DrawTop6Drivers(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    const uint32_t item = c.esi;
    gp4::call_regs(0x0054857e, c);
    gp4::call_regs(0x00548602, c);
    gp4::call_regs(0x0054868c, c);
    gp4::call_regs(0x0054888e, c);
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);

    c.esi = item;
    const uint16_t* rect = reinterpret_cast<const uint16_t*>(static_cast<uintptr_t>(item));
    c.ebx = rect[2];
    c.eax = rect[3];
    c.ebp = rect[4];
    c.ecx = rect[5];
    g_nResultsDraw_RectX1 = c.ebx;
    g_nResultsDraw_RectY1 = c.eax;
    g_nResultsDraw_RectX2 = c.ebp;
    g_nResultsDraw_RectY2 = c.ecx;
    gp4::call_regs(0x00531b3d, c);
    gp4::call_regs(0x00549db9, c);

    g_nResults_RowIndex = 0u;
    do {
        c.ebx = g_nResultsDraw_RectX1;
        c.eax = g_nResults_RowIndex * 0x12u + g_nResultsDraw_RectY1;
        gp4::call_regs(0x0054cb7e, c);
        c.esi = g_nResults_RowIndex + 0x007a943cu;
        c.ebx = *reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(c.esi));
        g_nResults_CurDriverIdx = c.ebx;
        c.ebx = (c.ebx << 1) + 0x007a93fau;
        c.eax = static_cast<uint32_t>(static_cast<int32_t>(*reinterpret_cast<const int16_t*>(static_cast<uintptr_t>(c.ebx))));
        g_nResults_CurPoints = static_cast<int32_t>(c.eax);
        c.edi = kTextBuf;
        if (c.eax != 0u) {
            if (static_cast<int32_t>(c.eax) < 0) {
                c.esi = 0x8eu;
                gp4::call_regs(0x0054d798, c);
            } else {
                c.eax = g_nResults_RowIndex + 1u;
                c.ebx &= 0xffff00ffu;
                gp4::call_regs(0x0054dad5, c);
                gp4::call_regs(0x0054d763, c);
                gp4::call_regs(0x0054d798, c);
            }
            c.eax = 7u;
            gp4::call_regs(0x0054cb71, c);
            c.esi = kTextBuf;
            c.ebx = g_nResultsDraw_RectX1;
            gp4::call_regs(0x0054cbca, c);
            gp4::call_regs(0x0054d211, c);

            c.ebx = g_nResultsDraw_RectX1 + 0x3du;
            gp4::call_regs(0x0054cbca, c);
            c.eax = 1u;
            gp4::call_regs(0x0054cb71, c);
            c.esi = g_nResults_CurDriverIdx + 0xb90u;
            gp4::call_regs(0x0054d1a2, c);

            c.eax = static_cast<uint32_t>(g_nResults_CurPoints);
            if (static_cast<int32_t>(c.eax) >= 0) {
                c.edi = kTextBuf;
                c.ebx &= 0xffff00ffu;
                c.eax &= 0x7fffu;
                gp4::call_regs(0x0054dad5, c);
                if (c.eax == 1u) {
                    c.esi = 0x12u;
                } else {
                    c.esi = 0x13u;
                }
                gp4::call_regs(0x0054d798, c);
                c.esi = kTextBuf;
                c.ebx = g_nResultsDraw_RectX1 + 0x137u;
                gp4::call_regs(0x0054d708, c);
                gp4::call_regs(0x0054d211, c);
            }
        }
        g_nResults_RowIndex += 1u;
        c.eax = g_nResults_RowIndex;
    } while (g_nResults_RowIndex != 6u);

    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(g_nResults_RowIndex, 6u));
}
GP4_IMPL(0x00546913, ChampMenu_DrawTop6Drivers,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x10]:bytes, edi:u32, ebp:u32) -> (cf, pf, af, zf, sf, of);"
         "globals=fuzz:i32+layout=cnt_00548836+words_0054888e+idx_0054868c+script_0054d798+script_all_00835846+list_00549db9+textout_0054d211")
