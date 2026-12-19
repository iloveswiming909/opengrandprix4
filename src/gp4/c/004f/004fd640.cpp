#include <gp4/gp4.h>
#include <gp4/flags.h>

#define TextBuffer1 0x00823100
#define TextBuffer2 0x00823200
#define TextBuffer3 0x00823300
#define TextBufferEnd 0x00823400

static __declspec(noinline) uint16_t* wideTable(int which) {
    if (which == 0) {
        return GP4_ARRAY(uint16_t, 0x00aa3350);
    }
    if (which == 1) {
        return GP4_ARRAY(uint16_t, 0x00aa3150);
    }
    return GP4_ARRAY(uint16_t, 0x00aa2f50);
}

// Runs the text conversion 0x004fdd40 in place on a string living in one of the three 0x100-byte
// buffers at 0x00823100/200/300, then widens the printable characters (>= 0x20) into the matching
// UTF-16 table (0x00aa3350, 0x00aa3150, 0x00aa2f50) at the same offset, zero-terminated.
// Callers read the arithmetic flags, so they are reproduced per path as the original leaves them.
// FUNCTION: GP4 0x004fd640
void __cdecl FUN_004fd640(gp4::Regs* r, uint8_t* text) {
    gp4::stdcall_<0x004fdd40, void>(text, text, 8, 0);
    const uint32_t p = reinterpret_cast<uint32_t>(text);
    uint32_t off;
    uint16_t* out;
    uint32_t f;
    if (p < TextBuffer1) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(p, TextBuffer3));
        return;
    }
    if (p < TextBuffer2) {
        off = p - TextBuffer1;
        out = wideTable(0) + off;
    } else if (p < TextBuffer3) {
        off = p - TextBuffer2;
        out = wideTable(1) + off;
    } else {
        if (p >= TextBufferEnd) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(p, TextBufferEnd));
            return;
        }
        off = p - TextBuffer3;
        out = wideTable(2) + off;
    }
    f = gp4::flags::logic32(reinterpret_cast<uint32_t>(out));
    if (out == nullptr) {
        r->eflags = gp4::flags::merge(r->eflags, f);
        return;
    }
    uint32_t remaining = 0x100 - off;
    const uint8_t* s = text;
    uint8_t c = *s;
    f = gp4::flags::logic8(c);
    if (c != 0) {
        for (;;) {
            f = gp4::flags::logic32(remaining);
            if (remaining == 0) {
                goto last;
            }
            c = *s;
            f = gp4::flags::sub8(c, 0x20);
            if (c >= 0x20) {
                *out = c;
                f = gp4::flags::add32(reinterpret_cast<uint32_t>(out), 2);
                out++;
            }
            c = s[1];
            f = gp4::flags::inc32(reinterpret_cast<uint32_t>(s), f);
            s++;
            f = gp4::flags::dec32(remaining, f);
            remaining--;
            f = gp4::flags::logic8(c);
            if (c == 0) {
                break;
            }
        }
    }
    f = gp4::flags::logic32(remaining);
    if (remaining == 0) {
    last:
        f = gp4::flags::sub32(reinterpret_cast<uint32_t>(out), 2);
        out--;
    }
    *out = 0;
    r->eflags = gp4::flags::merge(r->eflags, f);
}
GP4_IMPL(0x004fd640, FUN_004fd640, "regs(arg0:u32{=0x823100,0x823108,0x8231f0,0x8231ff,0x823200,0x823210,0x8232ff,0x823300,0x823340,0x8233ff,0x823400,0x8230ff}) -> (cf, pf, af, zf, sf, of); pop=4; gfields={0x00823100*0x300/1:u8{=0,0x0a,0x41,0x1f,0x20,0x42,0x7f}}")
