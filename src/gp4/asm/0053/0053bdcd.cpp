#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_szMenuDraw_NumberTextBuf_addr 0x00823100u
#define DAT_0082fcf9 GP4_GLOBAL(uint32_t, 0x0082fcf9)  // gauge left
#define DAT_0082fcfd GP4_GLOBAL(uint32_t, 0x0082fcfd)  // gauge top
#define DAT_0082fd01 GP4_GLOBAL(uint32_t, 0x0082fd01)  // gauge right
#define DAT_0082fd05 GP4_GLOBAL(uint32_t, 0x0082fd05)  // gauge bottom
#define DAT_0082fd0c GP4_GLOBAL(uint8_t, 0x0082fd0c)   // scale side
#define g_nVertGauge_BarColour15 GP4_GLOBAL(uint32_t, 0x0082fd10)
#define g_nVertGauge_BarHeightPx GP4_GLOBAL(uint32_t, 0x0082fd14)
#define DAT_0082fd18 GP4_GLOBAL(int32_t, 0x0082fd18)   // tick counter

// Vertical gauge menu item (level in eax, colour in ebx, scale side in dl, item in esi): bar of
// height level*80/0xd70, the number (80 - height)/2 with one decimal plus the item's unit text,
// value and colour passed to the GUI, and five scale ticks (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0053bdcd
void __cdecl MenuDraw_VerticalGauge_EAXlevel_EBXcolour_DLside(gp4::Regs* r) {
    const uint32_t item = r->esi;
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    DAT_0082fd0c = static_cast<uint8_t>(r->edx);
    g_nVertGauge_BarColour15 = r->ebx;
    uint32_t rem;
    g_nVertGauge_BarHeightPx = gp4::div64(static_cast<uint64_t>(r->eax) * 0x50u, 0xd70u, &rem);
    c.ebx = 0xd70u;
    c.edx = rem;
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    c.eax = 0;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0x6318u;
    gp4::call_regs(0x00531af4, c);

    c.ebx = GP4_FIELD(uint16_t, item, 4);
    c.eax = GP4_FIELD(uint16_t, item, 6);
    c.ebp = GP4_FIELD(uint16_t, item, 8);
    c.ecx = GP4_FIELD(uint16_t, item, 0xa);
    DAT_0082fcf9 = c.ebx;
    DAT_0082fcfd = c.eax;
    DAT_0082fd01 = c.ebp;
    DAT_0082fd05 = c.ecx;
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x00531b2b, c);
    c.ebx += 1;
    c.eax += 1;
    c.ebp -= 1;
    c.ecx -= 1;
    gp4::call_regs(0x00531b3d, c);

    {
        gp4::Regs p = c;
        p.eax = g_nVertGauge_BarColour15;
        gp4::call_regs(0x00531af4, p);
        p.eax = p.ecx - g_nVertGauge_BarHeightPx + 1;
        if (static_cast<int32_t>(p.eax) <= static_cast<int32_t>(p.ecx)) {
            gp4::call_regs(0x00531b2e, p);
        }
        c.eflags = p.eflags;
    }
    gp4::call_regs(0x0054d70a, c);

    c.ebx = (c.ebx + c.ebp) >> 1;
    const uint32_t middle = c.ebx;
    c.edi = g_szMenuDraw_NumberTextBuf_addr;
    c.eax = (0x50u - g_nVertGauge_BarHeightPx) >> 1;
    c.ebx &= 0xffff00ffu;
    c.edx = 1;
    gp4::call_regs(0x0054db64, c);

    gp4::stdcall_<0x00503550, void>(static_cast<uint32_t>(GP4_FIELD(uint8_t, item, 0xc)), c.eax,
                                    g_nVertGauge_BarColour15);

    c.esi = GP4_FIELD(uint32_t, item, 0x12);
    gp4::call_regs(0x0054d798, c);

    c.esi = g_szMenuDraw_NumberTextBuf_addr;
    c.ebx = middle;
    gp4::call_regs(0x0054d707, c);
    gp4::call_regs(0x0054d211, c);
    c.eax = 1;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0;
    gp4::call_regs(0x00531af4, c);

    DAT_0082fd18 = 4;
    int32_t left;
    do {
        const uint32_t span = DAT_0082fd05 - DAT_0082fcfd - 2;
        c.eax = gp4::div64(static_cast<uint64_t>(span) * static_cast<uint32_t>(DAT_0082fd18), 4u, &c.edx);
        c.eax += DAT_0082fcfd;
        c.eax += 1;
        if (DAT_0082fd0c == 0xff) {
            c.ebx = DAT_0082fcf9 - 1;
            c.ecx = c.ebx;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.ebx, 2));
            c.ebx -= 2;
        } else {
            c.ebx = DAT_0082fd01 + 1;
            c.ecx = c.ebx;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.ecx, 2));
            c.ecx += 2;
        }
        gp4::call_regs(0x00531b27, c);
        left = DAT_0082fd18;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::dec32(static_cast<uint32_t>(left), c.eflags));
        DAT_0082fd18 = left - 1;
    } while (left > 0);

    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0053bdcd, MenuDraw_VerticalGauge_EAXlevel_EBXcolour_DLside, "regs(eax:u32{=0,1,0x2b,0x2c,0x57,0x100,0x6b8,0xa14,0xd6f,0xd70}, ebx:u32, ecx:u32, edx:u32{=0,0xff,0x12345600,0xffffffff}, esi:ptr[0x20]:{*bytes, 0xc:u8{=0,1,2,3}, 0x12:u32{=0,1,2,3,5,6,7,0xba6,0xbad,0xbb1,0xbbb}}, ebp:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_0054d798+list_00549db9; gfields={0x00668238*8/4:u32{=1,2,3}, 0x00668258:u32{=0}, 0x00b2dd0c:ptr[0x2800]:bytes, 0x00b3d52c*4/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x005c9920}}, 0xd0*4/4:u32{=0}, 0x3c4:i32[0..4], 0x3c8:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}, 0x00b471c4:ptr[0x100]:{0x10*8/4:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=0,1,2,3,4,5}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x40]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
