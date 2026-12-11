#include <gp4/gp4.h>

// Points the dword at +4 to the bytes at +8 (self-relative pointer init). Returns this in eax and leaves
// ecx = this + 8, which the caller reads.
// FUNCTION: GP4 0x005b94d0
void __cdecl FUN_005b94d0(gp4::Regs* r) {
    uint32_t self = r->ecx;
    GP4_FIELD(uint32_t, reinterpret_cast<void*>(self), 4) = self + 8;
    r->eax = self;
    r->ecx = self + 8;
}
GP4_IMPL(0x005b94d0, FUN_005b94d0, "regs(ecx:ptr[0x40]:bytes) -> (eax, ecx)")
