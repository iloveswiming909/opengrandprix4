#include <gp4/gp4.h>

// Per frame, under the second view's context (slot 2, then back to slot 1): while the focus car is
// the cockpit car and has bits 0x40 and 0x20 of car+0x7b set, draws the HUD timing list and blocks
// new HUD messages; clears the pit stop clock once its hold time has passed. pushal/popal keep
// every register. (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x005141fd
void __cdecl Hud_UpdateTimingListAndPitClockPerFrame(gp4::Regs* r) {
    gp4::Regs c = *r;
    if (GP4_GLOBAL(uint32_t, 0x00a53ad0) != 0) {
        c.eax = 2;
        gp4::call_regs(0x0051006c, c);
    }
    GP4_GLOBAL(uint8_t, 0x0066d8a1) = 0;
    if (GP4_GLOBAL(uint8_t, 0x0066d7a4) == 0) {
        const uint32_t car = GP4_GLOBAL(uint32_t, 0x00679d30);
        c.esi = car;
        if (car == GP4_GLOBAL(uint32_t, 0x00679d2c)) {
            const uint8_t* record = (const uint8_t*)(uintptr_t)car;
            if ((record[0x7b] & 0x40) != 0 && (record[0x7b] & 0x20) != 0) {
                GP4_GLOBAL(uint8_t, 0x0088fd9d) = 1;
                gp4::call_regs(0x004829f0, c);
                GP4_GLOBAL(uint8_t, 0x00852d70) = 0;
                GP4_GLOBAL(uint8_t, 0x0088fd9d) = 0x80;
                GP4_GLOBAL(uint8_t, 0x0066d8a1) = 0x80;
            }
        }
        if (GP4_GLOBAL(int32_t, 0x0066d854) != 0 && GP4_GLOBAL(uint32_t, 0x0066d848) != 0 &&
            (int32_t)(GP4_GLOBAL(uint32_t, 0x0066d814) - GP4_GLOBAL(uint32_t, 0x0066d848)) >= 0) {
            GP4_GLOBAL(int32_t, 0x0066d854) = 0;
            GP4_GLOBAL(uint32_t, 0x0066d848) = 0;
        }
    }
    if (GP4_GLOBAL(uint32_t, 0x00a53ad0) != 0) {
        c.eax = 1;
        gp4::call_regs(0x0051006c, c);
    }
}
GP4_IMPL(0x005141fd, Hud_UpdateTimingListAndPitClockPerFrame, "regs(eax:u32) -> (); gfields={0x007ad894:u32{=0}, 0x00838236*8:u32{=0x0064503c}, 0x00838346*8:u32{=0x0064503c},0x00a6e21c:u8{=0,0,1}, 0x0066fd6c:u32{=6,10,22}, 0x00a53ad0:u32{=0,1},0x00853efc*3:u32{0x008943a0,0x00894500,0}, 0x00853f14*3:u32{=0x008943a0,0x00894500}, 0x00854013*3:u8{=0,0,1}, 0x007c2e6c:u8{=0,0,1},0x0066d7a4:u8{=0,0,1}, 0x00679d30:u32{=0x008943a0,0x00894500}, 0x00679d2c:u32{=0x008943a0,0x00894500}, 0x0089441b:u8{0x60,0x40,0x20}, 0x0089457b:u8{0x60,0x40,0x20}, 0x0066d854:u32{=0,1,5}, 0x0066d848:u32{=0,100,200}, 0x0066d814:u32{=0,100,200,300}}")
