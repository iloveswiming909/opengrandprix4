#include <gp4/gp4.h>

// Menu opcode 59h: clears the item lock mask, sets title 0x6fc and runs the free track-choice menu.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054f0fc
void __cdecl TrackSelect_RunFreeTrackChoice_Op59(gp4::Regs* r) {
    r->eax = 0u;
    r->esi = 0x008429b0u;
    GP4_FIELD(uint8_t, r->esi, 0xd) = 1u;
    gp4::call_regs(0x0053e4db, *r);
    r->eax = 0x6fcu;
    GP4_FIELD(uint32_t, r->esi, 0x14) = r->eax;
    gp4::call_regs(0x0054f1a1, *r);
}
GP4_IMPL(0x0054f0fc, TrackSelect_RunFreeTrackChoice_Op59, "regs() -> (eax, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; model=0x53c8af+0x53d350+0x54faff+0x54fb87")
