#include <gp4/gp4.h>

// Re-sends the stored byte at 0x00abc0fc and the flag at 0x00828168 (as 0/1) through FUN_005b4df0 when
// the dword at 0x00abc07c is set.
// Both arguments are bytes pushed as whole dwords: their upper 24 bits are those of ecx on entry. A caller
// can read edx after the call (0x005b4df0 loads the first argument into it), so ecx is a declared input.
// FUNCTION: GP4 0x005036b0
void __cdecl FUN_005036b0(gp4::Regs* r) {
    if (GP4_GLOBAL(uint32_t, 0x00abc07c) != 0) {
        const uint32_t upper = r->ecx & 0xffffff00u;
        const uint32_t flag = GP4_GLOBAL(uint8_t, 0x00828168) != 0 ? 1u : 0u;
        const uint32_t args[2] = {upper | GP4_GLOBAL(uint8_t, 0x00abc0fc), upper | flag};
        gp4::Regs c = *r;
        gp4::call_regs_cdecl(0x005b4df0, c, args);
        r->edx = c.edx;
    }
}
GP4_IMPL(0x005036b0, FUN_005036b0, "regs(ecx:u32, edx:u32) -> (edx); gfields={0x00abc07c:u32{=0,1}, 0x00abc0fc:u8, 0x00828168:u8{=0,1,2}, 0x00b2dd0c:nptr[0x2800]:bytes}")
