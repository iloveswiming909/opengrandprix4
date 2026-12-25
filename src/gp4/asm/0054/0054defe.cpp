#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nFont_FirstCharCode GP4_GLOBAL(uint32_t, 0x00833f48)
#define g_nFont_CharSpacing GP4_GLOBAL(uint32_t, 0x00833f6c)
#define g_bMenuText_CursorMovedFlag GP4_GLOBAL(uint8_t, 0x00833f74)
#define g_bFont_LastFittingCharCode GP4_GLOBAL(uint8_t, 0x00833f75)
#define g_bFont_CurrentCharCode GP4_GLOBAL(uint8_t, 0x00833f76)
#define g_nFont_GlyphWidth GP4_GLOBAL(uint32_t, 0x00833f78)
#define g_dwFont_GlyphOffsetTablePtr GP4_GLOBAL(uint32_t, 0x00833f90)
#define g_nXInput_BoxLeft GP4_GLOBAL(uint32_t, 0x00838c18)
#define g_nXInput_BoxRight GP4_GLOBAL(uint32_t, 0x00838c20)
#define g_nXInput_LineBreakCount GP4_GLOBAL(uint32_t, 0x00838c2a)

// Breaks the text of the edit record at edi ([edi] = start, [edi+4] = terminator, [edi+8] = cursor)
// into lines that fit the input box, inserting 0x0a before a character that does not fit, then drops
// lines until fewer than 6 breaks remain (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0054defe
void __cdecl XInput_InsertSoftBreaksAndLimitLines_EDI(gp4::Regs* r) {
    uint32_t* record = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(r->edi));
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    g_nXInput_LineBreakCount = 0;
    uint32_t pos = record[0];
    uint32_t eax;
    int32_t room;
    for (;;) {
        g_bMenuText_CursorMovedFlag = 0xff;
        eax = g_nXInput_BoxLeft;
        room = static_cast<int32_t>(g_nXInput_BoxRight - eax - 6u);
        uint8_t ch;
        for (;;) {
            ch = *reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(pos));
            eax = (eax & 0xffffff00u) | ch;
            if (ch < 0x14) {
                break;
            }
            g_bFont_CurrentCharCode = ch;
            uint32_t code = ch;
            if (code < 0x20) {
                if (ch == 0x14) {
                    code = 0x20;
                } else if (ch == 0x15) {
                    code = 0x2d;
                } else {
                    code += 0x1a;
                }
            }
            const uint32_t slot = (code - g_nFont_FirstCharCode) << 2;
            uint32_t glyph = g_dwFont_GlyphOffsetTablePtr;
            glyph += *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(slot + glyph));
            const uint32_t width = *reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(glyph));
            g_nFont_GlyphWidth = width;
            c.eax = width;
            c.ebx = glyph;
            c.edx = static_cast<uint32_t>(room);
            c.esi = pos;
            gp4::call_regs(0x0054d6f1, c);
            eax = c.eax + glyph;
            eax += g_nFont_CharSpacing;
            r->ebx = glyph;
            const bool fits = !(room < static_cast<int32_t>(eax));
            room = static_cast<int32_t>(static_cast<uint32_t>(room) - eax);
            if (!fits) {
                c.eax = 1u;
                c.edx = pos;
                c.esi = pos;
                gp4::call_regs(0x0054e12a, c);
                room = static_cast<int32_t>(c.edx);
                if (c.edx < record[2]) {
                    record[2] += c.eax;
                }
                eax = (c.eax & 0xffffff00u) | 0x0au;
                ch = 0x0a;
                *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(pos)) = ch;
                break;
            }
            eax = (eax & 0xffffff00u) | g_bFont_CurrentCharCode;
            g_bFont_LastFittingCharCode = static_cast<uint8_t>(eax);
            ++pos;
        }
        if (ch == 0) {
            break;
        }
        ++pos;
        g_nXInput_LineBreakCount += 1u;
    }

    uint32_t edx = static_cast<uint32_t>(room);
    while (g_nXInput_LineBreakCount >= 6u) {
        pos = record[0];
        uint8_t ch;
        do {
            ch = *reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(pos));
            ++pos;
            eax = (eax & 0xffffff00u) | ch;
        } while (ch >= 0x14);
        if (!(static_cast<int32_t>(pos) < static_cast<int32_t>(record[2]))) {
            pos = record[1];
            do {
                --pos;
            } while (*reinterpret_cast<const int8_t*>(static_cast<uintptr_t>(pos)) >= 0x14);
            c.edx = pos;
            c.eax = record[1] - pos;
            c.esi = pos;
            gp4::call_regs(0x0054e13f, c);
            eax = c.eax;
            edx = c.edx;
            g_nXInput_LineBreakCount -= 1u;
            break;
        }
        record[2] -= pos - record[0];
        c.edx = record[0];
        c.eax = pos - c.edx;
        c.esi = pos;
        gp4::call_regs(0x0054e13f, c);
        eax = c.eax;
        edx = c.edx;
        g_nXInput_LineBreakCount -= 1u;
    }

    const uint32_t breaks = g_nXInput_LineBreakCount;
    const uint32_t flags = gp4::flags::sub32(breaks, 6u);
    if (static_cast<int32_t>(breaks) >= 6) {
        gp4::Regs d = c;
        d.esi = 0x0054e004;
        gp4::call_regs(0x0054e232, d);
    }
    r->eax = eax;
    r->edx = edx;
    r->esi = pos;
    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x0054defe, XInput_InsertSoftBreaksAndLimitLines_EDI, "regs(edi:ptr[0x10]:layout=rec_0054defe, eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=layout=text_0054defe")
