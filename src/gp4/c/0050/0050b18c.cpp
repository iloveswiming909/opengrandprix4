#include <gp4/gp4.h>

// Computes the yaw and pitch bytes of the object-space sun vector at 0x009e1648 and stores them as words:
// 0x00876fac = pitch * 256, 0x00876fae = 0x8000 - yaw * 256 (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0050b18c
void __cdecl Light_Dead_ObjSunAnglesToWords() {
    gp4::Regs r = {};
    r.edx = 0x009e1648u;
    gp4::call_regs(0x0050aa00, r);
    GP4_GLOBAL(uint16_t, 0x00876fac) = static_cast<uint16_t>(r.eax & 0xff00u);
    GP4_GLOBAL(uint16_t, 0x00876fae) = static_cast<uint16_t>(0x8000u - ((r.eax & 0xffu) << 8));
}
GP4_IMPL(0x0050b18c, Light_Dead_ObjSunAnglesToWords, "cdecl() -> void; globals=fuzz:i32")
