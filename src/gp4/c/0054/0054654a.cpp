#include <gp4/gp4.h>
#include <gp4/flags.h>

// Copies the bytes of a text string (everything >= 0x14, i.e. up to the first control byte or
// NUL, which is not copied) into a text/frame buffer: destination = base pointer 0x831568 + x +
// y * row pitch 0xb1bf40. eax, esi and edi are saved and restored, so the callers find eax as it was on
// entry; the flags are those of comparing the terminating byte with 0x14.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054654a
void __cdecl PrintFile_PutTextLeft_Stack(gp4::Regs* r, int x, int y, const uint8_t* text) {
    uint8_t* dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(
        static_cast<uint32_t>(y * GP4_GLOBAL(int, 0x00b1bf40) + x + GP4_GLOBAL(int, 0x00831568))));
    while (*text >= 0x14u) {
        *dst++ = *text++;
    }
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(*text, 0x14u));
}
GP4_IMPL(0x0054654a, PrintFile_PutTextLeft_Stack, "regs(eax:u32, arg0:i32[0..64], arg1:i32[0..8], arg2:ptr[0x200]:bytes) -> (eax, cf, pf, af, zf, sf, of); pop=12; globals=fuzz:i32+layout=surf_0054654a")
