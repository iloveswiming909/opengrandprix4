#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws one datalog trace of signed word values (esi, records 0x1b bytes apart) for the graph window:
// x comes from the word at esi, y from the word at esi + ecx scaled by the channel at edi (+0xc offset,
// +8 scale, +0x10 bias), clamped to 0..0x0067b23a. The first point moves the pen, the rest draw lines.
// The y origin is the graph left (0x00831547), not the top, as in the original.
// Name: provisional, from gp4-decomp by deoka31.
// FUNCTION: GP4 0x005446a1
void __cdecl PerfPrint_DrawTrace_S16_ESI_EDI(gp4::Regs* r) {
    const uint8_t* sample = reinterpret_cast<const uint8_t*>(r->esi);
    const uint32_t valueOffset = r->ecx;
    const uint8_t* channel = reinterpret_cast<const uint8_t*>(r->edi);
    const int32_t limit = static_cast<int32_t>(reinterpret_cast<uint32_t>(GP4_ARRAY(uint8_t, 0x0067b23a)));
    uint32_t index = 0;
    do {
        const uint32_t dx = (static_cast<uint32_t>(*reinterpret_cast<const uint16_t*>(sample)) -
                             GP4_GLOBAL(uint32_t, 0x008310c0)) *
                            GP4_GLOBAL(uint32_t, 0x0083137b);
        const int64_t xProduct = static_cast<int64_t>(static_cast<int32_t>(dx)) *
                                 static_cast<int64_t>(GP4_GLOBAL(int32_t, 0x00831543));
        int32_t x = 0;
        if (GP4_GLOBAL(int32_t, 0x008310c4) != 0) {
            int32_t rem;
            x = gp4::idiv64(xProduct, GP4_GLOBAL(int32_t, 0x008310c4), &rem);
        }
        GP4_GLOBAL(int32_t, 0x0083138b) = static_cast<int32_t>(
            static_cast<uint32_t>(x >> 14) + GP4_GLOBAL(uint32_t, 0x00831547));

        const uint32_t raw = static_cast<uint32_t>(static_cast<int32_t>(*reinterpret_cast<const int16_t*>(sample + valueOffset)));
        const uint32_t scaled = (raw + *reinterpret_cast<const uint32_t*>(channel + 0xc)) *
                                    *reinterpret_cast<const uint32_t*>(channel + 8) +
                                *reinterpret_cast<const uint32_t*>(channel + 0x10);
        const int32_t negated = static_cast<int32_t>(0u - scaled);
        int32_t value = static_cast<int32_t>(static_cast<uint32_t>(negated) + static_cast<uint32_t>(limit));
        if (static_cast<int64_t>(negated) + limit < 0) {
            value = 0;
        }
        if (value > limit) {
            value = limit;
        }
        const int64_t yProduct =
            static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(value) -
                                                      GP4_GLOBAL(uint32_t, 0x008310cc))) *
            static_cast<int64_t>(GP4_GLOBAL(int32_t, 0x0083137f));
        gp4::Regs c = *r;
        c.st_in = 0;
        c.st_out = 0;
        c.st_xin_mask = 0;
        c.st_xout_mask = 0;
        c.eax = static_cast<uint32_t>(yProduct);
        c.edx = static_cast<uint32_t>(static_cast<uint64_t>(yProduct) >> 32);
        c.ebx = GP4_GLOBAL(uint32_t, 0x0083154f);
        c.esi = reinterpret_cast<uint32_t>(sample);
        c.ebp = index;
        gp4::call_regs(0x0053c854, c);
        int32_t y = 0;
        if (GP4_GLOBAL(int32_t, 0x008310d0) != 0) {
            const int64_t wide = static_cast<int64_t>((static_cast<uint64_t>(c.edx) << 32) | c.eax);
            int32_t rem;
            y = gp4::idiv64(wide, GP4_GLOBAL(int32_t, 0x008310d0), &rem);
        }
        y = static_cast<int32_t>(static_cast<uint32_t>(y >> 14) + GP4_GLOBAL(uint32_t, 0x00831547));
        const int32_t penX = GP4_GLOBAL(int32_t, 0x0083138b);
        if (index == 0) {
            gp4::stdcall_<0x005085e0, void>(penX, y);
        } else {
            gp4::stdcall_<0x00508610, void>(penX, y);
        }
        sample += 0x1b;
        ++index;
    } while (index < GP4_GLOBAL(uint32_t, 0x008312db));
    r->esi = reinterpret_cast<uint32_t>(sample);
    r->ebp = index;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(index, GP4_GLOBAL(uint32_t, 0x008312db)));
}
GP4_IMPL(0x005446a1, PerfPrint_DrawTrace_S16_ESI_EDI,
         "regs(esi:ptr[0x200]:bytes, ecx:u32[0..32], edi:ptr[0x20]:{8:i32[-100..100],0xc:i32[-1000..1000],0x10:i32[-7000000..7000000]}) -> (esi, ebp, eax, ecx, edx, ebx, edi); gfields={0x008310c0:i32[-70000..70000], 0x008310c4:u32{=0,100,1000,65536}, 0x008310cc:i32[-10000..10000], 0x008310d0:u32{=0,100000,1000000}, 0x008312db:u32[0..6], 0x0083137b:i32[-100..100], 0x0083137f:i32[-100..100], 0x00831543:i32[0..2000], 0x00831547:i32[-1000..1000], 0x0083154f:i32[0..1000], 0x007ab53c:u8{=0,1,1,1}, 0x00b1bfa4:u32{=0,0x1234}}; emu=skip:win32 MoveToEx+LineTo")
