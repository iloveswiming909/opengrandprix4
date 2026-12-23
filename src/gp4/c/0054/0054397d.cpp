#include <gp4/gp4.h>
#include <gp4/flags.h>

// 'Delete Saved Performance' chooser loop (the file record is the static block at 0x008314df,
// "PERFDATA.PA?"). The record is reset on every pass, the file dialog 0x0052e1bc runs on it (esi = the
// record, carry set = cancelled) and a chosen file is deleted by 0x00536679. One register block is
// threaded through every call (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0054397d
void __cdecl PerfFile_RunDeleteSavedPerfDialog(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x0052f5bd, c);
    for (;;) {
        c.esi = 0x008314dfu;
        GP4_FIELD(uint8_t, c.esi, 0) = 0u;
        GP4_FIELD(uint32_t, c.esi, 0x34) = 0x628u;
        GP4_FIELD(uint8_t, c.esi, 0x51) = 0xffu;
        GP4_FIELD(uint8_t, c.esi, 0x52) = 0u;
        gp4::call_regs(0x0052e1bc, c);
        if ((c.eflags & gp4::flags::CF) != 0u) {
            break;
        }
        gp4::call_regs(0x00536679, c);
    }
    gp4::call_regs(0x0052f5d7, c);
    *r = c;
}
GP4_IMPL(0x0054397d, PerfFile_RunDeleteSavedPerfDialog, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, edi:u32, ebp:u32) -> (eax, ecx, edx); globals=fuzz:i32+layout=pool_005389b9+cell_00845192+rec_0052e42f+lower_00833e18+name_0082471a; gfields={0x0081e4f8:u8{=1}, 0x00a562e9:u8{=0}, 0x008293c4:i32{=-1,0}, 0x008293cc:u32[0..0x3ff], 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}; emu=skip:win32 PeekMessageA")
