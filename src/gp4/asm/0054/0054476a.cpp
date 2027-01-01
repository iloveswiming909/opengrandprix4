#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws one datalog trace: for each sample (stride 0x1b at esi) maps the word at +0 to screen X and
// the scaled, offset dword at [ecx+esi] (scale record at edi) to screen Y, then moves or draws to
// that point. esi ends past the last sample, ebp is the sample count; other registers are kept.
// Name: provisional, from gp4-decomp by deoka31 (MIT).
// FUNCTION: GP4 0x0054476a
void __cdecl PerfPrint_DrawTrace_S32_Unreferenced(gp4::Regs* r) {
    uint32_t sample = r->esi;
    const uint32_t offset = r->ecx;
    const uint8_t* scale = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->edi));
    uint32_t index = 0;

    do {
        const uint32_t time = *reinterpret_cast<const uint16_t*>(static_cast<uintptr_t>(sample));
        const int32_t dx = static_cast<int32_t>(
            (time - GP4_GLOBAL(uint32_t, 0x008310c0)) * GP4_GLOBAL(uint32_t, 0x0083137b));
        const int64_t wide = static_cast<int64_t>(dx) * GP4_GLOBAL(int32_t, 0x00831543);
        int32_t x = 0;
        if (GP4_GLOBAL(int32_t, 0x008310c4) != 0) {
            int32_t rem;
            x = gp4::idiv64(wide, GP4_GLOBAL(int32_t, 0x008310c4), &rem);
        }
        GP4_GLOBAL(int32_t, 0x0083138b) =
            static_cast<int32_t>(static_cast<uint32_t>(x >> 14) + GP4_GLOBAL(uint32_t, 0x00831547));

        uint32_t value = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(offset + sample));
        value += *reinterpret_cast<const uint32_t*>(scale + 0xc);
        value *= *reinterpret_cast<const uint32_t*>(scale + 8);
        value += *reinterpret_cast<const uint32_t*>(scale + 0x10);
        value = 0u - value;
        value += 0x0067b23au;
        value -= GP4_GLOBAL(uint32_t, 0x008310cc);
        const int64_t scaled = static_cast<int64_t>(static_cast<int32_t>(value)) *
                               GP4_GLOBAL(int32_t, 0x0083137f);

        gp4::Regs c = *r;
        c.st_in = 0;
        c.st_out = 0;
        c.st_xin_mask = 0;
        c.st_xout_mask = 0;
        c.eax = static_cast<uint32_t>(scaled);
        c.edx = static_cast<uint32_t>(static_cast<uint64_t>(scaled) >> 32);
        c.ebx = GP4_GLOBAL(uint32_t, 0x0083154f);
        gp4::call_regs(0x0053c854, c);

        int32_t y = 0;
        if (GP4_GLOBAL(int32_t, 0x008310d0) != 0) {
            int32_t rem;
            const uint64_t product = (static_cast<uint64_t>(c.edx) << 32) | c.eax;
            y = gp4::idiv64(static_cast<int64_t>(product), GP4_GLOBAL(int32_t, 0x008310d0), &rem);
        }
        y = static_cast<int32_t>(static_cast<uint32_t>(y >> 14) + GP4_GLOBAL(uint32_t, 0x0083153b));
        const int32_t penX = GP4_GLOBAL(int32_t, 0x0083138b);
        if (index == 0) {
            gp4::stdcall_<0x005085e0, void>(penX, y);
        } else {
            gp4::stdcall_<0x00508610, void>(penX, y);
        }

        sample += 0x1b;
        ++index;
    } while (index < GP4_GLOBAL(uint32_t, 0x008312db));

    r->esi = sample;
    r->ebp = index;
    r->eflags = gp4::flags::merge(r->eflags,
        gp4::flags::sub32(index, GP4_GLOBAL(uint32_t, 0x008312db)));
}
GP4_IMPL(0x0054476a, PerfPrint_DrawTrace_S32_Unreferenced, "regs(esi:ptr[0x100]:bytes, ecx:u32[0..8], edi:ptr[0x20]:i32[-100..100], eax:u32, ebx:u32, edx:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); gfields={0x008310c0:i32[-100..100], 0x0083137b:i32[-100..100], 0x00831543:i32[-1000..1000], 0x008310c4:i32{=0,100,1000,0xffffff9c}, 0x00831547:i32, 0x008310cc:i32[-100..100], 0x0083137f:i32{=0,1,0xffffffff,2}, 0x0083154f:i32{=0,1,2,0xffffffff}, 0x008310d0:i32{=0,100,0x4000,0xffffff9c}, 0x0083153b:i32, 0x008312db:u32[0..4]}")
