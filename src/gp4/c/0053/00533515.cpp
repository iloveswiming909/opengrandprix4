#include <gp4/gp4.h>
#include <gp4/flags.h>

// Season menu (opcode 0x68) on the record 0x00849674. Loops: loads the background (0x2dd), locks the
// items through 0x0053e4db (mask 0, or 1 when g_bNetLink_LinkLostFlag is set), runs the menu with
// 0x0053c8af and returns any answer other than 2 (leave). With no unsaved progress the answer 2
// returns 2; otherwise the box 0x00827ff4 (text 0x2f9) is shown and its answer dispatched through the
// table at 0x00533578: 0 saves with 0x00513c83 and, when g_bFileIO_ErrorCode stays 0, returns 2
// (otherwise the box is shown again); 1 returns 2; anything else (2 and above clamp to 2) restarts the
// season menu. Registers and flags thread through the callees.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00533515
void __cdecl Menu_Op68_RunSeasonMenu(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    for (;;) {
        c.eax = 0x2ddu;
        gp4::call_regs(0x00527f80, c);
        c.esi = 0x00849674u;
        c.eax = 0u;
        const uint8_t linkLost = GP4_GLOBAL(uint8_t, 0x007aafd8);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(linkLost, 0u));
        if (linkLost != 0u) {
            c.eax = 1u;
        }
        gp4::call_regs(0x0053e4db, c);
        gp4::call_regs(0x0053c8af, c);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 2u));
        if (c.eax != 2u) {
            break;
        }
        const uint8_t unsaved = GP4_GLOBAL(uint8_t, 0x007c2e80);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(unsaved, 0xffu));
        if (unsaved != 0xffu) {
            break;
        }
        c.eax = 0x2f9u;
        gp4::call_regs(0x00527f80, c);
        c.esi = 0x00827ff4u;
        gp4::call_regs(0x0053c8c8, c);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 3u));
        if (!(c.eax < 3u)) {
            c.eax = 2u;
        }
        c.eax <<= 2;
        const uint32_t index = c.eax >> 2;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.eax, 0x00533578u));
        c.eax += 0x00533578u;
        if (index == 0u) {
            gp4::call_regs(0x00513c83, c);
            const uint8_t err = GP4_GLOBAL(uint8_t, 0x00824566);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(err, 0u));
            if (err != 0u) {
                continue;
            }
            c.eax = 2u;
            break;
        }
        if (index == 1u) {
            c.eax = 2u;
            break;
        }
    }
    *r = c;
}
GP4_IMPL(0x00533515, Menu_Op68_RunSeasonMenu, "regs() -> (); globals=layout=texttable_00835846; gfields={0x007aafd8:u8{=0,1}, 0x007c2e80:u8{=0,0xff}, 0x00824566:u8{=0,1}}; model=0x513c83+0x53c8af+0x53c8c8")
