#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwNumText_TextStartPtr GP4_GLOBAL(uint32_t, 0x00aa3578)

// Formats the number in eax as decimal text at the cursor edi in the game's digit encoding
// (digit + 0x16), NUL-terminated, then hands the cursor to 0x004fd640. bh holds the flags
// (0x80 signed, 0x40 pad to width cl with fill byte bl, 0x20 sign character wanted); when the
// number does not fit, '?' is written for every digit. All registers except edi are kept.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwNumText_TextStartPtr.
// FUNCTION: GP4 0x0054dad5
void __cdecl NumText_FormatInt_EAX_EDI(gp4::Regs* r) {
    uint32_t value = r->eax;
    uint32_t bh = (r->ebx >> 8) & 0xffu;
    const uint8_t fill = static_cast<uint8_t>(r->ebx);
    const int32_t width = static_cast<int32_t>(r->ecx & 0xffu);
    uint8_t* p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->edi));
    g_dwNumText_TextStartPtr = r->edi;

    uint8_t sign = 0x2b;
    if ((bh & 0x80u) != 0 && static_cast<int32_t>(value) < 0) {
        sign = 0x2d;
        value = 0u - value;
        bh |= 0x20u;
    }
    uint8_t digits[12];
    int32_t n = 0;
    do {
        digits[n++] = static_cast<uint8_t>(value % 10u);
        value /= 10u;
    } while (value != 0);

    bool overflow = false;
    if ((bh & 0x40u) != 0) {
        int32_t pad = width - n;
        if (pad < 0) {
            overflow = true;
        } else {
            if ((bh & 0x20u) != 0) {
                --pad;
                if (pad < 0) {
                    overflow = true;
                } else if (fill == 0x16) {
                    *p++ = sign;
                    bh &= 0xdfu;
                }
            }
            if (!overflow) {
                while (pad != 0) {
                    *p++ = fill;
                    --pad;
                }
            }
        }
    }
    if (overflow) {
        for (int32_t i = 0; i < n; ++i) *p++ = 0x3f;
    } else {
        if ((bh & 0x20u) != 0) *p++ = sign;
        for (int32_t i = n - 1; i >= 0; --i) *p++ = static_cast<uint8_t>(digits[i] + 0x16);
    }
    *p = 0;

    r->edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    const uint32_t args[1] = {g_dwNumText_TextStartPtr};
    gp4::call_regs_stdcall(0x004fd640, c, args);
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0054dad5, NumText_FormatInt_EAX_EDI, "regs(eax:u32{0,1,9,10,99,0x7fffffff,0x80000000,0xffffffff,12345}, ebx:u32, ecx:u32[0..14], edi:u32{=0x823100,0x823108,0x823200,0x823300}) -> (eax, ecx, edx, edi, cf, pf, af, zf, sf, of); globals=fuzz:i32")
