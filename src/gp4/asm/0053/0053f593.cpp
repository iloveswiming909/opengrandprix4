#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws one phonebook entry row (record at esi): copy rectangle, the row's GUI control, a marker when
// it is the selected entry, then the two strings of the record. All registers are preserved.
// Name: provisional, from gp4-decomp by deoka31 (MIT).
// FUNCTION: GP4 0x0053f593
void __cdecl PhonebookMenu_DrawEntryRow(gp4::Regs* r) {
    const uint8_t* row = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->esi));
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.ebx = *reinterpret_cast<const uint16_t*>(row + 4);
    c.eax = *reinterpret_cast<const uint16_t*>(row + 6);
    c.ebp = *reinterpret_cast<const uint16_t*>(row + 8);
    c.ecx = *reinterpret_cast<const uint16_t*>(row + 0xa);
    gp4::call_regs(0x00549db9, c);

    const uint32_t selected = GP4_GLOBAL(uint8_t, 0x007ab4a4);
    gp4::stdcall_<0x005030e0, void>(selected, static_cast<uint32_t>(static_cast<uint8_t>(row[0xc] - 0xa)));

    const uint8_t marked = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x007ab4a4) + 0xa);
    c.ecx = (c.ecx & 0xffffff00u) | marked;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(marked, row[0xc]));
    if (marked == row[0xc]) {
        c.eax = 0x7c00;
        gp4::call_regs(0x00531af4, c);
        c.ebx = *reinterpret_cast<const uint16_t*>(row + 4) + 3u;
        c.eax = *reinterpret_cast<const uint16_t*>(row + 6) + 3u;
        c.ebp = c.ebx + 0xcu;
        c.ecx = c.eax + 0xcu;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.eax, 0xc));
        gp4::call_regs(0x00531b2e, c);
        c.eax = 0x3ff;
    } else {
        c.eax = 0x7fff;
    }
    gp4::call_regs(0x0054cc96, c);

    c.ebx = *reinterpret_cast<const uint16_t*>(row + 4) + 0x24u;
    c.eax = *reinterpret_cast<const uint16_t*>(row + 6) + 2u;
    c.eflags = gp4::flags::merge(c.eflags,
        gp4::flags::add32(*reinterpret_cast<const uint16_t*>(row + 6), 2));
    gp4::call_regs(0x0054cb7e, c);

    c.edi = r->esi;
    c.esi = *reinterpret_cast<const uint32_t*>(row + 0xe);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.ebx, 0));
    gp4::call_regs(0x0054d211, c);

    c.ebx = *reinterpret_cast<const uint16_t*>(row + 4) + 0x124u;
    c.eflags = gp4::flags::merge(c.eflags,
        gp4::flags::add32(*reinterpret_cast<const uint16_t*>(row + 4), 0x124));
    gp4::call_regs(0x0054cbca, c);

    const uint32_t text = *reinterpret_cast<const uint32_t*>(row + 0xe);
    c.esi = text + 0x20u;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(text, 0x20));
    gp4::call_regs(0x0054d211, c);

    c.eax = 0x7fff;
    gp4::call_regs(0x0054cc96, c);

    r->eflags = c.eflags;
}
GP4_IMPL(0x0053f593, PhonebookMenu_DrawEntryRow, "regs(esi:ptr[0x40]:{4:u16[0..640], 6:u16[0..480], 8:u16[0..640], 0xa:u16[0..480], 0xc:u8{=10,11,12,13}, 0xe:ptr[0x40]:u8{0x20,0x41,0x42,0}}, eax:u32, ebx:u32, ecx:u32, edx:u32, ebp:u32, edi:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+pool_00549db9+textout_0054d211; gfields={0x007ab4a4:u8{=0,1,2,3}}")
