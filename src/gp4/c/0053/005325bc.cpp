#include <gp4/gp4.h>
#include <gp4/flags.h>

// Command 0x25 handler of the front-end dispatcher (0x00531f9c -> table 0x531d74). Each pass expands
// three texts into the static buffer edi = 0x823300 with 0x0054d798 (esi = text index: 0x6fe, then
// 0xb0c when the session type [0x7ad898] is 5 else [0x7ad898] + 0x8b0, then 0xc2), flags the item
// chain at 0x850a30 with 0x005326a9 and runs the menu engine 0x0053c8af on that menu. Around the
// engine call, session type 3 swaps the byte [0x7ad8b4] out to [0x827f7a] and back (bl is the
// scratch register). The engine's result picks an entry of the `jmp [eax]` table at 0x00532650
// (4 or more counts as 3): entries 0 and 1 are the `ret` at 0x5326a8; entry 2 runs command 0x58
// through the dispatcher 0x00531f9c and loops; entry 3 re-flags the chain at 0x8446df through
// 0x0053e4db (mask 0x400 when the word [0x7ad89e] is above 1, else 0), loads text 0x2d9 with
// 0x00527f80, runs the menu 0x8446df and loops. eax ends as the address of the table slot and the
// flags are those of the `add eax, 0x532650`; the other registers and flags thread through the
// callees.
// FUNCTION: GP4 0x005325bc
void __cdecl Menu_Command25(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    for (;;) {
        c.eax = 0x317u;
        gp4::call_regs(0x00527f80, c);
        c.edi = 0x00823300u;
        c.esi = 0x6feu;
        gp4::call_regs(0x0054d798, c);

        const uint32_t type = GP4_GLOBAL(uint32_t, 0x007ad898);
        if (type == 5u) {
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(type, 5u));
            c.esi = 0xb0cu;
        } else {
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(type, 0x8b0u));
            c.esi = type + 0x8b0u;
        }
        gp4::call_regs(0x0054d798, c);
        c.esi = 0xc2u;
        gp4::call_regs(0x0054d798, c);
        gp4::call_regs(0x005326a9, c);

        const uint32_t mode = GP4_GLOBAL(uint32_t, 0x007ad898);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(mode, 3u));
        if (mode == 3u) {
            const uint8_t saved = GP4_GLOBAL(uint8_t, 0x007ad8b4);
            GP4_GLOBAL(uint8_t, 0x00827f7a) = saved;
            GP4_GLOBAL(uint8_t, 0x007ad8b4) = 0u;
            c.ebx = (c.ebx & 0xffffff00u) | saved;
        }
        c.esi = 0x00850a30u;
        gp4::call_regs(0x0053c8af, c);

        const uint32_t mode2 = GP4_GLOBAL(uint32_t, 0x007ad898);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(mode2, 3u));
        if (mode2 == 3u) {
            const uint8_t saved = GP4_GLOBAL(uint8_t, 0x00827f7a);
            GP4_GLOBAL(uint8_t, 0x007ad8b4) = saved;
            c.ebx = (c.ebx & 0xffffff00u) | saved;
        }

        uint32_t index = c.eax;
        if (index >= 4u) {
            index = 3u;
        }
        index <<= 2;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(index, 0x00532650u));
        c.eax = index + 0x00532650u;

        if (index == 0u || index == 4u) {
            break;
        }
        if (index == 8u) {
            c.eax = 0x58u;
            gp4::call_regs(0x00531f9c, c);
        } else {
            c.esi = 0x008446dfu;
            const uint16_t count = GP4_GLOBAL(uint16_t, 0x007ad89e);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub16(count, 1u));
            c.eax = count > 1u ? 0x400u : 0u;
            gp4::call_regs(0x0053e4db, c);
            c.eax = 0x2d9u;
            gp4::call_regs(0x00527f80, c);
            c.esi = 0x008446dfu;
            gp4::call_regs(0x0053c8af, c);
        }
    }
    *r = c;
}
GP4_IMPL(0x005325bc, Menu_Command25, "regs(ebx:u32, ecx:u32, edx:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=text_005325bc+case_0054fd4d+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70+save_0053ddbb; gfields={0x00a562e9:u8{=0}, 0x007ad8b4:u8{=0,1}, 0x00827f7a:u8{=0,1,0xff}, 0x007ad89e:u16{=0,1,2}, 0x0081e4f8:u8{=0,1,2,3,4}}; model=0x5326a9+0x53c8af+0x53e4db+0x531f9c+0x527f80+0x54d798; stop=60")
