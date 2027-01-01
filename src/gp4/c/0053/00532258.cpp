#include <gp4/gp4.h>
#include <gp4/flags.h>

// Options/exit menu handler. Loads the background 0x2ec and enters the menu loop: computes the item
// lock mask from g_dwOptionsMenu_EnabledItemMask (when g_nGameMode is 5 bits 1 and 2 are cleared,
// then the mask is inverted within 0x6f, and bit 0x20 is added when [0x00abc064] is set), runs the
// menu 0x008421a6 with 0x0053e4db / 0x0053c8af and returns any answer other than 6. For answer 6:
// with unsaved progress (0xff) it shows the box 0x00828008 (text 0x2f9) and dispatches: 0 saves
// with 0x00513c83 and goes to the exit path on success (file error shows the box again); 1 goes to
// the exit path; 2 restarts the menu loop. Without unsaved progress it runs the exit-confirmation
// menu 0x00842564 (text 0x300): a nonzero answer restarts the whole handler, zero goes to the exit
// path. Exit path: when g_bNetLink_IsConnected is 0xff, role 1 (join) calls 0x0054a25d and restarts
// the menu loop, any other role calls 0x0054aec8 and continues to the save path; a disconnected link
// skips both. When [0x008339ac] is 0xff, 0x0052f647 saves gstate; all exits run 0x0054c388 and
// return 6.
// Registers and flags thread through the callees.
// FUNCTION: GP4 0x00532258
void __cdecl FUN_00532258(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

start:
    c.eax = 0x2ecu;
    gp4::call_regs(0x00527f80, c);

top:
    c.eax = GP4_GLOBAL(uint32_t, 0x007a9100);
    {
        const uint32_t mode = GP4_GLOBAL(uint32_t, 0x007ad898);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(mode, 5u));
        if (mode == 5u) {
            c.eax &= 0xfffffff9u;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
        }
    }
    c.eax &= 0x6fu;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
    c.eax ^= 0x6fu;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
    {
        const uint32_t extra = GP4_GLOBAL(uint32_t, 0x00abc064);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(extra));
        if (extra != 0u) {
            c.eax |= 0x20u;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
        }
    }
    c.esi = 0x008421a6u;
    gp4::call_regs(0x0053e4db, c);
    c.esi = 0x008421a6u;
    gp4::call_regs(0x0053c8af, c);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 6u));
    if (c.eax != 6u) {
        *r = c;
        return;
    }
    if (GP4_GLOBAL(uint8_t, 0x007c2e80) != 0xffu) {
        c.eax = 0x300u;
        gp4::call_regs(0x00527f80, c);
        c.esi = 0x00842564u;
        gp4::call_regs(0x0053c8af, c);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0u));
        if (c.eax != 0u) {
            goto start;
        }
        goto finish;
    }

msgbox:
    c.eax = 0x2f9u;
    gp4::call_regs(0x00527f80, c);
    c.esi = 0x00828008u;
    gp4::call_regs(0x0053c8c8, c);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 3u));
    if (!(c.eax < 3u)) {
        c.eax = 2u;
    }
    c.eax <<= 2;
    {
        const uint32_t index = c.eax >> 2;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.eax, 0x005322d8u));
        c.eax += 0x005322d8u;
        if (index == 0u) {
            gp4::call_regs(0x00513c83, c);
            const uint8_t err = GP4_GLOBAL(uint8_t, 0x00824566);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(err, 0u));
            if (err != 0u) {
                goto msgbox;
            }
            goto finish;
        }
        if (index == 1u) {
            goto finish;
        }
    }
    goto top;

finish:
    if (GP4_GLOBAL(uint8_t, 0x007aafd3) != 0xffu) {
        goto check_save;
    }
    if (GP4_GLOBAL(uint8_t, 0x007aafdb) != 1u) {
        gp4::call_regs(0x0054aec8, c);
        goto save_syscfg;
    }
    gp4::call_regs(0x0054a25d, c);
    goto top;

check_save:
    if (GP4_GLOBAL(uint8_t, 0x008339ac) == 0xffu) {
        gp4::call_regs(0x0052f647, c);
    }

save_syscfg:
    gp4::call_regs(0x0054c388, c);
    c.eax = 6u;
    *r = c;
    return;
}
GP4_IMPL(0x00532258, FUN_00532258, "regs() -> (); globals=layout=texttable_00835846; gfields={0x007a9100:u32{=0,0xffffffff,0x6f,0x90}, 0x007ad898:u32{=0,5}, 0x00abc064:u32{=0,1}, 0x007c2e80:u8{=0,0xff}, 0x00824566:u8{=0,1}, 0x007aafd3:u8{=0,0xff}, 0x007aafdb:u8{=0,1}, 0x008339ac:u8{=0,0x80,0xff}}; model=0x513c83+0x52f647+0x53c8af+0x53c8c8+0x54a25d+0x54aec8+0x54c388")
