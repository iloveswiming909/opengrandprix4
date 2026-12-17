#include <gp4/gp4.h>

// When the dword at +0x11c is set, stores the negated float into +0x114 (selector zero) or +0x110,
// and if the flag byte is set copies +0x110/+0x114 to +0x108/+0x10c. The original leaves eax = the
// object's +0x11c (0) when unset, else the selector with al replaced by the flag byte (or +0x110
// after the copy); edx = +0x114 only after the copy.
// FUNCTION: GP4 0x005d86b0
void __cdecl FUN_005d86b0(gp4::Regs* r, uint32_t selector, uint32_t value, uint32_t flag) {
    uint8_t* self = (uint8_t*)r->ecx;
    if (GP4_FIELD(uint32_t, self, 0x11c) == 0) {
        r->eax = 0;
        return;
    }
    uint32_t negated = value ^ 0x80000000u;
    if (selector == 0) {
        GP4_FIELD(uint32_t, self, 0x114) = negated;
    } else {
        GP4_FIELD(uint32_t, self, 0x110) = negated;
    }
    r->eax = (selector & 0xffffff00u) | (flag & 0xffu);
    if ((flag & 0xffu) != 0) {
        uint32_t a = GP4_FIELD(uint32_t, self, 0x110);
        uint32_t b = GP4_FIELD(uint32_t, self, 0x114);
        GP4_FIELD(uint32_t, self, 0x108) = a;
        GP4_FIELD(uint32_t, self, 0x10c) = b;
        r->eax = a;
        r->edx = b;
    }
}
GP4_IMPL(0x005d86b0, FUN_005d86b0, "regs(ecx:ptr[0x120]:{0x11c:u32{=0,1}}, edx:u32, arg0:u32{=0,1}, arg1:f32[-10..10], arg2:u32{=0,1,0x100}) -> (eax, edx); pop=12")
