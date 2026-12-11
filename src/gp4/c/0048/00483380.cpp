#include <gp4/gp4.h>
#include <gp4/x87.h>

// Smooths a rows x cols byte map in place with a wrapping 3x3 kernel (corners 1, edges 2,
// centre 4, /16) and adds +-2 of hashed noise per cell (integer noise hash r + 57*c).
// FUNCTION: GP4 0x00483380
int __stdcall FUN_00483380(uint8_t* map, int rows, int cols) {
    uint8_t buf[0x200][0x200];
    uint8_t* src = map;
    if (rows > 0) {
        uint8_t* line = buf[0];
        int n = rows;
        do {
            if (cols > 0) {
                for (int i = 0; i < cols; i++) line[i] = src[i];
                src += cols;
            }
            line += 0x200;
        } while (--n != 0);
    }
    uint8_t* dst = map;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int up = r != 0 ? r - 1 : rows - 1;
            int down = r == rows - 1 ? 0 : r + 1;
            int left = c != 0 ? c - 1 : cols - 1;
            int right = c == cols - 1 ? 0 : c + 1;
            uint16_t w[9];
            w[0] = buf[up][left];
            w[1] = buf[down][left];
            w[2] = buf[up][right];
            w[3] = buf[down][right];
            w[4] = buf[up][c];
            w[5] = buf[down][c];
            w[6] = buf[r][left];
            w[7] = buf[r][right];
            w[8] = buf[r][c];
            uint32_t sum = 0;
            for (int i = 0; i < 9; i++) {
                uint32_t v = w[i];
                if (i >= 4 && i <= 7) v += v;
                if (i == 8) v <<= 2;
                sum += v & 0xffff;
            }
            sum >>= 4;
            uint32_t h = (uint32_t)(r + c * 57);
            h ^= h << 13;
            int32_t t = (int32_t)(((h * h * 0x3d73 + 0xc0ae5) * h + 0xd208dd0d) & 0x7fffffff);
            gp4::x87::Ext f = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428)) -
                              gp4::x87::ext_i32(t) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0920));
            if ((gp4::x87::fcom(f, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x0500) == 0x0100)
                f = f * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f06b0));
            if (gp4::x87::fcom(f, gp4::x87::ext(GP4_GLOBAL(double, 0x005f07c8))) & 0x4100)
                sum -= 2;
            else
                sum += 2;
            *dst++ = (uint8_t)sum;
        }
    }
    return 1;
}
GP4_IMPL(0x00483380, FUN_00483380, "stdcall(ptr[0x60]:bytes, i32[0..8], i32[0..8]) -> i32")
// shape: _chkstk 0x5dd520 is compiler-implied (lead gate rule)
