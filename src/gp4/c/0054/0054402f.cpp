#include <gp4/gp4.h>

#define DAT_008310c0 GP4_GLOBAL(int32_t, 0x008310c0)
#define DAT_008310c4 GP4_GLOBAL(int32_t, 0x008310c4)
#define DAT_008310cc GP4_GLOBAL(int32_t, 0x008310cc)
#define DAT_008310d0 GP4_GLOBAL(int32_t, 0x008310d0)
#define DAT_0083137b GP4_GLOBAL(int32_t, 0x0083137b)
#define DAT_0083137f GP4_GLOBAL(int32_t, 0x0083137f)
#define DAT_0083139b GP4_GLOBAL(int32_t, 0x0083139b)
#define DAT_0083139f GP4_GLOBAL(int32_t, 0x0083139f)
#define DAT_008313a3 GP4_GLOBAL(int32_t, 0x008313a3)
#define DAT_0083153b GP4_GLOBAL(int32_t, 0x0083153b)
#define DAT_0083153f GP4_GLOBAL(int32_t, 0x0083153f)
#define DAT_00831543 GP4_GLOBAL(uint32_t, 0x00831543)
#define DAT_00831547 GP4_GLOBAL(int32_t, 0x00831547)
#define DAT_0083154b GP4_GLOBAL(int32_t, 0x0083154b)
#define DAT_0083154f GP4_GLOBAL(uint32_t, 0x0083154f)

