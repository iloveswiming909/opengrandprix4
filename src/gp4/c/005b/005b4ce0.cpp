#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the object pointer at 0x00b2dd0c is set, forwards the argument to 0x005b78d0 with ecx = that object;
// returns 0 otherwise. Callers read eax and ecx afterwards: ecx is the pointer (null) or what the callee leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005b4ce0
void __cdecl GP2001Menu_GetControlType(gp4::Regs* r, int32_t arg0) {
    void* object = GP4_GLOBAL(void*, 0x00b2dd0c);
    r->ecx = (uint32_t)(uintptr_t)object;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->ecx));
    if (object == nullptr) {
        r->eax = 0;
        return;
    }
    gp4::Regs c = *r;
    c.eax = (uint32_t)arg0;
    const uint32_t args[1] = {(uint32_t)arg0};
    gp4::call_regs_stdcall(0x005b78d0, c, args);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x005b4ce0, GP2001Menu_GetControlType, "regs(eax:u32, arg0:i32[0..3]) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0; gfields={0x00b2dd0c:nptr[0x2800]:bytes}")
