#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00433fe6
uint32_t* __cdecl CoreCarEvt_GetRecordArrayPtr() {
    return GP4_ARRAY(uint32_t, 0x0062ffac);
}
GP4_IMPL(0x00433fe6, CoreCarEvt_GetRecordArrayPtr, "cdecl() -> u32")
