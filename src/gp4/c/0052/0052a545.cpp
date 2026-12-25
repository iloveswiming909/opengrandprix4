#include <gp4/gp4.h>
#include <gp4/flags.h>

// pushal/popal wrapper: refreshes the "last minute changes" menu item states (local twin, chain head
// 0x0085008f) and applies the 64-bit item lock mask. All registers are restored; only the flags the
// final callee leaves survive. (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x0052a545
void __cdecl LastMinuteChanges_UpdateItemStatesLocal(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    const uint32_t head = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&GP4_GLOBAL(uint8_t, 0x0085008f)));

    // Item 38: the setup type.
    uint32_t item = head;
    for (int n = 0x26; n != 0; --n) {
        item = GP4_FIELD(uint32_t, item, 0);
    }
    if (GP4_GLOBAL(uint8_t, 0x0081d1d6) != 0) {
        GP4_FIELD(uint32_t, item, 0x2a) = 1;
        if (GP4_GLOBAL(uint8_t, 0x0081d1d4) >= 2) {
            gp4::call_regs(0x0052a1a0, c);
            GP4_GLOBAL(uint8_t, 0x0081d1d4) &= 1;
            gp4::cdecl_<0x0052a12d, int>();
            GP4_GLOBAL(uint8_t, 0x0081e4fb) = 0xff;
        }
    } else {
        GP4_FIELD(uint32_t, item, 0x2a) = 3;
    }

    // Items 19..: stop and lap rows, pointing at the automatic strategy or the edit buffer.
    item = head;
    for (int n = 0x13; n != 0; --n) {
        item = GP4_FIELD(uint32_t, item, 0);
    }
    uint8_t* stops;
    uint8_t* percent;
    if (GP4_GLOBAL(uint8_t, 0x0081d1d5) != 0) {
        stops = &GP4_GLOBAL(uint8_t, 0x0081d223);
        percent = &GP4_GLOBAL(uint8_t, 0x0081d224);
    } else {
        stops = &GP4_GLOBAL(uint8_t, 0x0081d1fa);
        percent = &GP4_GLOBAL(uint8_t, 0x0081d1fc);
    }
    for (int n = 4; n != 0; --n) {
        GP4_FIELD(uint8_t*, item, 0xe) = stops;
        GP4_FIELD(uint8_t, item, 0x1f) &= 0x7f;
        if (static_cast<uint32_t>(*stops) == GP4_FIELD(uint32_t, item, 0x26)) {
            GP4_FIELD(uint8_t, item, 0x1f) |= 0x80;
        }
        GP4_FIELD(uint8_t, item, 0x1f) |= 0x40;
        item = GP4_FIELD(uint32_t, item, 0);
    }
    for (int n = 3; n != 0; --n) {
        GP4_FIELD(uint8_t*, item, 0xe) = percent;
        GP4_FIELD(uint8_t, item, 0x1f) |= 0x40;
        item = GP4_FIELD(uint32_t, item, 0);
        GP4_FIELD(uint8_t*, item, 0xe) = percent;
        GP4_FIELD(uint8_t, item, 0x1f) |= 0x40;
        item = GP4_FIELD(uint32_t, item, 0);
        GP4_FIELD(uint8_t*, item, 0xe) = percent;
        GP4_FIELD(uint8_t, item, 0x1f) |= 0x40;
        item = GP4_FIELD(uint32_t, item, 0);
        ++percent;
    }
    gp4::call_regs(0x005295e0, c);

    // Lock mask, low half in eax (with ebx merged at the end), high half in edx.
    uint32_t mask = 0;
    uint32_t rows = 0;
    uint32_t count;
    if (GP4_GLOBAL(uint8_t, 0x0081d1d5) != 0) {
        mask |= 0x5b7c0000u;
        if (GP4_GLOBAL(uint8_t, 0x0081d1e9) != 0) {
            rows |= 0x24800000u;
            count = 3;
        } else {
            mask |= 0x24800000u;
            count = GP4_GLOBAL(uint8_t, 0x0081d223);
        }
    } else {
        count = GP4_GLOBAL(uint8_t, 0x0081d1fa);
    }
    uint32_t rowBit = 0x20000000u;
    uint32_t maskBit = 0x50000000u;
    for (; count < 3; ++count) {
        mask |= maskBit;
        rows |= rowBit;
        rowBit >>= 3;
        maskBit >>= 3;
    }
    uint32_t high = 0;
    if (GP4_GLOBAL(uint32_t, 0x0081d318) <= 6) {
        mask |= 0xa000u;
        rows |= 0x4000u;
    }
    if (GP4_GLOBAL(uint32_t, 0x007ad898) == 2 || GP4_GLOBAL(uint32_t, 0x007ad898) == 3) {
        mask |= 2u;
    }
    const uint8_t dry = GP4_ARRAY(uint8_t, 0x0066d94c)[GP4_GLOBAL(uint32_t, 0x007c2f28)];
    if (dry == 0) {
        high |= 1u;
    } else if (dry == 1) {
        mask |= 0x80000000u;
    }
    mask |= rows;

    c.eax = mask;
    c.edx = high;
    c.esi = head;
    gp4::call_regs(0x0053e4e5, c);

    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0052a545, LastMinuteChanges_UpdateItemStatesLocal, "regs() -> (cf, pf, af, zf, sf, of); gfields={0x0081d1d4:u8[0..3], 0x0081d1d5:u8{=0,1}, 0x0081d1d6:u8{=0,1}, 0x0081d1e9:u8{=0,1}, 0x0081d1fa:u8[0..4], 0x0081d223:u8[0..4], 0x0081d318:u32[0..12], 0x007ad898:u32[0..5], 0x007c2f28:u32[0..21], 0x0066d94c*22/1:u8{=0,1,2}}")
