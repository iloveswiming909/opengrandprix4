#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws the curve of one s16 channel: esi = first sample, ecx = byte offset of the value,
// edi = channel definition; samples are 0x1b bytes apart (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0054319e
void __cdecl DatalogGraph_DrawTrace_S16_ESI_EDI(gp4::Regs* r) {
    const uint8_t* sample = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->esi));
    const uint32_t offset = r->ecx;
    const int32_t* channel = reinterpret_cast<const int32_t*>(static_cast<uintptr_t>(r->edi));
    uint32_t index = 0;
    int32_t x;
    int32_t y;
    int32_t rem;
    do {
        const uint32_t time = *reinterpret_cast<const uint16_t*>(sample);
        gp4::stdcall_<0x004fe530, void>(
            time, static_cast<uint32_t>(*reinterpret_cast<const uint16_t*>(sample + offset)), r->edi);

        const int32_t dx = static_cast<int32_t>((time - GP4_GLOBAL(uint32_t, 0x008310c0)) * 0x278u);
        const int64_t px = static_cast<int64_t>(dx) * GP4_GLOBAL(int32_t, 0x0083137b);
        rem = static_cast<int32_t>(px >> 32);
        int32_t qx = 0;
        if (GP4_GLOBAL(int32_t, 0x008310c4) != 0) {
            qx = gp4::idiv64(px, GP4_GLOBAL(int32_t, 0x008310c4), &rem);
        }
        x = (qx >> 14) + 100;

        const int32_t datum = *reinterpret_cast<const int16_t*>(sample + offset);
        const uint32_t scaled = (static_cast<uint32_t>(datum) + static_cast<uint32_t>(channel[3])) *
                                static_cast<uint32_t>(channel[2]) + static_cast<uint32_t>(channel[4]);
        const int32_t negated = static_cast<int32_t>(0u - scaled);
        int32_t value = static_cast<int32_t>(static_cast<uint32_t>(negated) + 0x0067b23au);
        if (static_cast<int64_t>(negated) + 0x0067b23a < 0) {
            value = 0;
        }
        if (value > 0x0067b23a) {
            value = 0x0067b23a;
        }
        const int32_t dy = static_cast<int32_t>(
            (static_cast<uint32_t>(value) - GP4_GLOBAL(uint32_t, 0x008310cc)) * 0x13cu);
        const int64_t py = static_cast<int64_t>(dy) * GP4_GLOBAL(int32_t, 0x0083137f);
        rem = static_cast<int32_t>(py >> 32);
        int32_t qy = 0;
        if (GP4_GLOBAL(int32_t, 0x008310d0) != 0) {
            qy = gp4::idiv64(py, GP4_GLOBAL(int32_t, 0x008310d0), &rem);
        }
        y = (qy >> 14) + 0x60;

        if (index == 0) {
            GP4_GLOBAL(int32_t, 0x0083138b) = x;
            GP4_GLOBAL(int32_t, 0x0083138f) = y;
            gp4::cdecl_<0x00531b26, void>();
        } else {
            GP4_GLOBAL(int32_t, 0x0083138b) = x;
            GP4_GLOBAL(int32_t, 0x0083138f) = y;
            if (GP4_GLOBAL(uint8_t, 0x008312d6) != 0) {
                gp4::cdecl_<0x00531b09, void>();
            } else {
                gp4::cdecl_<0x00531b08, void>();
            }
        }
        sample += 0x1b;
        ++index;
    } while (index < GP4_GLOBAL(uint32_t, 0x008312db));

    r->eax = static_cast<uint32_t>(y);
    r->ebx = static_cast<uint32_t>(x);
    r->edx = static_cast<uint32_t>(rem);
    r->ebp = index;
    r->esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sample));
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(index, GP4_GLOBAL(uint32_t, 0x008312db)));
}
GP4_IMPL(0x0054319e, DatalogGraph_DrawTrace_S16_ESI_EDI, "regs(ecx:u32[0..15], esi:ptr[0x100]:bytes, edi:ptr[0x40]:{*bytes, 0:u32[0..26], 8:i32[-100..100], 0xc:i32[-1000..1000], 0x10:i32[-8388608..8388608]}) -> (eax, ebx, ecx, edx, esi, ebp, cf, pf, af, zf, sf, of); gfields={0x008310c0:i32[0..70000], 0x008310c4:u32{=0,100,1000,0xffffff38}, 0x008310cc:i32[0..7340032], 0x008310d0:u32{=0,100,1000,0xffffff38}, 0x0083137b:i32[-100..100], 0x0083137f:i32[-100..100], 0x008312db:u32[0..8], 0x008312d6:u8{=0,1}}")
