#include <gp4/gp4.h>

// `call 0x00518538 ; ret`: tail wrapper. The callee loads eax = [0x0088f6cc] (the current sample) and
// releases its channel through the pushal/popal routine 0x00518816; eax is saved and restored, so
// every register comes back unchanged and the flags are the callee's (clc / stc plus the flags of
// its last compare).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051f271
void __cdecl Sound_Thunk518538(gp4::Regs* r) {
    gp4::call_regs(0x00518538, *r);
}
GP4_IMPL(0x0051f271, Sound_Thunk518538, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=full_00518b09+chan_005188f5+chan_00518654+snd_00518758")
