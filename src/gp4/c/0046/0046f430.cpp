#include <gp4/gp4.h>

// Lower-cases the zero-terminated string in place: every character from 'A' to 'Z' gets 0x20 added.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046f430
void __cdecl Str_ToLowerAscii(char* text) {
    char* p = text;
    while (*p != 0) {
        char c = *p;
        if (c >= 'A' && c <= 'Z') {
            *p = static_cast<char>(c + 0x20);
        }
        p++;
    }
}
GP4_IMPL(0x0046f430, Str_ToLowerAscii, "cdecl(ptr[0x40]:u8{0,0x41,0x5a,0x40,0x5b,0x61,0x80,0xc1,0x20}) -> void")
