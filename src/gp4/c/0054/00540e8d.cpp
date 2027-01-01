#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu opcode 0x70, the network race session menu: while the session is in state 1 or 2 it runs the menu
// definition 0x00848e04 and dispatches the choice (0 race positions, 1 chat, 2 leave, 3 close, else start
// synchronisation and store the exit choice); when the session is gone it ends it and selects 0.
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x00540e8d
void __cdecl SessionMenu_Run_Op70(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    for (;;) {
        c.eax = 0x2f3u;
        gp4::call_regs(0x00527f80, c);
        gp4::call_regs(0x005419d7, c);
        if ((c.eflags & 0x40u) == 0u) break;
        GP4_GLOBAL(uint8_t, 0x00830029) = 1;
        c.esi = 0x00848e04u;
        gp4::call_regs(0x0053c8af, c);
        gp4::call_regs(0x005419d7, c);
        if ((c.eflags & 0x40u) == 0u) break;

        const uint32_t choice = c.eax < 5u ? c.eax : 4u;
        const uint32_t target = (choice << 2) + 0x00540ed4u;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(choice << 2, 0x00540ed4u));
        c.eax = target;
        if (choice == 0u) {
            gp4::call_regs(0x00548cd7, c);
        } else if (choice == 1u) {
            c.eax = 0x894u;
            gp4::call_regs(0x00540269, c);
            gp4::call_regs(0x0053feae, c);
        } else if (choice == 2u) {
            c.eax = 0x893u;
            gp4::call_regs(0x00540269, c);
            gp4::call_regs(0x00540014, c);
        } else if (choice == 3u) {
            c.eax = 0x893u;
            gp4::call_regs(0x00540269, c);
            gp4::call_regs(0x005400c4, c);
        } else {
            gp4::call_regs(0x0054036e, c);
            gp4::call_regs(0x0053fb83, c);
            GP4_GLOBAL(uint8_t, 0x007a8dfc) = 0;
            GP4_GLOBAL(uint8_t, 0x007a8dfd) = 0;
            const uint8_t exit_choice = GP4_GLOBAL(uint8_t, 0x00830029);
            c.eax = (c.eax & 0xffffff00u) | exit_choice;
            GP4_GLOBAL(uint8_t, 0x0081e4f8) = exit_choice;
            *r = c;
            return;
        }
    }
    gp4::call_regs(0x0053f6d6, c);
    c.eax = 0u;
    GP4_GLOBAL(uint8_t, 0x0081e4f8) = 0;
    *r = c;
}
GP4_IMPL(0x00540e8d, SessionMenu_Run_Op70, "regs(ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=menu_0052d5f8+menu_0084300a; model=0x527f80+0x53c8af+0x53f6d6+0x53fb83+0x53feae+0x540014+0x5400c4+0x540269+0x54036e+0x5419d7+0x548cd7; stop=60")
