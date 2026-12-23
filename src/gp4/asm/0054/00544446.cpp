#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nDatalogGraph_ViewStartX GP4_GLOBAL(int32_t, 0x008310c0)
#define g_nDatalogGraph_ViewWidthX GP4_GLOBAL(int32_t, 0x008310c4)
#define g_nDatalogGraph_ViewStartY GP4_GLOBAL(int32_t, 0x008310cc)
#define g_nDatalogGraph_ViewRangeY GP4_GLOBAL(int32_t, 0x008310d0)
#define g_nDatalogGraph_TraceSampleCount GP4_GLOBAL(uint32_t, 0x008312db)
#define g_nDatalogGraph_ZoomFactorX GP4_GLOBAL(int32_t, 0x0083137b)
#define g_nDatalogGraph_ZoomFactorY GP4_GLOBAL(int32_t, 0x0083137f)
#define g_nDatalogGraph_PenX GP4_GLOBAL(int32_t, 0x0083138b)
#define g_nPerfPrint_GraphTop GP4_GLOBAL(int32_t, 0x0083153b)
#define g_nPerfPrint_GraphWidth GP4_GLOBAL(int32_t, 0x00831543)
#define g_nPerfPrint_GraphLeft GP4_GLOBAL(int32_t, 0x00831547)
#define g_nPerfPrint_GraphHeight GP4_GLOBAL(int32_t, 0x0083154f)

static const int32_t kGraphMaxY = 0x0067b23a;

// Draws one trace of the lap graph: ecx is the byte offset of the value in a sample, edi the trace definition
// (+8 scale, +0xc bias, +0x10 offset), esi the first sample (27 bytes each, distance word first). The first
// point moves the pen, the others draw lines (after gp4-decomp's note, deoka31).
// The emulator keeps the byte 0x007ab53c nonzero, so the y argument and the MoveTo/LineTo choice are not compared.
// FUNCTION: GP4 0x00544446
void __cdecl PerfPrint_DrawTrace_U8_ESI_EDI(gp4::Regs* r) {
    const uint32_t valueOffset = r->ecx;
    const int32_t* definition = reinterpret_cast<const int32_t*>(static_cast<uintptr_t>(r->edi));
    uint32_t sample = r->esi;
    uint32_t index = 0u;
    do {
        const uint32_t distance = *reinterpret_cast<const uint16_t*>(static_cast<uintptr_t>(sample));
        const int32_t scaledX = static_cast<int32_t>(
            (distance - static_cast<uint32_t>(g_nDatalogGraph_ViewStartX)) *
            static_cast<uint32_t>(g_nDatalogGraph_ZoomFactorX));
        const int64_t productX = static_cast<int64_t>(scaledX) * g_nPerfPrint_GraphWidth;
        int32_t x = 0;
        if (g_nDatalogGraph_ViewWidthX != 0) {
            int32_t remainder;
            x = gp4::idiv64(productX, g_nDatalogGraph_ViewWidthX, &remainder);
        }
        g_nDatalogGraph_PenX = (x >> 14) + g_nPerfPrint_GraphLeft;

        const uint32_t value = *reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(valueOffset + sample));
        const uint32_t level = (value + static_cast<uint32_t>(definition[3])) * static_cast<uint32_t>(definition[2]) +
                               static_cast<uint32_t>(definition[4]);
        const int32_t negated = static_cast<int32_t>(0u - level);
        int32_t graphY;
        if (static_cast<int64_t>(negated) + kGraphMaxY < 0) {
            graphY = 0;
        } else {
            graphY = static_cast<int32_t>(static_cast<uint32_t>(negated) + static_cast<uint32_t>(kGraphMaxY));
            if (graphY > kGraphMaxY) {
                graphY = kGraphMaxY;
            }
        }
        const int64_t productY =
            static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(graphY) -
                                                      static_cast<uint32_t>(g_nDatalogGraph_ViewStartY))) *
            g_nDatalogGraph_ZoomFactorY;
        gp4::Regs c = *r;
        c.eax = static_cast<uint32_t>(productY);
        c.edx = static_cast<uint32_t>(static_cast<uint64_t>(productY) >> 32);
        c.ebx = static_cast<uint32_t>(g_nPerfPrint_GraphHeight);
        gp4::call_regs(0x0053c854, c);
        int32_t y = 0;
        if (g_nDatalogGraph_ViewRangeY != 0) {
            int32_t remainder;
            const int64_t numerator = static_cast<int64_t>((static_cast<uint64_t>(c.edx) << 32) | c.eax);
            y = gp4::idiv64(numerator, g_nDatalogGraph_ViewRangeY, &remainder);
        }
        y = (y >> 14) + g_nPerfPrint_GraphTop;
        if (index == 0u) {
            gp4::stdcall_<0x005085e0, void>(g_nDatalogGraph_PenX, y);
        } else {
            gp4::stdcall_<0x00508610, void>(g_nDatalogGraph_PenX, y);
        }
        sample += 0x1bu;
        ++index;
    } while (index < g_nDatalogGraph_TraceSampleCount);

    r->esi = sample;
    r->ebp = index;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(index, g_nDatalogGraph_TraceSampleCount));
}
GP4_IMPL(0x00544446, PerfPrint_DrawTrace_U8_ESI_EDI,
         "regs(ecx:u32[0..26], esi:ptr[0x100]:bytes, edi:ptr[0x20]:{8:i32[-16..16],0xc:i32[-300..300],"
         "0x10:i32[-8000000..8000000]}) -> (eax, ecx, edx, ebx, esi, edi, ebp, cf, pf, af, zf, sf, of); "
         "globals=fuzz:i32+layout=gdi_007ab53c; gfields={0x008310c0:i32[0..1000],0x008310c4:i32{=0,1,7,100,-3},"
         "0x008310cc:i32[-1000..1000],0x008310d0:i32{=0,65536,1000000,0xfff0bdc0},0x008312db:u32[0..8],"
         "0x0083137b:i32[-16..16],0x0083137f:i32[-16..16],0x00831543:i32[-1000..1000],"
         "0x0083154f:i32[-1000..1000]}")
