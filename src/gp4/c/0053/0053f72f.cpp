#include <gp4/gp4.h>
#include <gp4/flags.h>

// Resets the byte state 0x007ab020 to 0 when it is 5. The flags are those of `cmp byte [0x7ab020], 5`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053f72f
void __cdecl Net_ClearEndedSessionState(gp4::Regs* r) {
    const uint8_t value = GP4_GLOBAL(uint8_t, 0x007ab020);
    if (value == 5u) {
        GP4_GLOBAL(uint8_t, 0x007ab020) = 0u;
    }
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(value, 5u));
}
GP4_IMPL(0x0053f72f, Net_ClearEndedSessionState, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
