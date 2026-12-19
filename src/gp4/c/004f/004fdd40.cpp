#include <gp4/gp4.h>

// Copies `src` into `dst` for at most `count` source characters, translating text control codes.
// With `raw` == 0: '\n' becomes ' ', codes 0x0e/0x0f/0x12/0x13 skip one extra byte, 0x10 skips three
// extra bytes, other codes 1..0x13 are dropped. Then (and always when `raw` != 0): 0x14 -> ' ',
// 0x15 -> '-', 0x16..0x1f -> +0x1a. The result is terminated like FUN_004fdcf0.
// FUNCTION: GP4 0x004fdd40
void __stdcall FUN_004fdd40(const char* src, char* dst, int count, char raw) {
    char c = *src;
    while (c != '\0') {
        if (count == 0) {
            dst[-1] = '\0';
            return;
        }
        bool write = true;
        if (raw == 0) {
            if (c == '\n') {
                c = ' ';
                goto store;
            }
            if (c == 0x0e || c == 0x0f || c == 0x12 || c == 0x13) {
                src += 2;
                write = false;
            } else if (c == 0x10) {
                src += 4;
                write = false;
            } else if (c > 0 && c < 0x14) {
                write = false;
            }
        }
        if (write) {
            if (c == 0x14) {
                c = ' ';
            } else if (c == 0x15) {
                c = '-';
            } else if (c >= 0x16 && c < 0x20) {
                c = c + 0x1a;
            }
        store:
            *dst = c;
            dst++;
        }
        src++;
        count--;
        c = *src;
    }
    if (count != 0) {
        *dst = '\0';
        return;
    }
    dst[-1] = '\0';
}
GP4_IMPL(0x004fdd40, FUN_004fdd40, "stdcall(ptr[0x40]:u8{=0,0x0a,0x01,0x0e,0x10,0x12,0x14,0x15,0x16,0x1f,0x20,0x41,0x7f,0x80,0xff}, ptr[0x80]:bytes, i32[1..0x20], u8{=0,1}) -> void")
