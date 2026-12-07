#include <gp4/gp4.h>
#include <gp4/flags.h>

// Stores the 8-byte value (arg0, arg1) at +0x8c and, when the flag byte arg2 is nonzero, also at +0x6c.
// Leaves eax = arg0, edx = arg1; flags are those of "test al, al" on the flag byte.
// FUNCTION: GP4 0x005d2390
void __cdecl FUN_005d2390(gp4::Regs* r, uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    auto* self = reinterpret_cast<uint8_t*>(r->ecx);
    const uint8_t flag = static_cast<uint8_t>(arg2);
    if (flag) {
        GP4_FIELD(uint32_t, self, 0x6c) = arg0;
        GP4_FIELD(uint32_t, self, 0x70) = arg1;
    }
    GP4_FIELD(uint32_t, self, 0x8c) = arg0;
    GP4_FIELD(uint32_t, self, 0x90) = arg1;
    r->eax = arg0;
    r->edx = arg1;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(flag));
}
GP4_IMPL(0x005d2390, FUN_005d2390, "regs(ecx:ptr[0x100]:bytes, eax:u32, edx:u32, arg0:u32, arg1:u32, arg2:u32{=0,1,0x100,0x2ff}) -> (eax, edx); pop=12")
