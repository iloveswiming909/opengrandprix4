#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050c0fb
void __cdecl TyreMarkList_LoadOrClearOnTrackChange(gp4::Regs* r) {
    // Reloads the track marks when the track index changed; on load failure (carry) clears the
    // per-car mark pairs and the 80000-byte block. All registers are preserved (pushal/popal).
    uint32_t track = GP4_GLOBAL(uint32_t, 0x007ad894);
    if (track == GP4_GLOBAL(uint32_t, 0x009e8571)) return;
    GP4_GLOBAL(uint32_t, 0x009e8571) = track;
    gp4::Regs c = *r;
    gp4::call_regs(0x0050c05d, c);
    if (!(c.eflags & 1u)) return;
    uint8_t* rec = &GP4_GLOBAL(uint8_t, 0x008943a0);
    do {
        uint8_t* e = &GP4_GLOBAL(uint8_t, 0x00675a82) + *(uint16_t*)(rec + 0x7a) * 10u;
        *(uint16_t*)(e + 6) = 0;
        *(uint16_t*)(e + 8) = 0;
        rec += 0x160;
    } while (rec < (uint8_t*)GP4_GLOBAL(uint32_t, 0x00866ecc));
    rec = (uint8_t*)GP4_GLOBAL(uint32_t, 0x00891500);
    do {
        uint8_t* e = &GP4_GLOBAL(uint8_t, 0x00675a82) + *(uint16_t*)(rec + 0x7a) * 10u;
        *(uint16_t*)(e + 6) = 0;
        *(uint16_t*)(e + 8) = 0;
        rec += 0x160;
    } while (rec < (uint8_t*)GP4_GLOBAL(uint32_t, 0x00866ef8));
    GP4_GLOBAL(uint32_t, 0x0066d8d0) = 1;
    uint8_t* p = &GP4_GLOBAL(uint8_t, 0x00679d3c);
    for (uint32_t n = 0x0068d5bc - 0x00679d3c; n != 0; n--) *p++ = 0;
}
GP4_IMPL(0x0050c0fb, TyreMarkList_LoadOrClearOnTrackChange, "regs() -> (); globals=fuzz:i32; wall=900; maxinsn=40000000; gfields={0x00866ecc:u32{=0x008943a0,0x00894500,0x00894660}, 0x00891500:u32{=0x008943a0,0x00894500}, 0x00866ef8:u32{=0x008943a0,0x00894500,0x00894660}}")
