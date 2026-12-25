#include <gp4/gp4.h>

// Stores the byte argument as a boolean at 0x0066a66c and passes it with id 0x228 to 0x005b4af0. `setne al`
// leaves the upper bytes of the incoming eax in the pushed dword, and eax also reaches the callee, so eax is an input.
// FUNCTION: GP4 0x00503530
void __cdecl FUN_00503530(gp4::Regs* r, int32_t arg0) {
    const uint32_t flag = (r->eax & 0xffffff00u) | ((arg0 & 0xff) != 0 ? 1u : 0u);
    GP4_GLOBAL(uint8_t, 0x0066a66c) = static_cast<uint8_t>(flag);
    r->eax = flag;
    const uint32_t args[2] = {0x228u, flag};
    gp4::call_regs_cdecl(0x005b4af0, *r, args);
}
GP4_IMPL(0x00503530, FUN_00503530, "regs(eax:u32, arg0:i32{=0,1,0x100,0x41,0xffffffff}) -> (); pop=4; gfields={0x0066a66c:u8, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,5,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
