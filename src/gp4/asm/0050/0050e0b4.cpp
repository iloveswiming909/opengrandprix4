#include <gp4/gp4.h>

#define g_nTyreMarks_DecalColumnCursor GP4_GLOBAL(uint32_t, 0x00948610)

// Hand-written routine (pushal/popal wrapper): blends one span of a record into a 4-row byte map.
// edx = layer descriptor (word +4 width, +6 height, +0x1a flags, dword +0 -> block whose dword +4 is the
// source bitmap), esi = span record, edi = destination map. Each destination byte becomes
// blendTable[(src << 8) | dst] (table at 0x00948c00). All registers are restored by popal.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nTyreMarks_DecalColumnCursor.
// FUNCTION: GP4 0x0050e0b4
void __cdecl TyreMarks_MidRow_PaintTrackDecal_EDX_ESI_EDI(gp4::Regs* r) {
    const uint8_t* desc = reinterpret_cast<const uint8_t*>(r->edx);
    const uint8_t* span = reinterpret_cast<const uint8_t*>(r->esi);
    uint8_t* dest = reinterpret_cast<uint8_t*>(r->edi);
    const uint8_t* table = &GP4_ARRAY(uint8_t, 0x00948c00)[0];

    if ((*reinterpret_cast<const uint16_t*>(desc + 0x1a) & 4) == 0) {
        return;
    }
    const int32_t start = (static_cast<int32_t>(static_cast<int8_t>(span[0])) + 0x80) >> 1;
    g_nTyreMarks_DecalColumnCursor = static_cast<uint32_t>(start);
    int32_t end = static_cast<int32_t>(*reinterpret_cast<const uint16_t*>(desc + 4) >> 1) + start;
    if (end > 0x80) {
        end = 0x80;
    }
    const int32_t count = end - start;
    if (count == 0) {
        return;
    }
    const uint32_t band = span[1] >> 3;
    if (band >= 4) {
        return;
    }
    dest += band << 8;
    int8_t lines = static_cast<int8_t>((span[2] & 0x1f) - 1);
    const uint8_t step = span[3] >> 1;
    int32_t rowEnd = static_cast<int32_t>(*reinterpret_cast<const uint16_t*>(desc + 6) >> 3) + static_cast<int32_t>(band);
    if (rowEnd > 4) {
        rowEnd = 4;
    }
    int32_t rows = rowEnd - static_cast<int32_t>(band);
    if (rows == 0) {
        return;
    }
    const uint8_t* src = *reinterpret_cast<const uint8_t* const*>(*reinterpret_cast<const uint32_t*>(desc) + 4);
    do {
        const uint32_t savedPos = g_nTyreMarks_DecalColumnCursor;
        int8_t line = lines;
        do {
            const uint8_t* s = src;
            uint8_t* d = dest + g_nTyreMarks_DecalColumnCursor;
            for (int32_t i = 0; i < count; ++i) {
                d[i] = table[(static_cast<uint32_t>(s[i]) << 8) | d[i]];
            }
            g_nTyreMarks_DecalColumnCursor = (step + g_nTyreMarks_DecalColumnCursor) & 0x7f;
            --line;
        } while (line >= 0);
        g_nTyreMarks_DecalColumnCursor = savedPos;
        src += 0x400;
        dest += 0x100;
        --rows;
    } while (rows != 0);
}
GP4_IMPL(0x0050e0b4, TyreMarks_MidRow_PaintTrackDecal_EDX_ESI_EDI, "regs(edx:ptr[0x20]:{0:ptr[0x10]:{4:ptr[0x1000]:bytes}, 4:u16[0..300], 6:u16[0..60], 0x1a:u16{0,4,0x14,0x4}}, esi:ptr[8]:bytes, edi:ptr[0x600]:bytes) -> (); gfields={0x00948c00*0x1000/1:u8, 0x00949c00*0x1000/1:u8, 0x0094ac00*0x1000/1:u8, 0x0094bc00*0x1000/1:u8, 0x0094cc00*0x1000/1:u8, 0x0094dc00*0x1000/1:u8, 0x0094ec00*0x1000/1:u8, 0x0094fc00*0x1000/1:u8, 0x00950c00*0x1000/1:u8, 0x00951c00*0x1000/1:u8, 0x00952c00*0x1000/1:u8, 0x00953c00*0x1000/1:u8, 0x00954c00*0x1000/1:u8, 0x00955c00*0x1000/1:u8, 0x00956c00*0x1000/1:u8, 0x00957c00*0x1000/1:u8}")
