#include <gp4/gp4.h>

// Tiles a size x size byte map (stride 0x200 in a local copy) up to 2*size x 2*size, writing
// the doubled map back over the buffer. Same shape as the smoothing routine at 0x00483380.
// FUNCTION: GP4 0x004835b0
int __stdcall FUN_004835b0(uint8_t* map, int size) {
    uint8_t buf[0x200][0x200];
    uint8_t* src = map;
    if (size > 0) {
        uint8_t* line = buf[0];
        int n = size;
        do {
            for (int i = 0; i < size; i++) line[i] = src[i];
            src += size;
            line += 0x200;
        } while (--n != 0);
    }
    uint8_t* dst = map;
    int n2 = size * 2;
    for (int r = 0; r < n2; r++) {
        for (int c = 0; c < n2; c++) {
            *dst++ = buf[(r / 2) % size][(c / 2) % size];
        }
    }
    return 1;
}
GP4_IMPL(0x004835b0, FUN_004835b0, "stdcall(ptr[0x400]:bytes, i32{=16}) -> i32")
