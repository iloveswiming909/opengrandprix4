#include <gp4/gp4.h>
#include <gp4/flags.h>

// Two-PC game: CF = 0 skips the rest of the frame (only clears the particles and pumps messages) while
// in qualifying the focus car waits in its pit box with the lollipop down and nothing forces a redraw.
// CF = 1: go on, clearing the forced-redraw byte (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x005234b7
void __cdecl View_LinkQualiPitWaitSkipsFrame_CF(gp4::Regs* r) {
    if ((GP4_GLOBAL(uint8_t, 0x007c2ea9) & 0x40u) != 0u) {
        const uint8_t* car = reinterpret_cast<const uint8_t*>(GP4_GLOBAL(uint32_t, 0x00679d30));
        r->esi = reinterpret_cast<uint32_t>(car);
        if (car != nullptr &&(car[0x7a] & 0x80u) == 0u && (car[0x7b] & 0x40u) != 0u) {
            gp4::Regs c = *r;
            c.st_in = 0;
            c.st_out = 0;
            c.esi = reinterpret_cast<uint32_t>(car);
            gp4::call_regs(0x004081e6, c);
            if ((c.eflags & gp4::flags::CF) != 0u && (car[0x7b] & 0x20u) != 0u) {
                gp4::call_regs(0x004081fc, c);
                if ((c.eflags & gp4::flags::CF) == 0u && GP4_GLOBAL(uint8_t, 0x00852d94) == 0u &&
                    GP4_GLOBAL(uint8_t, 0x0066d8a1) != 0u &&
                    GP4_GLOBAL(uint16_t, 0x0066d886) == GP4_GLOBAL(uint16_t, 0x0088f6be) &&
                    GP4_GLOBAL(uint8_t, 0x006f3b7c) != 0xffu && GP4_GLOBAL(uint8_t, 0x006f3b7a) != 0xffu) {
                    gp4::call_regs(0x00553941, c);
                    if (GP4_GLOBAL(uint8_t, 0x007ad869) != 0u) {
                        gp4::call_regs(0x004a60b0, c);
                    }
                    r->ecx = c.ecx;
                    r->edx = c.edx;
                    r->eflags &= ~gp4::flags::CF;
                    return;
                }
            }
        }
    }
    GP4_GLOBAL(uint8_t, 0x006f3b7c) = 0;
    r->eflags |= gp4::flags::CF;
}
GP4_IMPL(0x005234b7, View_LinkQualiPitWaitSkipsFrame_CF, "regs() -> (ecx, edx, esi, cf); globals=fuzz:i32; gfields={0x007c2ea9:u8{=0,0x40,0x40,0x40}, 0x00679d30:nptr[0x400]:{0x7a:u8{=0,0,0,0x80}, 0x7b:u8{=0x60,0x60,0x60,0x40,0x20}, 0xe4:u8{=3,3,3,4,0}, 0x25f:u8{=0,0,0,8}}, 0x00852d94:u8{=0,0,0,1}, 0x0066d8a1:u8{=1,1,1,0}, 0x0066d886:u16{=5,5,5,6}, 0x0088f6be:u16{=5}, 0x006f3b7c:u8{=0,0,0,0xff}, 0x006f3b7a:u8{=0,0,0,0xff}, 0x007ad869:u8{=0,1}}")
