#include <gp4/gp4.h>

// Stub: ignores its channel argument and reports true in al; the upper bits of eax are left as
// the caller had them (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0050a090
void __cdecl SoundCpp_IsChannelPlaying_StubRet1(gp4::Regs* r, int32_t /*channel*/) {
    r->eax = (r->eax & 0xffffff00u) | 1u;
}
GP4_IMPL(0x0050a090, SoundCpp_IsChannelPlaying_StubRet1, "regs(eax:u32, arg0:i32) -> (eax, ecx); pop=4")
