#include <gp4/gp4.h>
#include <gp4/flags.h>

#define VIEW_START_X GP4_GLOBAL(int32_t, 0x008310c0)
#define VIEW_WIDTH_X GP4_GLOBAL(int32_t, 0x008310c4)
#define VIEW_START_Y GP4_GLOBAL(int32_t, 0x008310cc)
#define VIEW_RANGE_Y GP4_GLOBAL(int32_t, 0x008310d0)
#define DRAWING_BACKGROUND GP4_GLOBAL(uint8_t, 0x008312d6)
#define SAMPLE_COUNT GP4_GLOBAL(uint32_t, 0x008312db)
#define ZOOM_X GP4_GLOBAL(int32_t, 0x0083137b)
#define ZOOM_Y GP4_GLOBAL(int32_t, 0x0083137f)
#define PEN_X GP4_GLOBAL(int32_t, 0x0083138b)
#define PEN_Y GP4_GLOBAL(int32_t, 0x0083138f)

// Draws one u16 datalog trace: one sample every 0x1b bytes from esi, a second word at [esi + ecx]
// scaled by the record at edi.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005430ae
void __cdecl DatalogGraph_DrawTrace_U16_ESI_EDI(gp4::Regs* r) {
    const uint32_t offset = r->ecx;
    uint32_t sample = r->esi;
    const uint32_t scale = r->edi;
    uint32_t index = 0;
    uint32_t x;
    uint32_t y;
    uint32_t edx;
    do {
        const uint32_t value = *reinterpret_cast<const uint16_t*>(sample);
        const uint32_t other = *reinterpret_cast<const uint16_t*>(sample + offset);
        gp4::stdcall_<0x004fe530, void>(value, other, scale);

        const int32_t dx = static_cast<int32_t>((value - static_cast<uint32_t>(VIEW_START_X)) * 0x278u);
        const int64_t px = static_cast<int64_t>(dx) * ZOOM_X;
        int32_t rem;
        int32_t q = 0;
        if (VIEW_WIDTH_X != 0) {
            q = gp4::idiv64(px, VIEW_WIDTH_X, &rem);
        }
        x = static_cast<uint32_t>((q >> 14) + 100);

        const uint32_t word = *reinterpret_cast<const uint16_t*>(sample + offset);
        const uint32_t scaled = (word + *reinterpret_cast<const uint32_t*>(scale + 0xc)) *
                                    *reinterpret_cast<const uint32_t*>(scale + 8) +
                                *reinterpret_cast<const uint32_t*>(scale + 0x10);
        const int32_t negated = static_cast<int32_t>(0u - scaled);
        int32_t height = static_cast<int32_t>(static_cast<uint32_t>(negated) + 0x0067b23au);
        if (static_cast<int64_t>(negated) + 0x0067b23a < 0) {
            height = 0;
        }
        if (height > 0x0067b23a) {
            height = 0x0067b23a;
        }
        const int32_t dy = static_cast<int32_t>(
            (static_cast<uint32_t>(height) - static_cast<uint32_t>(VIEW_START_Y)) * 0x13cu);
        const int64_t py = static_cast<int64_t>(dy) * ZOOM_Y;
        edx = static_cast<uint32_t>(static_cast<uint64_t>(py) >> 32);
        q = 0;
        if (VIEW_RANGE_Y != 0) {
            q = gp4::idiv64(py, VIEW_RANGE_Y, &rem);
            edx = static_cast<uint32_t>(rem);
        }
        y = static_cast<uint32_t>((q >> 14) + 0x60);

        PEN_X = static_cast<int32_t>(x);
        PEN_Y = static_cast<int32_t>(y);
        if (index == 0) {
            gp4::cdecl_<0x00531b26, void>();
        } else if (DRAWING_BACKGROUND != 0) {
            gp4::cdecl_<0x00531b09, void>();
        } else {
            gp4::cdecl_<0x00531b08, void>();
        }
        sample += 0x1b;
        ++index;
    } while (index < SAMPLE_COUNT);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(index, SAMPLE_COUNT));
    r->eax = y;
    r->ebx = x;
    r->edx = edx;
    r->esi = sample;
    r->ebp = index;
}
GP4_IMPL(0x005430ae, DatalogGraph_DrawTrace_U16_ESI_EDI, "regs(ecx:u32{=0,2,7,0x40}, esi:ptr[0x100]:bytes, edi:ptr[0x40]:{8:i32[-100..100], 0xc:i32[-70000..70000], 0x10:i32[-7000000..7000000]}) -> (eax, ebx, esi, ebp); gfields={0x008310c0:i32[-1000..1000], 0x008310c4:i32{=0,0x3000,0x10000,0xffff8000}, 0x008310cc:i32[-1000..7000000], 0x008310d0:i32{=0,0x100000,0x400000,0xfff00000}, 0x008312d6:u8{=0,1}, 0x008312db:u32[0..4], 0x0083137b:i32[-10000..10000], 0x0083137f:i32[-10000..10000]}")
