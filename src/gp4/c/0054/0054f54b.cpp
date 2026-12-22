#include <gp4/gp4.h>
#include <gp4/flags.h>

// push eax; push edi; call 0x0054f629; pop edi; pop eax; ret
// Runs the 0x0054f629 text-block builder (a pushal/popal routine that reads no register); eax and edi
// are restored by the pops, so only the flags of the callee's last flag writer are left.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054f54b
void __cdecl TrackMap_RebuildCornerHotspots_KeepEAX_EDI(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x0054f629, c);
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0054f54b, TrackMap_RebuildCornerHotspots_KeepEAX_EDI, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
