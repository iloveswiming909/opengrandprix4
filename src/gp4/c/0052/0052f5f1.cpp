#include <gp4/gp4.h>
#include <gp4/flags.h>

// Game-state load check: points the current file record at "f1gstate.sav"; when the file exists
// (probe 0x0053657e leaves CF clear) and the flag byte [0x00826e5f] is 0xff, logs "Loading gamestate"
// and runs the loader 0x0052f7ad. Then, once only, sets [0x007ab17e]=0xff, runs 0x00503670(0) and
// marks [0x007ab168]. Registers and flags thread through the register callees.
// FUNCTION: GP4 0x0052f5f1
void __cdecl GState_LoadF1gstateSavAtStartup(gp4::Regs* r) {
    gp4::Regs c = *r;

    GP4_GLOBAL(uint32_t, 0x00826d11) = 0x00826e62u;
    gp4::call_regs(0x0053657e, c);
    if ((c.eflags & gp4::flags::CF) == 0u && GP4_GLOBAL(uint8_t, 0x00826e5f) == 0xffu) {
        gp4::Regs l = c;
        l.esi = 0x00826fdau;
        gp4::call_regs(0x005373bf, l);
        GP4_GLOBAL(uint32_t, 0x00826d11) = 0x00826e62u;
        gp4::call_regs(0x0052f7ad, c);
    }
    if (GP4_GLOBAL(uint8_t, 0x007ab168) == 0u) {
        GP4_GLOBAL(uint8_t, 0x007ab17e) = 0xffu;
        gp4::stdcall_<0x00503670, void>(0u);
        GP4_GLOBAL(uint8_t, 0x007ab168) = 0xffu;
    }
    *r = c;
}
GP4_IMPL(0x0052f5f1, GState_LoadF1gstateSavAtStartup, "regs() -> (edx); globals=layout=surfcopy_00549d55+texttable_00835846; gfields={0x00826e5f:u8{=0,0xff}, 0x007ab168:u8{=0,0xff}}; model=0x53c8c8+0x54a2c3+0x54acd3+0x54ad3c")
