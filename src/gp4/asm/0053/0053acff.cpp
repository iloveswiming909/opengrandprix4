#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws a menu item (esi) whose variable (pointer at +0xe) is not zero: the value as "N%", centred
// under the bitmap of bank graphic [item+0x26]; nothing but the colour/mode resets when the bank is not
// loaded (CF of 0x00527eee). The original saves all registers (pushal/popal), so only the flags remain.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053acff
void __cdecl MenuDraw_Unused_BmpGraphicWithPercentText(gp4::Regs* r) {
    uint8_t* item = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.ebx = GP4_FIELD(uint32_t, item, 0xe);
    gp4::call_regs(0x00539944, c);
    if (c.eax == 0u) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0u));
        return;
    }
    c.edi = 0x00823100u;
    c.ebx &= 0xffff00ffu;
    gp4::call_regs(0x0054dad5, c);
    char* end = reinterpret_cast<char*>(static_cast<uintptr_t>(c.edi));
    end[0] = '%';
    end[1] = 0;
    c.eax = 1u;
    gp4::call_regs(0x0054cb4a, c);
    c.eax = 4u;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    c.eax = 0u;
    gp4::call_regs(0x00531af4, c);
    c.eax = GP4_FIELD(uint32_t, item, 0x26);
    gp4::call_regs(0x00527eee, c);
    if ((c.eflags & 1u) == 0u) {
        c.ebx = GP4_FIELD(uint16_t, item, 4);
        c.eax = GP4_FIELD(uint16_t, item, 6);
        c.ebp = c.ebp + c.ebx - 1u;
        c.ecx = c.ecx + c.eax - 1u;
        gp4::call_regs(0x00549db9, c);
        c.edx = GP4_FIELD(uint32_t, item, 0x26);
        gp4::call_regs(0x0052800e, c);
        c.eax = GP4_FIELD(uint32_t, item, 0x26);
        gp4::call_regs(0x00527eee, c);
        const uint32_t itemAddress = c.esi;
        c.esi = 0x00823100u;
        gp4::call_regs(0x0054d6f2, c);
        c.esi = itemAddress;
        const uint32_t width = (c.eax + 3u) & 0xfffeu;
        const int32_t offset = static_cast<int32_t>(c.ebp - width) >> 1;
        c.ebx = GP4_FIELD(uint16_t, item, 4) + static_cast<uint32_t>(offset);
        c.eax = GP4_FIELD(uint16_t, item, 6) + c.ecx;
        c.ebp += c.ebx;
        c.ecx = c.eax + 0xfu;
        gp4::call_regs(0x00531b2f, c);
        c.ebx += 1u;
        gp4::call_regs(0x0054cb7e, c);
        c.esi = 0x00823100u;
        gp4::call_regs(0x0054d211, c);
    }
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    c.eax = 1u;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0u;
    gp4::call_regs(0x0054cb4a, c);
    r->eflags = c.eflags;
}
GP4_IMPL(0x0053acff, MenuDraw_Unused_BmpGraphicWithPercentText, "regs(esi:ptr[0x40]:{*bytes, 0xe:ptr[8]:bytes, 0x26:u32[0..16]}, eax:u32, ebx:u32, ecx:u32[0..14], edx:u32, ebp:u32, edi:u32) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+frames_008174f8; gfields={0x0081cd90:u8{=0,1,1}}")
