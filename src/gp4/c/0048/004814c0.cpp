#include <gp4/gp4.h>

// Clears the six flag bytes at 0x00a4b430..35 of the 0x218-byte record selected by the index at
// 0x00a4df50, then sets flag byte 0 of record 0 (or, when the byte 0x007c2e6c is set, of the record
// numbered by the dword 0x00645950 minus one). Leaves eax = 33 * index, ecx = 67 * index, and edx =
// 0x00645950 when the byte is set (otherwise edx is untouched).
// FUNCTION: GP4 0x004814c0
void __cdecl FUN_004814c0(gp4::Regs* r) {
    uint8_t* flags = &GP4_ARRAY(uint8_t, 0x00a4b430)[GP4_GLOBAL(int, 0x00a4df50) * 0x218];
    flags[0] = 0;
    flags[1] = 0;
    flags[2] = 0;
    flags[3] = 0;
    flags[4] = 0;
    flags[5] = 0;
    int index = 0;
    if (GP4_GLOBAL(uint8_t, 0x007c2e6c) != 0) {
        uint32_t view = GP4_GLOBAL(uint32_t, 0x00645950);
        r->edx = view;
        index = (int)view - 1;
    }
    GP4_ARRAY(uint8_t, 0x00a4b430)[index * 0x218] = 1;
    r->eax = (uint32_t)(index * 33);
    r->ecx = (uint32_t)(index * 67);
}
GP4_IMPL(0x004814c0, FUN_004814c0, "regs(edx:u32) -> (eax, ecx, edx); gfields={0x00a4df50:i32[0..19], 0x00645950:i32[1..20], 0x007c2e6c:u8{=0,1}}")
