#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051ae01
// Tail wrapper: `call 0x004080eb ; ret` (answers in CF from the record at esi).
void __cdecl AudioBridge_IsCarInPitArea_ESI_CF(gp4::Regs* r) {
    gp4::call_regs(0x004080eb, *r);
}
GP4_IMPL(0x0051ae01, AudioBridge_IsCarInPitArea_ESI_CF, "regs(esi:ptr[0x1d6]:bytes) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=sign_00868582")
