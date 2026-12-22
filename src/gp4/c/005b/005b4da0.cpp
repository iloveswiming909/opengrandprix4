#include <gp4/gp4.h>

// When the object pointer at 0x00b2dd0c is set, forwards both arguments to 0x005b79d0 (thiscall on that
// object), except for a handful of ids that are ignored. Callers read the leftover eax/ecx/edx.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005b4da0
void __cdecl GP2001Menu_SetControlEnabled(gp4::Regs* r, int32_t id, int32_t value) {
    gp4::Regs c = *r;
    c.ecx = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    if (c.ecx != 0) {
        c.eax = (uint32_t)id;
        if (id != 0x7aa && id != 0x13df && id != 0x13e3 && id != 0xec6 && id != 0xd79 && id != 0x12e2) {
            c.edx = (uint32_t)value;
            const uint32_t args[2] = {(uint32_t)id, (uint32_t)value};
            gp4::call_regs_stdcall(0x005b79d0, c, args);
        }
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x005b4da0, GP2001Menu_SetControlEnabled, "regs(eax:u32, ecx:u32, edx:u32, arg0:i32{=0,1,2,0x7aa,0x13df,0x13e3,0xec6,0xd79,0x12e2,0x100}, arg1:i32) -> (eax, ecx, edx); pop=0; gfields={0x00b2dd0c:nptr[0x2800]:bytes, 0x00b3d52c*8/4:nptr[0x100]:{0:ptr[0x100]:{0x78:u32{=0x005ab250}}}}")
