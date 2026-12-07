#include <gp4/gp4.h>
#include <gp4/flags.h>

// Replaces ecx with the pointer at +0xc of the object; when it is non-null calls 0x005d1fe0 on it with the
// stack argument (callee pops it). With a null pointer returns leaving eax untouched.
// FUNCTION: GP4 0x005c09f0
void __cdecl FUN_005c09f0(gp4::Regs* r, int32_t arg0) {
    const uint8_t* self = reinterpret_cast<const uint8_t*>(r->ecx);
    r->ecx = *reinterpret_cast<const uint32_t*>(self + 0xc);
    if (r->ecx == 0) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->ecx));
        return;
    }
    const uint32_t args[1] = {static_cast<uint32_t>(arg0)};
    r->eax = static_cast<uint32_t>(arg0);
    gp4::call_regs_stdcall(0x005d1fe0, *r, args);
}
GP4_IMPL(0x005c09f0, FUN_005c09f0, "regs(ecx:ptr[0x40]:{0xc:nptr[0x40]:{0xc:nptr[0x20]:{0:u32{=1}, 8:u32{=0}}}}, eax:u32, edx:u32, arg0:i32{=2,3}) -> (eax, ecx, edx); pop=4")
