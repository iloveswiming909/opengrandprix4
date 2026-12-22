#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00418914
uint8_t* __cdecl SoundEvt_GetRecordTable_RetEAX() {
    return GP4_ARRAY(uint8_t, 0x0063decc);
}
GP4_IMPL(0x00418914, SoundEvt_GetRecordTable_RetEAX, "cdecl() -> u32")
