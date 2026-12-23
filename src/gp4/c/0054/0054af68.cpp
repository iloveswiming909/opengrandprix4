#include <gp4/gp4.h>
#include <gp4/flags.h>

// Unreferenced. While the remote text window is open (byte 0x0082456b == 0xff), formats the received
// packet text into the line at 0x00823400: control 01h + word 14h, the first word, control 01h +
// word 18h, " - ", then the text again with characters above 7Fh dropped and control characters as
// spaces; shows it as text 0xc11. (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x0054af68
void __cdecl NetLink_ShowRemoteTextLine_Unreferenced(gp4::Regs* r) {
    const uint32_t open = GP4_GLOBAL(uint8_t, 0x0082456b);
    uint32_t f = gp4::flags::sub8(open, 0xffu);
    if (open != 0xffu) {
        r->eflags = gp4::flags::merge(r->eflags, f);
        return;
    }
    const uint8_t* text = GP4_ARRAY(uint8_t, 0x007a97b0);
    uint8_t* out = GP4_ARRAY(uint8_t, 0x00823400);
    uint8_t* const end = GP4_ARRAY(uint8_t, 0x00823478);
    uint32_t i = 0;
    uint8_t ch;
    out[0] = 1;
    *reinterpret_cast<uint16_t*>(out + 1) = 0x14;
    out += 3;
    do {
        ch = text[i];
        ++i;
        if (ch == 0) break;
        if (ch <= 0x20) ch = 0x20;
        *out++ = ch;
    } while (out < end);
    out[0] = 1;
    *reinterpret_cast<uint16_t*>(out + 1) = 0x18;
    out[3] = 0x20;
    out[4] = 0x2d;
    out[5] = 0x20;
    out += 6;
    i = 0;
    for (;;) {
        f = gp4::flags::sub32(reinterpret_cast<uint32_t>(out), 0x00823478u);
        if (out > end) break;
        ch = text[i];
        if (ch == 0) {
            f = gp4::flags::logic8(0);
            break;
        }
        if (ch <= 0x7f) {
            if (ch < 0x20) ch = 0x20;
            *out++ = ch;
        }
        ++i;
    }
    *out = 0;
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.eax = (c.eax & 0xffffff00u) | ch;
    c.ebx = i;
    c.edi = reinterpret_cast<uint32_t>(out);
    c.esi = 0xc11;
    c.eflags = gp4::flags::merge(c.eflags, f);
    gp4::call_regs(0x0054fe80, c);
    *r = c;
}
GP4_IMPL(0x0054af68, NetLink_ShowRemoteTextLine_Unreferenced, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x0082456b:u8{=0,0xff,0xff,0xff}, 0x007a97b0*256/1:u8{=0,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0x4a,0x4b,0x20,0x05,0x7f,0x80,0x90}}")
