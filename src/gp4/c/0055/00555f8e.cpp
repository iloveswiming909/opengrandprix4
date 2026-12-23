#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bTrackBuild_PassNumber GP4_GLOBAL(uint8_t, 0x0086857c)
#define g_dwTrackBuild_ArrayEndPtr GP4_GLOBAL(uint32_t, 0x00866eb8)
#define g_dwTrackBuild_ArraySizeBytes GP4_GLOBAL(uint32_t, 0x00866ebc)

static inline bool FeatureBitSet(uint32_t record, uint32_t bit) {
    const uint8_t* bits = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(record + 0x2c));
    return ((bits[bit >> 3] >> (bit & 7)) & 1) != 0;
}

// FUNCTION: GP4 0x00555f8e
// Track command E9 (pass 3, 9 words at esi): if the feature bit of the type in word 0 is set both in
// ring record ebx and in the record word 7 - 1 further on, builds the 10-byte record at 0x962f9c from
// the defaults and the arguments and assigns it to the slot range (after gp4-decomp's note, deoka31).
void __cdecl FUN_00555f8e(gp4::Regs* r) {
    const uint32_t esi = r->esi;
    if (g_bTrackBuild_PassNumber == 3) {
        const uint16_t* args = reinterpret_cast<const uint16_t*>(static_cast<uintptr_t>(esi));
        const uint32_t type = args[0];
        const uint32_t bit = (type & 0xff00u) | GP4_ARRAY(uint8_t, 0x00962fbe)[type];
        if (FeatureBitSet(r->ebx, bit)) {
            const uint32_t offset = static_cast<uint32_t>(static_cast<uint16_t>(args[7] - 1)) * 0x160u;
            uint32_t last = offset + r->ebx;
            if (last >= g_dwTrackBuild_ArrayEndPtr) {
                last -= g_dwTrackBuild_ArraySizeBytes;
            }
            if (FeatureBitSet(last, bit)) {
                GP4_GLOBAL(uint32_t, 0x00962f9c) = GP4_GLOBAL(uint32_t, 0x00962fac);
                GP4_GLOBAL(uint32_t, 0x00962fa0) = GP4_GLOBAL(uint32_t, 0x00962fb0);
                GP4_GLOBAL(uint16_t, 0x00962fa4) = GP4_GLOBAL(uint16_t, 0x00962fb4);
                GP4_GLOBAL(uint8_t, 0x00962fa4) =
                    static_cast<uint8_t>(GP4_FIELD(uint16_t, reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ebx)), 0x1a));
                GP4_GLOBAL(uint8_t, 0x00962fa0) = static_cast<uint8_t>(args[1]);
                GP4_GLOBAL(uint32_t, 0x00962fa8) = args[7];
                GP4_GLOBAL(uint16_t, 0x00962f9c) = args[2];
                GP4_GLOBAL(uint8_t, 0x00962fa1) = static_cast<uint8_t>(args[3]);
                int16_t width = static_cast<int16_t>(args[4]);
                if (width > 0xff) {
                    width = 0xff;
                }
                if (width < 1) {
                    width = 1;
                }
                GP4_GLOBAL(uint8_t, 0x00962fa2) = static_cast<uint8_t>(width);
                GP4_GLOBAL(uint8_t, 0x00962fa3) = static_cast<uint8_t>(args[5]);
                GP4_GLOBAL(uint8_t, 0x00962f9e) = static_cast<uint8_t>((args[6] & 0x7f) | 0x80);
                GP4_GLOBAL(uint8_t, 0x00962f9f) = static_cast<uint8_t>((args[6] >> 8) | 3);
                GP4_GLOBAL(uint8_t, 0x00962fa5) = static_cast<uint8_t>(args[8]);

                gp4::Regs c = *r;
                c.eax = args[8];
                c.ecx = bit;
                c.edx = (r->edx & 0xffff0000u) | (offset >> 16);
                c.ebp = type;
                gp4::call_regs(0x005590b4, c);
            }
        }
    }
    r->esi = esi + 0x12u;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(esi, 0x12u));
}
GP4_IMPL(0x00555f8e, FUN_00555f8e, "regs(ebx:rec[0x8943a0,0x160,0..3], esi:ptr[0x20]:{0:u16[0..31], 2:u16, 4:u16, 6:u16, 8:u16{=0,1,2,0xff,0x100,0x7fff,0x8000,0xffff,0x40}, 0xa:u16, 0xc:u16, 0xe:u16[1..4], 0x10:u16}) -> (esi, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=ring_008943a0+keys_0055906c+count_009559f4; gfields={0x0086857c:u8{=3,3,3,2}, 0x00866ec0:u32{=0x8943a0}, 0x009559e8:u32{=0x738fe4}, 0x00962fbe*32:u8[0..31], 0x008943cc*32/0x160:u32{=0xffffffff,0xffffffff,0xfffffffe,0x7fffffff,0}, 0x008943d0*32/0x160:u32, 0x008943d4*32/0x160:u32, 0x008943d8*32/0x160:u32}")
