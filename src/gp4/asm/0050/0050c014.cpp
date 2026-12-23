#include <gp4/gp4.h>
#include <gp4/flags.h>

// From a row code in eax: eax = the near bank pointer, edx = (-(row + bias) & 7) << 13 with row = eax & 7
// and bias 1 when the word at 0x00875e92 is negative, else the dword at 0x009658f8. Flags are those of
// the final shift. No known caller.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050c014
void __cdecl TyreMarks_Dead_NearRowSlotToBankPtrOld_EAX(gp4::Regs* r) {
    const uint32_t code = r->eax & 7u;
    const uint32_t base = GP4_GLOBAL(uint32_t, 0x0073d258);
    uint32_t row = code;
    if (GP4_GLOBAL(int16_t, 0x00875e92) < 0) {
        row += 1;
    } else {
        row += GP4_GLOBAL(uint32_t, 0x009658f8);
    }
    const uint32_t offset = (((0u - row) & 7u) << 5 & 0xffu) << 8;
    r->eax = ((code >> 3) << 16) + base;
    r->edx = offset;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(offset));
}
GP4_IMPL(0x0050c014, TyreMarks_Dead_NearRowSlotToBankPtrOld_EAX, "regs(eax:u32) -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")
