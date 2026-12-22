#include <gp4/gp4.h>

#define g_nInitStepStackDepth GP4_GLOBAL(uint32_t, 0x00a05c34)

// Builds a padded text line in local buffers (count in 0x00a05c34 spaces after the first character of the string at
// 0x009fb2d4, plus the word at 0x0063f8c8) and decrements the count; nothing leaves the function but the counter.
// The caller-visible scratch registers: eax = 0, ecx = -2 - strlen(line), edx = count with its low word replaced
// by the word at 0x0063f8c8 (both untouched when the count is already zero).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nInitStepStackDepth.
// FUNCTION: GP4 0x0046b110
void __cdecl InitStep_Leave(gp4::Regs* r) {
    r->eax = 0;
    if (g_nInitStepStackDepth != 0) {
        char text[0x100];
        char line[0x40];
        g_nInitStepStackDepth = g_nInitStepStackDepth - 1;
        gp4::cdecl_<0x005dba30, int32_t>(text, GP4_ARRAY(const char, 0x009fb2d4), 0xff);
        text[0xff] = 0;
        line[0] = GP4_ARRAY(const char, 0x009fb2d4)[0];
        for (int i = 1; i < 0x40; i++) {
            line[i] = 0;
        }
        for (uint32_t i = 0; i < g_nInitStepStackDepth && i < 0x3d; i++) {
            line[i] = ' ';
            line[i + 1] = 0;
        }
        uint32_t len = 0;
        while (line[len] != 0) {
            len++;
        }
        uint16_t word = GP4_GLOBAL(uint16_t, 0x0063f8c8);
        *reinterpret_cast<uint16_t*>(line + len) = word;
        r->ecx = 0u - 2u - len;
        r->edx = (g_nInitStepStackDepth & 0xffff0000u) | word;
    }
}
GP4_IMPL(0x0046b110, InitStep_Leave, "regs(ecx:u32, edx:u32) -> (eax, ecx, edx); globals=fuzz:i32; gfields={0x00a05c34:u32[0..0x50]}")
