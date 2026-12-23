#include <gp4/gp4.h>
#include <gp4/flags.h>

// Unreferenced older form of the middle row slot mapping. eax = bank pointer for the slot in the low five bits
// of eax; edx = a row offset taken from the view direction or from a bias at 0x009658f8.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050bf2d
void __cdecl TyreMarks_Dead_MidRowSlotToBankPtrOld_EAX(gp4::Regs* r) {
    const uint32_t slot = r->eax & 0x1fu;
    const uint32_t high = slot >> 3;
    r->eax = (((high >> 1) << 13) + ((high & 1u) << 7)) + GP4_GLOBAL(uint32_t, 0x0073d254);
    uint32_t row = slot;
    if (GP4_GLOBAL(int16_t, 0x00875e92) < 0) {
        row += 1;
    } else {
        row += GP4_GLOBAL(uint32_t, 0x009658f8);
    }
    const uint32_t before = ((0u - row) << 2) & 0x1fu;
    const uint32_t result = before << 8;
    r->edx = result;
    // flags of the final shl edx, 8 (CF, OF, AF are zero for a value below 32)
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(result));
}
GP4_IMPL(0x0050bf2d, TyreMarks_Dead_MidRowSlotToBankPtrOld_EAX, "regs(eax:u32) -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x00875e92:u16{0,1,0x8000,0xffff}}")
