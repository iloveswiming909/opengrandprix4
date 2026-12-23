#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bQuickRace_GridPosition GP4_GLOBAL(uint8_t, 0x007ab756)
#define g_bQuickRace_GridPositionOtherLinkPC GP4_GLOBAL(uint8_t, 0x007a93b2)

// Grid position slider (menu item esi). Without a link it is MenuDraw_SliderWithNumber; with one it draws
// the bar and "own (other PC)", e.g. "3 (5)". Only esi is saved on the link path (after gp4-decomp's note,
// deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053ae81
void __cdecl MenuDraw_GridPosSlider_ShowOtherLinkPC(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    if (g_bNetLink_IsConnected != 0xff) {
        gp4::call_regs(0x0053a393, c);
        r->eflags = c.eflags;
        return;
    }

    const uint32_t record = r->esi;
    c.eax = 0u;
    gp4::call_regs(0x0054cb71, c);
    gp4::call_regs(0x0053a805, c);

    c.ebx = GP4_FIELD(uint16_t, record, 4);
    c.eax = GP4_FIELD(uint16_t, record, 6);
    c.ebp = GP4_FIELD(uint16_t, record, 8);
    c.ecx = GP4_FIELD(uint16_t, record, 0xa);
    gp4::call_regs(0x0054d709, c);
    const uint32_t mean = (c.ebx + c.ebp) >> 1;

    c.eax = g_bQuickRace_GridPosition;
    c.edi = 0x00823100u;
    c.ebx = (mean & ~0xffffu) | 0x4016u;
    c.ecx = (c.ecx & ~0xffu) | 2u;
    gp4::call_regs(0x0054dad5, c);

    GP4_FIELD(uint8_t, c.edi, 0) = 0x20;
    GP4_FIELD(uint8_t, c.edi, 1) = 0x28;
    c.edi += 2;
    c.eax = g_bQuickRace_GridPositionOtherLinkPC;
    c.ebx = (c.ebx & ~0xffffu) | 0x4016u;
    c.ecx = (c.ecx & ~0xffu) | 2u;
    gp4::call_regs(0x0054dad5, c);

    GP4_FIELD(uint8_t, c.edi, 0) = 0x29;
    c.edi += 1;
    c.eax = (c.eax & ~0xffu) | 0x29u;
    GP4_FIELD(uint8_t, c.edi, 0) = 0;

    c.ebx = mean;
    c.esi = 0x00823100u;
    gp4::call_regs(0x0054d707, c);
    gp4::call_regs(0x0054d211, c);
    c.eax = 1u;
    gp4::call_regs(0x0054cb71, c);

    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0053ae81, MenuDraw_GridPosSlider_ShowOtherLinkPC, "regs(ebx:u32, ecx:u32, edx:u32, esi:ptr[0x40]:{4:u16,8:u16,0xe:ptr[8]:bytes,0x12:u32[0..0xc3f],0x1f:u8{=0,0x10,0x20,0x30,0x80,0x90,0xa0,0xb0}}) -> (eax, ebx, ecx, edx, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+pool_00549db9+textout_0054d211+script_all_00835846; gfields={0x00822248:i32{=0,100,0x4000,0x8000,0x10000,0x10100}, 0x007aafd3:u8{=0,0xff}, 0x007ab756:u8, 0x007a93b2:u8}")
