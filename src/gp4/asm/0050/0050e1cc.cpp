#include <gp4/gp4.h>

#define g_nTyreMarks_DecalColumnCursor GP4_GLOBAL(uint32_t, 0x00948610)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050e1cc
void __cdecl TyreMarks_NearRow_PaintTrackDecal_EDX_ESI_EDI(gp4::Regs* r) {
    const uint8_t* desc = reinterpret_cast<const uint8_t*>(r->edx);
    const uint8_t* entry = reinterpret_cast<const uint8_t*>(r->esi);
    uint8_t* dst = reinterpret_cast<uint8_t*>(r->edi);
    const uint8_t* pal = &GP4_ARRAY(uint8_t, 0x00948c00)[0];

    if ((*reinterpret_cast<const uint16_t*>(desc + 0x1a) & 4) == 0) {
        return;
    }

    const int32_t col = static_cast<int32_t>(static_cast<int8_t>(entry[0])) + 0x80;
    g_nTyreMarks_DecalColumnCursor = static_cast<uint32_t>(col);

    const uint32_t width = *reinterpret_cast<const uint16_t*>(desc + 4);
    int32_t end = col + static_cast<int32_t>(width);
    if (end > 0x100) {
        end = 0x100;
    }
    const int32_t count = end - col;
    if (count == 0) {
        return;
    }

    const uint32_t row = entry[1];
    if (row >= 0x20) {
        return;
    }
    dst += row * 0x100;

    uint32_t runs = entry[2] & 0x1f;
    if (runs == 0) {
        runs = 1;
    }
    const uint32_t step = entry[3];

    const uint32_t height = *reinterpret_cast<const uint16_t*>(desc + 6);
    int32_t endRow = static_cast<int32_t>(row + height);
    if (endRow > 0x20) {
        endRow = 0x20;
    }
    const int32_t rows = endRow - static_cast<int32_t>(row);
    if (rows == 0) {
        return;
    }

    const uint8_t* src = **reinterpret_cast<const uint8_t* const* const*>(desc);
    const uint32_t dwords = static_cast<uint32_t>(count) >> 2;
    if (dwords == 0) {
        return;
    }

    uint32_t cursor = static_cast<uint32_t>(col);
    for (int32_t y = 0; y < rows; ++y) {
        for (uint32_t k = 0; k < runs; ++k) {
            const uint8_t* s = src;
            uint8_t* d = dst + cursor;
            for (uint32_t i = 0; i < dwords; ++i) {
                for (uint32_t b = 0; b < 4; ++b) {
                    d[i * 4 + b] = pal[(static_cast<uint32_t>(s[i * 4 + b]) << 8) | d[i * 4 + b]];
                }
            }
            cursor = (cursor + step) & 0xff;
        }
        cursor = static_cast<uint32_t>(col);
        src += 0x100;
        dst += 0x100;
    }
}
GP4_IMPL(0x0050e1cc, TyreMarks_NearRow_PaintTrackDecal_EDX_ESI_EDI, "regs(edx:ptr[0x20]:{0:ptr[0x4]:{0:ptr[0x2000]:u8[0..31]}, 4:u16{=0,1,2,3,4,8,0x100,0x200}, 6:u16{=0,1,2,4,0x10,0x20,0x40}, 0x1a:u16{=0,4}}, esi:ptr[0x10]:{0:u8[0..255], 1:u8[0..39], 2:u8[0..31], 3:u8[0..255]}, edi:ptr[0x2000]:bytes) -> (ecx); gfields={0x00948610:u32}")
