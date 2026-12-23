#include <gp4/gp4.h>
#include <gp4/flags.h>

// The "Current Race Positions" screen shown while time is accelerated: rows = the race's row count,
// at most 10; loads the background (a removed stub), stops the team logo channel, switches the C++
// GUI screen, draws the old 2D positions with title 0x267, pumps messages and resets the copy
// rectangle list. edx is an input of the row-count routine. (after gp4-decomp's note, deoka31)
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00527a60
void __cdecl AccelTime_ShowRacePositionsScreen(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x00548e66, c);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0xa));
    if (c.eax > 10) {
        c.eax = 10;
    }
    GP4_GLOBAL(uint32_t, 0x008174a0) = c.eax;
    c.eax = 0x2d4;
    gp4::call_regs(0x00527f80, c);
    GP4_GLOBAL(uint8_t, 0x0082fd5e) = 0;
    gp4::call_regs(0x005284fc, c);
    GP4_GLOBAL(uint8_t, 0x0082fd5e) = 0xff;
    gp4::Regs s = c;
    gp4::call_regs(0x00500060, s);
    c.eflags = gp4::flags::merge(c.eflags, s.eflags);
    c.esi = 0x267;
    gp4::call_regs(0x00527b1e, c);
    gp4::call_regs(0x00549d12, c);
    gp4::call_regs(0x00549d81, c);
    r->eax = c.eax;
    r->eflags = c.eflags;
}
GP4_IMPL(0x00527a60, AccelTime_ShowRacePositionsScreen, "regs(edx:u32) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=drv_005117d3+tabs_0043ced2+script_0054d798+textout_0054d211+keys_0052848b+frames_008174f8+mode_007aafd3+flag_007ab020+cell_0053ae38+drv22_0052d402; gfields={0x00abc07c:u32{=0}, 0x008361e2:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x007c2a74*22/1:u8{=1,1,1,1,0,2}, 0x007ad894:u32[0..3], 0x00835b12:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x0083595e*11/4:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x008361ea:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x0083620a:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x00836fc2:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x00838236*4/4:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x008383ce*4/4:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x0083862e*4/4:ptr[64]:u8{=0,0x20,0x41,0x42}}")
