#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00510b48
// Sets flag 0x02 in byte +0x70 of entry `index` of the 0x160-byte record table at 0x8943a0.
void __stdcall TrackSeg_MarkCovered_ByIndex_Stdcall(int index) {
    uint8_t* rec = GP4_ARRAY(uint8_t, 0x008943a0) + index * 0x160;
    rec[0x70] |= 0x02;
}
GP4_IMPL(0x00510b48, TrackSeg_MarkCovered_ByIndex_Stdcall, "stdcall(i32[0..21]) -> void; globals=layout=segflag_00510b48")
// shape fix retest
