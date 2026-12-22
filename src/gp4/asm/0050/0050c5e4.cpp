#include <gp4/gp4.h>

// Walks a line from (x0, y0) to (x1, y1) (the four bytes of eax: x0, signed y0, x1, signed y1,
// each scaled by 256) across the 0x2000-byte map block selected by the word at edi+0x88, and
// recolours the six bytes around every newly entered cell (byte at cell-3 and cell+2 through the
// table at 0x948658, the four between through 0x948758). Steep lines mark one row, shallow lines
// also mark the row below (+0x100). All registers come back (pushal/popal).

static inline void RemapCell(uint8_t* p) {
    const uint8_t* const tableA = &GP4_ARRAY(uint8_t, 0x00948658)[0];
    const uint8_t* const tableB = &GP4_ARRAY(uint8_t, 0x00948758)[0];
    p[0] = tableA[p[0]];
    p[1] = tableB[p[1]];
    p[2] = tableB[p[2]];
    p[3] = tableB[p[3]];
    p[4] = tableB[p[4]];
    p[5] = tableA[p[5]];
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050c5e4
void __cdecl TyreMarks_DrawLineIntoNearRow_EDI(gp4::Regs* r) {
    const uint32_t packed = r->eax;
    const uint8_t* record = reinterpret_cast<const uint8_t*>(r->edi);

    gp4::Regs c = *r;
    c.ecx = packed;
    c.eax = static_cast<uint32_t>(static_cast<int32_t>(*reinterpret_cast<const int16_t*>(record + 0x88)));
    gp4::call_regs(0x0050c04d, c);
    uint8_t* const block = reinterpret_cast<uint8_t*>(c.eax);
    const uint32_t line = c.ecx;

    int32_t x = static_cast<int32_t>(line & 0xffu) << 8;
    int32_t y = static_cast<int32_t>(static_cast<int8_t>((line >> 8) & 0xffu)) << 8;
    const int32_t x1 = static_cast<int32_t>((line >> 16) & 0xffu) << 8;
    const int32_t y1 = static_cast<int32_t>(static_cast<int8_t>((line >> 24) & 0xffu)) << 8;
    const int32_t dx = x1 - x;
    const int32_t dy = y1 - y;

    int32_t& absDx = GP4_GLOBAL(int32_t, 0x00967998);
    int32_t& absDy = GP4_GLOBAL(int32_t, 0x0096799c);
    int32_t& stepY = GP4_GLOBAL(int32_t, 0x009679a0);
    int32_t& steps = GP4_GLOBAL(int32_t, 0x009e7d60);

    absDx = dx < 0 ? -dx : dx;
    absDy = dy < 0 ? -dy : dy;
    int32_t longest = absDx < absDy ? absDy : absDx;
    longest = static_cast<int32_t>(static_cast<uint32_t>(longest) >> 8);
    if (longest < 1) {
        longest = 1;
    }
    const int32_t stepX = dx / longest;
    stepY = dy / longest;
    steps = longest;

    uint32_t cell = ((static_cast<uint32_t>(x) >> 8) & 0xffu) | (static_cast<uint32_t>(y) & 0xff00u);
    cell &= 0x1fffu;

    const bool steep = absDx * 4 < absDy;
    do {
        x += stepX;
        y += stepY;
        const uint32_t next = (((static_cast<uint32_t>(x) >> 8) & 0xffu) | (static_cast<uint32_t>(y) & 0xff00u)) & 0x1fffu;
        if (cell != next) {
            const uint8_t column = static_cast<uint8_t>(cell);
            const bool inside = column >= 3 && column <= 0xfd;
            if (inside) {
                RemapCell(block + cell - 3);
            }
            if (!steep && cell < 0x1f00u && inside) {
                RemapCell(block + cell + 0xfd);
            }
            cell = next;
        }
        --steps;
    } while (steps != 0);
}
GP4_IMPL(0x0050c5e4, TyreMarks_DrawLineIntoNearRow_EDI, "regs(eax:u32, edi:ptr[0x90]:bytes) -> (edx); gfields={0x0073d258:ptr[0x10200]:bytes, 0x00948658*128/4:u32}")
