#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0045e1d0 {
    uint8_t Unknown00[0x108];
    int32_t Stride108;
    uint32_t Size10c;
    uint8_t* Cells110;
};
#pragma pack(pop)

// Finds a free block of 32x32 cells in the square occupancy grid, marks it used and writes its
// position. al is 1 on success; the upper bits are whatever the original leaves in eax.
// FUNCTION: GP4 0x0045e1d0
uint32_t __fastcall FUN_0045e1d0(Unknown_0045e1d0* self, void* /*edx*/, uint32_t width, uint32_t height,
                                 uint32_t* outX, uint32_t* outY) {
    uint32_t wide = (width + 0x1f) >> 5;
    uint32_t high = (height + 0x1f) >> 5;
    uint32_t size = self->Size10c;
    for (uint32_t y = 0; y < size; y++) {
        uint32_t x = 0;
        do {
            bool free = true;
            uint32_t end = wide + x;
            for (uint32_t i = x; i < end && free; i++) {
                for (uint32_t j = y; free && j < y + high; j++) {
                    if (self->Cells110[self->Stride108 * j + i] != 0) {
                        free = false;
                    }
                }
            }
            if (free) {
                *outX = x << 5;
                *outY = y << 5;
                uint32_t last = wide;
                for (uint32_t i = x; i < x + wide; i++) {
                    uint32_t j;
                    for (j = y; j < y + high; j++) {
                        self->Cells110[self->Stride108 * j + i] = 1;
                    }
                    last = j;
                }
                return (last & 0xffffff00) | 1;
            }
            size = self->Size10c;
            x++;
        } while (x < size);
    }
    return size & 0xffffff00;
}
GP4_IMPL(0x0045e1d0, FUN_0045e1d0, "thiscall(ptr[0x120]:{0x108:u32{=8}, 0x10c:u32[0..8], 0x110:ptr[0x100]:u8{=0,0,0,0,0,1}}, u32[0..200], u32[0..200], ptr[8]:bytes, ptr[8]:bytes) -> i32")
