#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draw routine of the "Estimated average frame rate N frames/sec." menu item: builds the string in the
// number text buffer (colour code 0x12 plus the mid x of the item rectangle at esi), adds the copy rect
// of the item and prints it (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00530356
void __cdecl GfxDetailMenu_DrawEstimatedFrameRate_ESI(gp4::Regs* r) {
    gp4::Regs c = *r;
    const uint8_t* item = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->esi));

    c.ebx = *reinterpret_cast<const uint16_t*>(item + 4);
    c.ebp = *reinterpret_cast<const uint16_t*>(item + 8);
    c.ebx = (c.ebx + c.ebp) >> 1;

    uint8_t* text = GP4_ARRAY(uint8_t, 0x00823100);
    text[0] = 0x12;
    text[1] = static_cast<uint8_t>(c.ebx >> 8);
    text[2] = static_cast<uint8_t>(c.ebx);
    c.edi = 0x00823103;
    c.esi = 0x391;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(0x00823100, 3));
    gp4::call_regs(0x0054d798, c);

    text = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(c.edi));
    text[0] = 0x12;
    text[1] = static_cast<uint8_t>(c.ebx >> 8);
    text[2] = static_cast<uint8_t>(c.ebx);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.edi, 3));
    c.edi += 3;
    c.esi = 0x392;
    gp4::call_regs(0x0054d798, c);

    c.eax = GP4_GLOBAL(uint32_t, 0x007a8df4);
    c.ebx &= 0xffff00ffu;
    c.edx = 1;
    gp4::call_regs(0x0054dad5, c);

    c.esi = 0x393;
    gp4::call_regs(0x0054d798, c);

    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, 0x007aafd3), 0xff));
    c.eax = 0;
    gp4::call_regs(0x0054cb71, c);

    c.esi = r->esi;
    c.ebx = *reinterpret_cast<const uint16_t*>(item + 4);
    c.eax = *reinterpret_cast<const uint16_t*>(item + 6);
    c.ebp = *reinterpret_cast<const uint16_t*>(item + 8);
    c.ecx = *reinterpret_cast<const uint16_t*>(item + 0xa);
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x00531b3d, c);
    gp4::call_regs(0x0054cbd1, c);
    c.esi = 0x00823100;
    gp4::call_regs(0x0054d211, c);
    c.eax = 1;
    gp4::call_regs(0x0054cb71, c);
    *r = c;
}
GP4_IMPL(0x00530356, GfxDetailMenu_DrawEstimatedFrameRate_ESI,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x40]:bytes, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_0054d798+list_00549db9; gfields={0x0083668a:ptr[0x40]:u8{=0,0x14,0x20,0x41,0x7f}, 0x0083668e:ptr[0x40]:u8{=0,0x14,0x20,0x41,0x7f}, 0x00836692:ptr[0x40]:u8{=0,0x14,0x20,0x41,0x7f}, 0x007a8df4:u32[0..100], 0x007aafd3:u8{=0,0xff}}")
