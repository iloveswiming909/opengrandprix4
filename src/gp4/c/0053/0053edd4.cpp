#include <gp4/gp4.h>

// `call 0x00509d80 ; ret`: tail wrapper around the compiled routine 0x00509d80 (polls the input device
// object reached through the session pointer [0x00b1d3d8]; returns 0 when it has none). Its only caller
// (0x0053ed4f) goes on to call 0x0054fb87 without reading the flags the callee leaves (its last flag
// writer is the compiled `add esp, 0x158`), so the eax result is what matters.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Callers can read edx after the call, so the callee gets the incoming edx and its result is passed on.
// FUNCTION: GP4 0x0053edd4
void __cdecl Sound_RunAutoConfigure_AsmWrapper(gp4::Regs* r) {
    gp4::Regs c = {};
    c.edx = r->edx;
    gp4::call_regs(0x00509d80, c);
    r->eax = c.eax;
    r->edx = c.edx;
}
GP4_IMPL(0x0053edd4, Sound_RunAutoConfigure_AsmWrapper, "regs(edx:u32) -> (eax, edx); globals=layout=sess_00b1d3d8")
