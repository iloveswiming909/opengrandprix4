#include <gp4/gp4.h>

// FUNCTION: GP4 0x00483830
int32_t __stdcall SmoothCloudDensityMapToroidal(uint8_t* pixels, int32_t height, int32_t width) {
    uint8_t buf[0x40000];

    for (int32_t row = 0; row < height; ++row) {
        for (int32_t col = 0; col < width; ++col) {
            buf[row * 0x200 + col] = pixels[row * width + col];
        }
    }

    uint8_t* out = pixels;
    for (int32_t row = 0; row < height; ++row) {
        int32_t prevRow = (row == 0) ? height - 1 : row - 1;
        int32_t nextRow = (row == height - 1) ? 0 : row + 1;
        for (int32_t col = 0; col < width; ++col) {
            int32_t prevCol = (col == 0) ? width - 1 : col - 1;
            int32_t nextCol = (col == width - 1) ? 0 : col + 1;
            uint32_t sum =
                buf[prevRow * 0x200 + prevCol] +
                buf[nextRow * 0x200 + prevCol] +
                buf[prevRow * 0x200 + nextCol] +
                buf[nextRow * 0x200 + nextCol] +
                2u * (buf[prevRow * 0x200 + col] +
                      buf[nextRow * 0x200 + col] +
                      buf[row * 0x200 + prevCol] +
                      buf[row * 0x200 + nextCol]) +
                4u * buf[row * 0x200 + col];
            *out++ = static_cast<uint8_t>(sum >> 4);
        }
    }

    return 1;
}
GP4_IMPL(0x00483830, SmoothCloudDensityMapToroidal, "stdcall(ptr[0x100]:bytes, i32[0..2], i32[0..2]) -> i32")
