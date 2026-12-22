#include <gp4/gp4.h>
#include <gp4/flags.h>

// Sets the target value [0x00852da8] to 6000 when the byte flag [0x007c2e82] is set, else 15000, and runs
// 0x005210d0 (which scans the table rows for the one closest to it). The flags of `test byte [0x7c2e82],
// 0xff` flow into the callee.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052109b
void __cdecl ReplaySnap_JumpTo15sBeforeLive_CF(gp4::Regs* r) {
    const uint32_t flag = GP4_GLOBAL(uint8_t, 0x007c2e82);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(flag));
    GP4_GLOBAL(uint32_t, 0x00852da8) = flag != 0u ? 6000u : 15000u;
    gp4::call_regs(0x005210d0, *r);
}
GP4_IMPL(0x0052109b, ReplaySnap_JumpTo15sBeforeLive_CF, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=rows_00520584; gfields={0x007c2e82:u8{=0,1}}")
