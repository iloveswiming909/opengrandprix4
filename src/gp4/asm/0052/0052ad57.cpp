#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nTimeSplit_Hours GP4_GLOBAL(uint32_t, 0x008236b4)
#define g_nTimeSplit_Minutes GP4_GLOBAL(uint32_t, 0x008236b8)
#define g_nTimeSplit_Seconds GP4_GLOBAL(uint32_t, 0x008236bc)
#define g_nTimeSplit_Millis GP4_GLOBAL(uint32_t, 0x008236c0)
#define DAT_0082974a GP4_GLOBAL(uint8_t, 0x0082974a)

static inline void putByte(gp4::Regs* c, uint8_t value) {
    *reinterpret_cast<uint8_t*>(c->edi) = value;
    c->edi++;
}

// NumText_FormatInt with format bh, bl = 16h and cl digits.
static __declspec(noinline) void formatField(gp4::Regs* c, uint32_t value, uint32_t format, uint32_t digits) {
    c->eax = value;
    c->ebx = (c->ebx & 0xffff0000u) | (format << 8) | 0x16u;
    c->ecx = (c->ecx & 0xffffff00u) | digits;
    gp4::call_regs(0x0054dad5, *c);
}

static __declspec(noinline) void appendText(gp4::Regs* c, uint32_t id) {
    c->esi = id;
    gp4::call_regs(0x0054d798, *c);
}

// Writes the time eax (ms) as hours, minutes and seconds.milliseconds (texts 3Dh-3Fh) at edi,
// leaving edi on the terminating NUL. With ebp = 0 leading zero units are left out; a time of
// 3E80000h ms or more gives an empty text. Every other register is preserved.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052ad57
void __cdecl Text_WriteTimeHMS_EAXms_EDI(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    uint32_t flags = gp4::flags::sub32(r->eax, 0x3e80000u);
    if (r->eax < 0x3e80000u) {
        gp4::call_regs(0x0052ae08, c);
        c.eax = g_nTimeSplit_Hours;
        if (c.eax != 0) {
            gp4::call_regs(0x0054dac1, c);
            c.ebp = 0xffffffffu;
            appendText(&c, 0x3d);
            putByte(&c, 0x20);
        }
        const uint32_t minutes = g_nTimeSplit_Minutes;
        c.eax = minutes;
        c.ebx = (c.ebx & 0xffff0000u) | 0x4016u;
        c.ecx = (c.ecx & 0xffffff00u) | 2u;
        if (c.ebp != 0 || minutes != 0) {
            formatField(&c, minutes, c.ebp != 0 ? 0x40u : 0u, 2);
            c.ebp = 0xffffffffu;
            appendText(&c, 0x3e);
            putByte(&c, 0x20);
        }
        const uint32_t seconds = g_nTimeSplit_Seconds;
        if (c.ebp != 0 || seconds != 0 || g_nTimeSplit_Millis != 0) {
            formatField(&c, seconds, c.ebp != 0 ? 0x40u : 0u, 2);
            putByte(&c, DAT_0082974a);
            formatField(&c, g_nTimeSplit_Millis, 0x40u, 3);
            appendText(&c, 0x3f);
            flags = c.eflags;
        } else {
            flags = gp4::flags::sub32(g_nTimeSplit_Millis, 0u);
        }
    }
    *reinterpret_cast<uint8_t*>(c.edi) = 0;
    r->edi = c.edi;
    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x0052ad57, Text_WriteTimeHMS_EAXms_EDI, "regs(eax:u32[0..0x3e80001], ebx:u32, ecx:u32, edx:u32, esi:u32, edi:ptr[0x100]:bytes, ebp:u32{=0,0xffffffff}) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_0054d798+script_0052ad37")
