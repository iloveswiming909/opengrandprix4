#include <gp4/gp4.h>

// Menu opcode 7Eh: the sound auto-configure prompt (after gp4-decomp's note, deoka31).
// The spec pins the audio receiver's state word to 0, so the callee takes its no-prompt path.
// FUNCTION: GP4 0x00533771
void __cdecl Menu_Op7E_SoundAutoConfigPrompt(gp4::Regs* r) {
    gp4::Regs call = *r;
    call.st_in = 0;
    call.st_out = 0;
    gp4::call_regs(0x0053ed83, call);
    *r = call;
}
GP4_IMPL(0x00533771, Menu_Op7E_SoundAutoConfigPrompt, "regs() -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x00b1d3d8:ptr[0x10]:{4:ptr[0x240]:{0x238:u32{=0}}}}")
