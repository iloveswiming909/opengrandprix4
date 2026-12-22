#include <gp4/gp4.h>
#include <gp4/flags.h>

// Per-frame refresh of the player-car overlay state: when the player record (0x0066d820) has
// flag 0x40 at +0x7b and 0x004081e6 reports CF set, 0x0052224b runs; otherwise the
// two flag bytes are cleared. 0x004415dd runs when 0x0052224b raised the byte 0x008914e4.
// esi (the player record) and the scratch registers flow through to the caller.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00522387
void __cdecl PitLcd_UpdatePerFrame_PlayerCar(gp4::Regs* r) {
    gp4::Regs c = *r;
    GP4_GLOBAL(uint8_t, 0x007a90fc) = 0;
    GP4_GLOBAL(uint8_t, 0x008914e4) = 0;
    uint8_t* player = GP4_GLOBAL(uint8_t*, 0x0066d820);
    c.esi = reinterpret_cast<uint32_t>(player);
    bool run = false;
    if (player != nullptr && (player[0x7b] & 0x40) != 0) {
        gp4::call_regs(0x004081e6, c);
        run = (c.eflags & gp4::flags::CF) != 0u;
    }
    if (run) {
        if (static_cast<int8_t>(GP4_GLOBAL(uint8_t, 0x007c2ea9)) >= 0) {
            GP4_GLOBAL(uint8_t, 0x007a90fc) = 0xff;
            int v = (player[0x7c] - 1) & 0x3f;
            if (v > 0x15) v = 0x15;
            GP4_GLOBAL(uint32_t, 0x007c2f28) = static_cast<uint32_t>(v);
        }
        gp4::call_regs(0x0052224b, c);
    } else {
        GP4_GLOBAL(uint8_t, 0x00852d6a) = 0;
        GP4_GLOBAL(uint8_t, 0x007a93bd) = 0;
    }
    if (GP4_GLOBAL(uint8_t, 0x008914e4) != 0) {
        gp4::call_regs(0x004415dd, c);
        GP4_GLOBAL(uint8_t, 0x008914e4) = 0;
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
}
GP4_IMPL(0x00522387, PitLcd_UpdatePerFrame_PlayerCar, "regs() -> (ecx, edx, esi); globals=fuzz:i32+layout=clock_0066d814+carbg_0066fef0+state_004059ef+car_0052197e+links_00521d6f; gfields={0x0066d820:nptr[0x267]:{0x6f:u8{=0,1,0x10,0x11}, 0x7b:u8{=0x40,0x41,0x7f,0xc0,0}, 0x7c:u8{=1,2,0x30,0x16}, 0xe4:u8{=3,3,3,0}, 0x25f:u8{=0,0,8}}, 0x007c2ea9:u8{=0,1,0x80,0xff}, 0x00852d99:u8{=0,0,1}, 0x0066d8e6:u8{=0,1}, 0x0066d8e4:u8{=0,1,0xff}, 0x0066d8e0:u32[0..5], 0x00893cf8:u8{=0,0xff}}")
