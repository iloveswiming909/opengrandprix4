#include <gp4/gp4.h>

// Enter routine of window type 1 (text popup). esi = definition {x, y, text id}. Shows the text in
// the GUI, sizes a box (text size + 0x30, rounded to odd; centred for -1), adds its copy rectangle,
// prints the text inside it and updates the menu animations.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053e202
void __cdecl MsgWin_Type1_ShowTextPopup_ESI(gp4::Regs* r) {
    gp4::stdcall_<0x004fde40, void>(r->esi);

    gp4::Regs c = *r;
    c.ebx = GP4_FIELD(uint32_t, r->esi, 0);
    c.eax = GP4_FIELD(uint32_t, r->esi, 4);
    c.esi = GP4_FIELD(uint32_t, r->esi, 8);
    c.ebp = c.ebx;
    c.ecx = c.eax;
    gp4::call_regs(0x0054d1ad, c);
    gp4::call_regs(0x0054d6f4, c);

    const uint32_t width = (c.ebx + 0x30u) | 1u;
    const uint32_t height = (c.eax + 0x30u) | 1u;
    uint32_t x = c.ebp;
    uint32_t y = c.ecx;
    c.ebp = width;
    c.ecx = height;
    if (x == 0xffffffffu) {
        x = static_cast<uint32_t>(static_cast<int32_t>(0x320u - width) >> 1) & 0xfffeu;
    }
    if (y == 0xffffffffu) {
        y = static_cast<uint32_t>(static_cast<int32_t>(0x258u - height) >> 1);
    }
    c.ebx = x;
    c.eax = y;
    c.ebp += c.ebx;
    c.ecx += c.eax;
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x00531b3c, c);
    c.ebp -= 0x10u;
    c.ecx -= 0x10u;
    c.ebx += 0x18u;
    c.eax += 0x18u;
    gp4::call_regs(0x0054cb7e, c);
    gp4::call_regs(0x0054d211, c);
    GP4_GLOBAL(uint8_t, 0x0082fd5e) = 0;
    gp4::call_regs(0x005284fc, c);
    gp4::call_regs(0x005285f3, c);

    r->eax = c.eax;
    r->ebx = c.ebx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x0053e202, MsgWin_Type1_ShowTextPopup_ESI, "regs(esi:ptr[0x20]:{0:u32{=0xffffffff,0,0x20,0x101},4:u32{=0xffffffff,0,0x20,0x101},8:u32{=0,1}}) -> (eax, ebx, ecx, edx, esi, edi, ebp); globals=layout=list_00549db9; gfields={0x00835846:ptr[0x40]:{0:u8{0x41,0x20,0},1:u8{=0x42},2:u8{=0}}, 0x0083584a:ptr[0x40]:{0:u8{0x41,0x20},1:u8{=0}}, 0x00abc07c:u32{=0,1}}")
