#include <gp4/gp4.h>

static void copyStr(char* dst, const char* src) {
    int i = 0;
    char c;
    do {
        c = src[i];
        dst[i] = c;
        i++;
    } while (c != 0);
}

// FUNCTION: GP4 0x004acb50
void __cdecl Display_SelectStatusText(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    GP4_GLOBAL(uint32_t, 0x00a64f3c) = a;
    GP4_GLOBAL(uint32_t, 0x00a64f40) = b;
    GP4_GLOBAL(uint32_t, 0x00a64f38) = c;
    GP4_GLOBAL(uint32_t, 0x00a64f44) = d;
    GP4_GLOBAL(uint32_t, 0x00a64f48) = e;
    GP4_GLOBAL(uint32_t, 0x00a64f4c) = 2;
    GP4_GLOBAL(uint32_t, 0x00a65f44) = 0;
    copyStr(&GP4_GLOBAL(char, 0x00a65a44), "TEXT_LOSTCONTROLLER");
    copyStr(&GP4_GLOBAL(char, 0x00a65b44), "TEXT_BADGAMEDISC");
    copyStr(&GP4_GLOBAL(char, 0x00a65c44), "TEXT_XBOXPAUSED");
    copyStr(&GP4_GLOBAL(char, 0x00a65d44), "TEXT_START");
    copyStr(&GP4_GLOBAL(char, 0x00a65e44), "TEXT_XBOXPAUSED_NEW");
    uint32_t i = 0;
    uint32_t off = 0;
    do {
        GP4_GLOBAL(uint32_t, 0x00a64f54 + off) = 0xffffffff;
        GP4_GLOBAL(uint32_t, 0x00a65160 + off) = 0;
        GP4_GLOBAL(uint32_t, 0x00a6515c + off) = i;
        GP4_GLOBAL(uint8_t, 0x00a65178 + off) = 0;
        off += 0x230;
        i++;
    } while (off < 0xaf0);
    GP4_GLOBAL(uint32_t, 0x00a65f48) = 0xffffffff;
    GP4_GLOBAL(uint32_t, 0x00a66154) = 0;
}
GP4_IMPL(0x004acb50, Display_SelectStatusText, "cdecl(u32, u32, u32, u32, u32) -> void")
