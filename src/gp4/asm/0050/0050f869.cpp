#include <gp4/gp4.h>

// Renderer pointer relocation: ebx inside the window [0x00866f04, 0x00866f00) is rebased (into the
// block at 0x00866ef8 below 0x00866f10, else into the block at 0x00891500); outside it ebx is
// replaced by the dword at ebx+0x44.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050f869
void __cdecl PitLane_MapMainSegToVirtualPitPos_EBX(gp4::Regs* r) {
    uint32_t ebx = r->ebx;
    const uint32_t high = GP4_GLOBAL(uint32_t, 0x00866f00);
    const uint32_t low = GP4_GLOBAL(uint32_t, 0x00866f04);
    if (ebx >= high || ebx < low) {
        ebx = *reinterpret_cast<uint32_t*>(ebx + 0x44);
    } else if (ebx < GP4_GLOBAL(uint32_t, 0x00866f10)) {
        ebx = ebx - GP4_GLOBAL(uint32_t, 0x00866f04) + GP4_GLOBAL(uint32_t, 0x00866ef8);
    } else {
        ebx = ebx - GP4_GLOBAL(uint32_t, 0x00866f00) + GP4_GLOBAL(uint32_t, 0x00891500);
    }
    r->ebx = ebx;
}
GP4_IMPL(0x0050f869, PitLane_MapMainSegToVirtualPitPos_EBX, "regs(ebx:u32{=0xa80050,0xa80100,0xa80150,0xa80200,0xa80250,0xa80300,0xa80350}) -> (ebx); gfields={0x00866f04:u32{=0xa80100}, 0x00866f10:u32{=0xa80200}, 0x00866f00:u32{=0xa80300}, 0x00a80000*4096/1:u8}")
