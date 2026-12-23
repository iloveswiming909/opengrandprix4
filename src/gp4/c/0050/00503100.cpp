#include <gp4/gp4.h>

// Passes the value of the current resolution mode (14-dword table records) to the two slider
// setters: as an integer for 0xf7, as a float for 0x201.
// FUNCTION: GP4 0x00503100
void __cdecl FUN_00503100() {
    const int32_t value = GP4_ARRAY(int32_t, 0x007ad688)[GP4_GLOBAL(int32_t, 0x007ad87c) * 14];
    gp4::Regs r = {};
    r.eax = static_cast<uint32_t>(value);
    const uint32_t first[2] = {0xf7, static_cast<uint32_t>(value)};
    gp4::call_regs_cdecl(0x005b4b30, r, first);
    const float scaled = static_cast<float>(value);
    const uint32_t second[2] = {0x201, *reinterpret_cast<const uint32_t*>(&scaled)};
    gp4::call_regs_cdecl(0x005b4b10, r, second);
}
GP4_IMPL(0x00503100, FUN_00503100, "cdecl() -> void; gfields={0x007ad87c:u32{=0,1,2,3}, 0x007ad688*56/4:i32[1..0x38], 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,2,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
