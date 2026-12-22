#include <gp4/gp4.h>

#define g_nTyreMarks_DecalColumnCursor GP4_GLOBAL(uint32_t, 0x00948610)

// Hand-written routine (pushal/popal wrapper, called from 0x0050e06d). When bit 2 of the record word at
// +0x1a is set, blends a run of source bytes into the destination at edi through the 64K blend table at
// 0x00948c00 (index = source << 8 | destination), writing each result twice. The run starts at column
// (esi[0] + 0x80) >> 2 (kept in 0x00948610), spans (min(word[+4] >> 2 + start, 0x40) - start) / 2 pairs,
// and is repeated esi[2] & 0x1f times with the column advanced by esi[3] >> 2 (mod 0x40) each time.
// All registers are restored by popal; the global ends at the start column.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nTyreMarks_DecalColumnCursor.
// FUNCTION: GP4 0x0050dfd4
void __cdecl TyreMarks_SegRecord_PaintTrackDecal_EDX_ESI_EDI(gp4::Regs* r) {
    uint8_t* rec = reinterpret_cast<uint8_t*>(r->edx);
    const int8_t* params = reinterpret_cast<const int8_t*>(r->esi);
    uint8_t* dest = reinterpret_cast<uint8_t*>(r->edi);

    if ((GP4_FIELD(uint16_t, rec, 0x1a) & 4) == 0) {
        return;
    }
    const int32_t start = ((int32_t)params[0] + 0x80) >> 2;
    g_nTyreMarks_DecalColumnCursor = (uint32_t)start;
    int32_t end = (int32_t)(GP4_FIELD(uint16_t, rec, 4) >> 2) + start;
    if (end > 0x40) {
        end = 0x40;
    }
    const uint32_t pairs = (uint32_t)(end - start) >> 1;
    if (pairs == 0) {
        return;
    }
    int8_t rows = (int8_t)((params[2] & 0x1f) - 1);
    const uint8_t step = (uint8_t)params[3] >> 2;
    const uint8_t* src = *reinterpret_cast<const uint8_t* const*>(*reinterpret_cast<const uint8_t* const*>(rec) + 0xc);
    uint32_t col = (uint32_t)start;
    do {
        uint8_t* d = dest + col;
        const uint8_t* s = src;
        for (uint32_t n = pairs; n != 0; n--) {
            const uint8_t v = GP4_ARRAY(uint8_t, 0x00948c00)[((uint32_t)*s << 8) | *d];
            s++;
            d[0] = v;
            d[1] = v;
            d += 2;
        }
        col = (step + col) & 0x3f;
        g_nTyreMarks_DecalColumnCursor = col;
        rows--;
    } while (rows >= 0);
    g_nTyreMarks_DecalColumnCursor = (uint32_t)start;
}
GP4_IMPL(0x0050dfd4, TyreMarks_SegRecord_PaintTrackDecal_EDX_ESI_EDI, "regs(ecx:u32, edx:ptr[0x20]:{0:ptr[0x20]:{0xc:ptr[0x40]:bytes}, 4:u32[0..0x100], 0x18:u32{0x40000,0,0x40000}}, esi:ptr[8]:bytes, edi:ptr[0x100]:bytes) -> (ecx)")
