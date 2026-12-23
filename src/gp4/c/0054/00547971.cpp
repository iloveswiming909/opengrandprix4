#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nGridDraw_BoxX GP4_GLOBAL(uint32_t, 0x00831ad0)
#define g_nGridDraw_BoxY GP4_GLOBAL(uint32_t, 0x00831ad4)

// Draws one box of the starting grid: the frame (a removed stub, width 0xc6), the position number centred, the
// driver's name at +0x30 and, when a qualifying session was run, the grid time below it (after gp4-decomp's note,
// deoka31).
// FUNCTION: GP4 0x00547971
void __cdecl GridDraw_CarBox(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.ebx = g_nGridDraw_BoxX;
    c.eax = g_nGridDraw_BoxY;
    c.edx = 0xc6u;
    gp4::call_regs(0x00531b32, c);
    c.eax = 2u;
    gp4::call_regs(0x0054cb71, c);
    c.eax = GP4_GLOBAL(uint32_t, 0x00822280) + 1u;
    c.ebx = c.ebx & 0xffff00ffu;
    c.edi = 0x00823100u;
    gp4::call_regs(0x0054dad5, c);
    c.esi = 0x00823100u;
    gp4::call_regs(0x0054d6f2, c);
    c.eax = (0u - (c.eax >> 1)) + g_nGridDraw_BoxX + 0x12u;
    c.ebx = c.eax;
    c.eax = g_nGridDraw_BoxY + 8u;
    gp4::call_regs(0x0054cb7e, c);
    c.eax = 0;
    gp4::call_regs(0x0054cc96, c);
    gp4::call_regs(0x0054d211, c);
    c.eax = 4u;
    gp4::call_regs(0x0054cb71, c);
    c.ebx = g_nGridDraw_BoxX + 0x30u;
    c.eax = g_nGridDraw_BoxY;
    gp4::call_regs(0x0054cb7e, c);
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    c.esi = GP4_GLOBAL(uint32_t, 0x00822278) + 0xb90u;
    gp4::call_regs(0x0054d1a2, c);
    if (GP4_GLOBAL(int8_t, 0x007c2e7f) >= 1) {
        c.ebx = g_nGridDraw_BoxX + 0x30u;
        c.eax = g_nGridDraw_BoxY + 0x10u;
        gp4::call_regs(0x0054cb7e, c);
        c.eax = 0x1f1fu;
        gp4::call_regs(0x0054cc96, c);
        c.esi = GP4_GLOBAL(uint32_t, 0x00822278) * 4u + 0x007c30d4u;
        c.eax = *reinterpret_cast<uint32_t*>(c.esi);
        gp4::call_regs(0x0052ad47, c);
        c.esi = 0x00823100u;
        gp4::call_regs(0x0054d211, c);
    }
    c.eax = 1u;
    gp4::call_regs(0x0054cb71, c);
    *r = c;
}
GP4_IMPL(0x00547971, GridDraw_CarBox, "regs(ecx:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp); globals=fuzz:i32+layout=script_0054d798+script_0052ad37+textout_0054d211; gfields={0x00822278:u32[0..7], 0x00822280:u32[0..30], 0x007c2e7f:u8{=0,1,2,0x80,0xff}, 0x00838686*8/4:ptr[0x40]:u8{0x20,0x41,0x42,0}}")
