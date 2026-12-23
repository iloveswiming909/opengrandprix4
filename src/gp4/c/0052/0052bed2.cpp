#include <gp4/gp4.h>
#include <gp4/flags.h>

// "Delete Saved Control Set" file dialog loop on the control-set file record (g_abControlSet_FileDesc):
// each pass empties the name and sets the caption text 0x626; while 0x0052e1bc returns CF clear the chosen
// file goes to 0x00536679. One register block is threaded through the callees.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052bed2
void __cdecl ControlSet_RunDeleteSavedSetDialog(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x0052f5bd, c);
    for (;;) {
        c.esi = 0x0081d63au;
        GP4_FIELD(uint8_t, c.esi, 0) = 0u;
        GP4_FIELD(uint32_t, c.esi, 0x34) = 0x626u;
        gp4::call_regs(0x0052e1bc, c);
        if ((c.eflags & gp4::flags::CF) != 0u) {
            break;
        }
        gp4::call_regs(0x00536679, c);
    }
    gp4::call_regs(0x0052f5d7, c);
    *r = c;
}
GP4_IMPL(0x0052bed2, ControlSet_RunDeleteSavedSetDialog, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=pool_005389b9+cell_00845192+rec_0052e42f+lower_00833e18+name_0082471a; gfields={0x0081e4f8:u8{=1}, 0x00a562e9:u8{=0}, 0x008293c4:i32{=-1,0}, 0x008293cc:u32[0..0x3ff], 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}; emu=skip:win32 PeekMessageA")
