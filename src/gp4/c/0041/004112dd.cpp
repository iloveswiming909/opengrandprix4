#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004112dd
void __cdecl Car_ApplyControlSetSettings_ESI_EBX_Thunk(gp4::Regs* r) {
    gp4::call_regs(0x00410dd2, *r);
}
GP4_IMPL(0x004112dd, Car_ApplyControlSetSettings_ESI_EBX_Thunk, "regs(ebx:ptr[0x26]:bytes, esi:ptr[0x422]:bytes) -> (cf, pf, af, zf, sf, of); globals=layout=flag_007a97a0; cases=200")
