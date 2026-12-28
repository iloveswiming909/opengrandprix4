#include <gp4/gp4.h>

// When the object pointer at 0x00b2dd0c is set, returns the answer of 0x005b7980 for `index` (the dword
// at +4 of the object with that index, or 0); 0 when it is not set.
// Callers can read more than eax after the call, so the outputs are the registers the original leaves.
// FUNCTION: GP4 0x005b4d60
void __cdecl FUN_005b4d60(gp4::Regs* r, int32_t index) {
    r->ecx = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    if (r->ecx == 0) {
        r->eax = 0;
        return;
    }
    r->eax = static_cast<uint32_t>(index);
    const uint32_t args[1] = {static_cast<uint32_t>(index)};
    gp4::call_regs_stdcall(0x005b7980, *r, args);
}
GP4_IMPL(0x005b4d60, FUN_005b4d60, "regs(edx:u32, arg0:i32[0..7]) -> (eax, ecx, edx); globals=fuzz:i32; gfields={0x00b2dd0c:nptr[0x2800]:bytes, 0x00b471c4:ptr[0x100]:{0x10*8/4:nptr[0x40]:bytes}}")
