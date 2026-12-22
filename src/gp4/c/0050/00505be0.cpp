#include <gp4/gp4.h>

// FUNCTION: GP4 0x00505be0
int32_t __cdecl FUN_00505be0(uint32_t width, uint32_t height, uint32_t colorBits) {
    GP4_GLOBAL(uint32_t, 0x007a8ea2) = width;
    GP4_GLOBAL(uint32_t, 0x007a8ea6) = height;
    GP4_GLOBAL(uint32_t, 0x00abc118) = width;
    GP4_GLOBAL(uint32_t, 0x00abc11c) = height;

    bool is565 = (colorBits == 0x17);

    if (colorBits == 0x14 || colorBits == 0x15 || colorBits == 0x16) {
        if (width == 0x280) {
            if (height == 0x1e0) {
                GP4_GLOBAL(uint32_t, 0x007ad87c) = 0;
            }
        } else if (width == 0x320) {
            if (height == 0x258) {
                GP4_GLOBAL(uint32_t, 0x007ad87c) = 1;
            }
        } else if (width == 0x400) {
            if (height == 0x300) {
                GP4_GLOBAL(uint32_t, 0x007ad87c) = 2;
            }
        } else if (width == 0x500) {
            if (height == 0x400) {
                GP4_GLOBAL(uint32_t, 0x007ad87c) = 3;
            }
        } else if (width == 0x640) {
            if (height == 0x4b0) {
                GP4_GLOBAL(uint32_t, 0x007ad87c) = 4;
            }
        }
    } else {
        if (width == 0x280) {
            if (height == 0x1e0) {
                GP4_GLOBAL(uint32_t, 0x007ad87c) = 5;
            }
        } else if (width == 0x320) {
            if (height == 0x258) {
                GP4_GLOBAL(uint32_t, 0x007ad87c) = 6;
            }
        }
    }

    uint8_t* entry = (uint8_t*)0x066b9d0;
    do {
        *entry = 1;
        entry += 0x24;
    } while (entry < (uint8_t*)0x066bacc);

    if (is565) {
        GP4_GLOBAL(uint8_t, 0x00ae6740) = 0;
        GP4_GLOBAL(uint32_t, 0x00ae6698) = 1;
    } else {
        GP4_GLOBAL(uint8_t, 0x00ae6740) = 1;
        GP4_GLOBAL(uint32_t, 0x00ae6698) = 0;
    }

    uint32_t windowed = GP4_GLOBAL(uint32_t, 0x00a6fe68);
    if (windowed == 0) {
        GP4_GLOBAL(uint32_t, 0x0066b9b4) = 1;
        GP4_GLOBAL(uint32_t, 0x0066b9b8) = 1;
    } else {
        GP4_GLOBAL(uint32_t, 0x0066b9b4) = 0;
        GP4_GLOBAL(uint32_t, 0x0066b9b8) = 0;
    }
    return 1;
}
GP4_IMPL(0x00505be0, FUN_00505be0, "cdecl(u32{0x280,0x320,0x400,0x500,0x640}, u32{0x1e0,0x258,0x300,0x400,0x4b0}, u32{0x14,0x15,0x16,0x17}) -> i32; gfields={0x007a8ea2:u32, 0x007a8ea6:u32, 0x00abc118:u32, 0x00abc11c:u32, 0x007ad87c:u32, 0x00ae6740:u8, 0x00ae6698:u32, 0x00a6fe68:u32{=0,1}, 0x0066b9b4:u32, 0x0066b9b8:u32}; seed=1")
