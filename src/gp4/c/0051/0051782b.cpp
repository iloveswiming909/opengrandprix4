#include <gp4/gp4.h>

// pushal wrapper over the 2-D overlay element draw gate 0x0051d25e: edi = [0x00874ee4], ebx = 0x15,
// ebp = 0x18, eax = 0, edx = 0, call, popal. Every register comes back as the caller had it; the
// flags the gate leaves are not read by the only caller (0x00517d80 compares [0x88ff45] next), so
// they are dead. The callers further up read registers that pass through here, so this is a register
// routine that leaves all of them alone.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051782b
void __cdecl HudIcon_DrawCarPenaltyWarningIcon(gp4::Regs*) {
    gp4::Regs c = {};
    c.edi = GP4_GLOBAL(uint32_t, 0x00874ee4);
    c.ebx = 0x15u;
    c.ebp = 0x18u;
    c.eax = 0u;
    c.edx = 0u;
    gp4::call_regs(0x0051d25e, c);
}
GP4_IMPL(0x0051782b, HudIcon_DrawCarPenaltyWarningIcon, "regs() -> (); globals=layout=gfx_0051d1df")
