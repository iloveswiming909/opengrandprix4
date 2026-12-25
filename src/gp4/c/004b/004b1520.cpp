#include <gp4/gp4.h>

static __declspec(noinline) int FilterBody004b1520(const uint8_t* src, int width, int height, uint8_t* dst)
{
    const uint32_t pitch = (uint32_t)width * 4u;
    const uint32_t count = (uint32_t)width;

    for (uint32_t x = 0; x != count; ++x) {
        dst[x * 4u + 0u] = src[x * 4u + 0u];
        dst[x * 4u + 1u] = src[x * 4u + 1u];
        dst[x * 4u + 2u] = src[x * 4u + 2u];
    }

    const uint32_t rows = (uint32_t)height - 2u;
    for (uint32_t row = 0; row != rows; ++row) {
        const int32_t y = (int32_t)row + 1;
        for (uint32_t xu = 0; xu != count; ++xu) {
            const int32_t x = (int32_t)xu;
            const int32_t centre = (y * width + x) * 4;
            for (int32_t channel = 0; channel != 3; ++channel) {
                uint32_t sum = 0;
                for (int32_t dy = -1; dy != 2; ++dy) {
                    for (int32_t dx = -1; dx != 2; ++dx) {
                        if (dy != 0 || dx != 0) {
                            sum += src[centre + ((dy * width + dx) * 4) + channel];
                        }
                    }
                }
                dst[centre + channel] = (uint8_t)(sum >> 3);
            }
        }
    }

    if (width == 0) {
        return 0;
    }

    const int32_t lastRow = height - 1;
    for (uint32_t x = 0; x != count; ++x) {
        const int32_t at = (lastRow * width + (int32_t)x) * 4;
        dst[at + 0] = src[at + 0];
        dst[at + 1] = src[at + 1];
        dst[at + 2] = src[at + 2];
    }

    const int32_t last = (lastRow * width + width - 1) * 4;
    return (int)((pitch & 0xffffff00u) | (uint32_t)src[last + 2]);
}

static __declspec(noinline) void WriteArgs004b1520(const uint8_t** srcSlot, int* heightSlot, uint8_t** dstSlot,
                                                   const uint8_t* srcValue, int heightValue, uint8_t* dstValue)
{
    *srcSlot = srcValue;
    *heightSlot = heightValue;
    *dstSlot = dstValue;
}

// FUNCTION: GP4 0x004b1520
int __cdecl FUN_004b1520(const uint8_t* src, int width, int height, uint8_t* dst)
{
    const int result = FilterBody004b1520(src, width, height, dst);

    const uint8_t* srcValue = src + 2;
    int heightValue = height;
    uint8_t* dstValue = dst;
    if (width != 0) {
        srcValue = src + ((height - 1) * width) * 4 + 2;
        if (height != 2) {
            const int32_t pixel = (height - 2) * width + 1;
            heightValue = (int32_t)src + pixel * 4 + 1;
            dstValue = (uint8_t*)((int32_t)src + pixel * 4 + 2);
        }
    }
    WriteArgs004b1520(&src, &height, &dst, srcValue, heightValue, dstValue);
    return result;
}
GP4_IMPL(0x004b1520, FUN_004b1520, "cdecl(u32{=0x004b1520}, i32[1..8], i32[2..8], ptr[0x400]:bytes) -> i32")