// Grid and axis labels of the printed datalog graph. Vertical lines every 500 units across the total width
// (only inside the view), every N-th one numbered; N doubles until the labelled lines are at least 112 pixels
// apart. Then 9 horizontal lines, their pixel rows kept at 0x008313a7 (-1 = outside), and the Y labels of the
// up to 4 selected channels until all 9 label slots are used (after gp4-decomp's note, deoka31).
// No register is preserved: each comes back as the last code or callee left it.
// FUNCTION: GP4 0x0054402f
void __cdecl PerfPrint_DrawGridAndAxisLabels(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    const uint32_t font[1] = {GP4_GLOBAL(uint32_t, 0x00b1bf24)};
    gp4::call_regs_stdcall(0x00546636, c, font);
    c.eax = static_cast<uint32_t>(DAT_0083153f + 3);
    const uint32_t cursorY[1] = {c.eax};
    gp4::call_regs_stdcall(0x00546327, c, cursorY);
    const uint32_t pen[1] = {GP4_GLOBAL(uint32_t, 0x00b1bf7c)};
    gp4::call_regs_stdcall(0x00546654, c, pen);

    const int64_t span = static_cast<int64_t>(static_cast<int32_t>(DAT_00831543 * 500u)) * DAT_0083137b;
    int32_t spacing = 0;
    c.edx = static_cast<uint32_t>(static_cast<uint64_t>(span) >> 32);
    if (DAT_008310c4 != 0) {
        int32_t rem;
        spacing = gp4::idiv64(span, DAT_008310c4, &rem);
        c.edx = static_cast<uint32_t>(rem);
    }
    spacing >>= 14;
    if (static_cast<uint32_t>(spacing) < 1u) {
        spacing = 1;
    }
    int32_t every = 1;
    while (spacing < 0x70) {
        every <<= 1;
        spacing <<= 1;
    }
    c.eax = static_cast<uint32_t>(spacing);
    c.ebx = static_cast<uint32_t>(every);
    DAT_0083139b = every;
    DAT_0083139f = 1;
    DAT_008313a3 = 0;

    do {
        const int32_t offset = DAT_008313a3 - DAT_008310c0;
        c.eax = static_cast<uint32_t>(offset);
        if (offset >= 0) {
            const uint32_t zoomed = static_cast<uint32_t>(offset) * static_cast<uint32_t>(DAT_0083137b);
            const uint64_t product = static_cast<uint64_t>(zoomed) * DAT_00831543;
            const uint32_t total = static_cast<uint32_t>(DAT_008310c4);
            uint32_t scaled;
            if (total > static_cast<uint32_t>(product >> 32)) {
                uint32_t rem;
                scaled = gp4::div64(product, total, &rem);
                c.edx = rem;
            } else {
                scaled = total;
                c.edx = 0;
            }
            const int32_t x = (static_cast<int32_t>(scaled) >> 14) + DAT_00831547;
            c.eax = static_cast<uint32_t>(x);
            if (x <= DAT_0083154b) {
                c.ebx = static_cast<uint32_t>(x);
                int32_t bottom = DAT_0083153f;
                if (DAT_0083139f == 1) {
                    bottom += 3;
                }
                c.ecx = static_cast<uint32_t>(bottom);
                const uint32_t line[3] = {c.ecx, static_cast<uint32_t>(DAT_0083153b), c.ebx};
                gp4::call_regs_stdcall(0x00546690, c, line);
                c.ebx = static_cast<uint32_t>(x);
                if (DAT_0083139f == 1) {
                    c.ebx += 8u;
                    const uint32_t cursorX[1] = {c.ebx};
                    gp4::call_regs_stdcall(0x00546311, c, cursorX);
                    c.edi = 0x00823100u;
                    c.eax = static_cast<uint32_t>(DAT_008313a3);
                    c.ebx &= 0xffff00ffu;
                    gp4::call_regs(0x0054642c, c);
                    c.esi = 0x16u;
                    gp4::call_regs(0x0054d798, c);
                    c.esi = 0x00823100u;
                    gp4::call_regs(0x005461e9, c);
                }
            }
        }
        if (--DAT_0083139f == 0) {
            c.eax = static_cast<uint32_t>(DAT_0083139b);
            DAT_0083139f = static_cast<int32_t>(c.eax);
        }
        DAT_008313a3 += 500;
        c.eax = static_cast<uint32_t>(DAT_008313a3);
    } while (static_cast<int32_t>(c.eax) < DAT_008310c4);

    int32_t* rows = GP4_ARRAY(int32_t, 0x008313a7);
    uint32_t value = 0;
    c.ecx = 9;
    for (int i = 0; i < 9; ++i) {
        const int32_t delta = static_cast<int32_t>(value - static_cast<uint32_t>(DAT_008310cc));
        const int64_t zoomedY = static_cast<int64_t>(delta) * DAT_0083137f;
        c.eax = static_cast<uint32_t>(zoomedY);
        c.edx = static_cast<uint32_t>(static_cast<uint64_t>(zoomedY) >> 32);
        c.ebx = DAT_0083154f;
        c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rows + i));
        gp4::call_regs(0x0053c854, c);
        int32_t y = 0;
        if (DAT_008310d0 != 0) {
            int32_t rem;
            y = gp4::idiv64(static_cast<int64_t>((static_cast<uint64_t>(c.edx) << 32) | c.eax), DAT_008310d0, &rem);
            c.edx = static_cast<uint32_t>(rem);
        }
        y = (y >> 14) + DAT_0083153b;
        if (y < DAT_0083153b || y > DAT_0083153f) {
            y = -1;
        }
        c.eax = static_cast<uint32_t>(y);
        rows[i] = y;
        value += 0xcf647u;
        c.ecx = 8u - i;
    }
    c.ebx = value;
    c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rows + 9));

    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rows));
    c.ecx = 9;
    for (int i = 0; i < 9; ++i) {
        const int32_t y = rows[i];
        c.eax = static_cast<uint32_t>(y);
        c.esi += 4u;
        if (y != -1) {
            c.ebx = static_cast<uint32_t>(DAT_00831547 - 4);
            c.ecx = static_cast<uint32_t>(DAT_0083154b);
            const uint32_t line[3] = {c.ecx, c.eax, c.ebx};
            gp4::call_regs_stdcall(0x005466af, c, line);
        }
        c.ecx = 8u - i;
    }

    const uint8_t* channel = GP4_ARRAY(uint8_t, 0x00831377);
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(channel));
    c.ecx = 4;
    c.ebp = 0;
    for (int i = 0; i < 4; ++i) {
        const int32_t group = static_cast<int32_t>(channel[i]) - 1;
        c.edx = static_cast<uint32_t>(group);
        c.esi += 1u;
        if (group >= 0) {
            const uint32_t ecx = c.ecx;
            const uint32_t esi = c.esi;
            gp4::call_regs(0x0054423e, c);
            c.ecx = ecx;
            c.esi = esi;
        }
        if (c.ebp == 0x3ffffu) {
            break;
        }
        c.ecx = 3u - i;
    }

    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
}
GP4_IMPL(0x0054402f, PerfPrint_DrawGridAndAxisLabels, "regs() -> (eax, ebx, ecx, edx, esi, edi, ebp); globals=fuzz:i32+layout=strtab_00542da8+cursor_00545f09+surf_0054654a+pos_0054423e+script_0054d798; gfields={0x0083589e:ptr[0x40]:u8{=0,0x14,0x20,0x41,0x7f,0x80,0xff}, 0x008310c0:i32[0..3000], 0x008310c4:u32{=0,500,1000,1001,3000,5000,12345}, 0x008310cc:i32[-100000..3000000], 0x008310d0:u32{=0,0x100000,0x67b23a,0x800000}, 0x00831377:u8[0..21], 0x00831378:u8[0..21], 0x00831379:u8[0..21], 0x0083137a:u8[0..21], 0x0083137b:i32{=0x1000,0x4000,0x10000}, 0x0083137f:i32{=0x1000,0x4000,0x10000}, 0x0083153b:i32[0..100], 0x0083153f:i32[100..600], 0x00831543:u32[1..800], 0x00831547:i32[0..100], 0x0083154b:i32[100..900], 0x0083154f:u32[1..600]}")
