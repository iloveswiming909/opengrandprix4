#include <gp4/gp4.h>

// First menu opcode on the way to a race: axis mask, link-cable exchange, menu resets, memory mode.
// FUNCTION: GP4 0x00531fd8
void __cdecl Menu_Op03_LeaveMenusPrepareRace(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x0052be64, c);
    GP4_GLOBAL(uint32_t, 0x007a93c8) = c.edx;
    gp4::call_regs(0x0054aff0, c);
    gp4::call_regs(0x0054b721, c);
    gp4::call_regs(0x0054ba7a, c);
    gp4::call_regs(0x005ae9a0, c);
    gp4::call_regs(0x005ae990, c);
    gp4::call_regs(0x0054faf7, c);
    gp4::call_regs(0x0053872f, c);
    gp4::call_regs(0x00528114, c);
    c.eax = 0xffffffffu;
    gp4::call_regs(0x0053e626, c);
    GP4_GLOBAL(uint8_t, 0x00824648) = 0;
    gp4::call_regs(0x0052d813, c);
    gp4::call_regs(0x005419d7, c);
    if ((c.eflags & 0x40u) != 0) {
        gp4::call_regs(0x00541be7, c);
        GP4_GLOBAL(uint32_t, 0x007ab018) = c.eax;
        GP4_GLOBAL(uint8_t, 0x0082fffc) = 0;
    }
    GP4_GLOBAL(uint8_t, 0x0081d696) = 0xffu;
    const uint32_t mode = GP4_GLOBAL(uint8_t, 0x007ad869) != 0 ? 4u : 2u;
    const uint32_t args[1] = { mode };
    gp4::call_regs_stdcall(0x005374d0, c, args);
    gp4::call_regs(0x0054e17f, c);
    *r = c;
}
GP4_IMPL(0x00531fd8, Menu_Op03_LeaveMenusPrepareRace, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=captions_0052e131+presets_007ab5b4; gfields={0x007ab020:u8{=0,1,2}}")
