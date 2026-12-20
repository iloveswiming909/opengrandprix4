#include <gp4/gp4.h>

// For an index below 6 whose entry in the table at 0x00b4716c is non-null, runs 0x005cd650 on this with that entry
// and then 0x005cd6f0 on this with the entry of the table at 0x00b3d314. eax and edx are what the last callee
// leaves (or the table value / the caller's registers when nothing runs).
// FUNCTION: GP4 0x005c25a0
void __cdecl FUN_005c25a0(gp4::Regs* r, int32_t arg0) {
    if (arg0 < 6) {
        r->eax = GP4_ARRAY(uint32_t, 0x00b4716c)[arg0];
        if (r->eax != 0) {
            const uint32_t self = r->ecx;
            const uint32_t first[1] = {r->eax};
            gp4::call_regs_stdcall(0x005cd650, *r, first);
            r->eax = GP4_ARRAY(uint32_t, 0x00b3d314)[arg0];
            r->ecx = self;
            const uint32_t second[1] = {r->eax};
            gp4::call_regs_stdcall(0x005cd6f0, *r, second);
        }
    }
}
GP4_IMPL(0x005c25a0, FUN_005c25a0, "regs(ecx:ptr[0x100]:bytes, eax:u32, edx:u32, arg0:i32{=1,2,3,5,6,-1}) -> (eax, edx); pop=4; globals=fuzz:i32; gfields={0x00b4716c*6/4:nptr[0x100]:bytes, 0x00b3d314*6/4:nptr[0x100]:bytes}")
