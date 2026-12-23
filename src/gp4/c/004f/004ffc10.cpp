#include <gp4/gp4.h>

// Calls 0x005b4af0 with id 0x2d5 and the negation of the byte argument. `sete al` leaves the upper bytes of the
// incoming eax in the pushed dword, and eax also reaches the callee, so eax is an input.
// FUNCTION: GP4 0x004ffc10
void __cdecl FUN_004ffc10(gp4::Regs* r, int32_t arg0) {
    const uint32_t flag = (r->eax & 0xffffff00u) | ((arg0 & 0xff) == 0 ? 1u : 0u);
    r->eax = flag;
    const uint32_t args[2] = {0x2d5u, flag};
    gp4::call_regs_cdecl(0x005b4af0, *r, args);
}
GP4_IMPL(0x004ffc10, FUN_004ffc10, "regs(eax:u32, arg0:i32{=0,1,0x100,0x41}) -> (); pop=4; gfields={0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,5,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
