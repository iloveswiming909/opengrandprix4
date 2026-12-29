#include <gp4/gp4.h>

// Saves the cockpit angle, applies the graphics detail levels, then forwards the selected level
// to the two menu-control thunks. Written as a register routine: the thunks are cdecl wrappers
// whose leftover edx is what the caller of this function reads.
// FUNCTION: GP4 0x00501590
void __cdecl FUN_00501590(gp4::Regs* r) {
    GP4_GLOBAL(uint32_t, 0x00a66380) = GP4_GLOBAL(uint32_t, 0x007ad818);
    gp4::call_regs(0x004781b0, *r);

    uint32_t level = GP4_GLOBAL(uint32_t, 0x00a662dc) & 0xf;
    if (level == 9) {
        level = GP4_GLOBAL(uint32_t, 0x00a4a2a8);
    }

    const uint32_t rangeArgs[2] = {0x8c, level - 7};
    gp4::call_regs_cdecl(0x005b4b70, *r, rangeArgs);
    const uint32_t valueArgs[2] = {0x8c, level};
    gp4::call_regs_cdecl(0x005b4b90, *r, valueArgs);
}
GP4_IMPL(0x00501590, FUN_00501590, "regs() -> (edx); gfields={0x00ae673c:u32[0..4], 0x0066b9b0:i32[0..3], 0x0066bac0*5/0x200:u8[0x41..0x5a], 0x0066bac1*5/0x200:u8[0x20..0x7a], 0x0066bac2*5/0x200:u8[0x30..0x39], 0x0066bac3*5/0x200:u8{=0,0x20,0x41}, 0x0066bac4*5/0x200:u8{=0}, 0x00a4a2d0:i32, 0x00a709a8*15/4:i32, 0x0065f038*7/4:i32, 0x00a69538:i32, 0x009fa948*20/4:i32{0,1}, 0x009fa9e0*3/4:i32{0,1}, 0x008339ae:u8{=0,1,2}, 0x00a662bc*286/4:i32, 0x00a662b8:u32{=0,0,0,0,0,0,0,1}, 0x00a4a2e0*8/4:u32, 0x007ad824:u8{=0,1,2,3}, 0x007ad825:u8{=0,1,2,3}, 0x007ad826:u8{=0,1,2,3,4}, 0x007ad827:u8, 0x007ad828:u8{=0,1,2,3,255}, 0x007ad829:u8{=0,1,2,3,255}, 0x007ad82a:u8, 0x007ad82b:u8{=0,1,2,3}, 0x007ad82c:u8, 0x007ad82d:u8{=0,1,2,3}, 0x007ad82e:u8{=0,1,2,3,4,5}, 0x007ad818:u32, 0x00a662dc:i32{=9,7,8,0x19}, 0x00a4a2a8:i32[0..12], 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,2,3,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}; maxinsn=100000000; wall=3600")
