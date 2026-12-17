#include <gp4/gp4.h>
#include <gp4/x87.h>

// Stores value into slot `index`, then finds the band it falls into in the threshold table
// (0x00a4d5ec, rows of 5 floats) for the group of that index: byte at +0xe4+index gets the band, and
// the float at +0x100+index*4 gets 1.0f (or the value itself when the group has fewer than 2 bands).
// FUNCTION: GP4 0x004874a0
void __fastcall FUN_004874a0(uint8_t* self, void* /*edx*/, uint32_t index, float value) {
    *reinterpret_cast<float*>(self + 0x30 + index * 4) = value;
    uint32_t group = GP4_ARRAY(uint8_t, 0x006444d0)[index * 4];
    uint32_t count = GP4_ARRAY(uint32_t, 0x00644294)[group];
    if (count < 2) {
        self[index + 0xe4] = 0;
        *reinterpret_cast<float*>(self + 0x100 + index * 4) = value;
        return;
    }
    int32_t band = static_cast<int32_t>(count) - 1;
    const float* p = &GP4_ARRAY(float, 0x00a4d5ec)[band + group * 5];
    while (band != 0 && !(value < *p)) {
        --band;
        --p;
    }
    self[index + 0xe4] = static_cast<uint8_t>(band);
    *reinterpret_cast<uint32_t*>(self + 0x100 + index * 4) = 0x3f800000;
}
GP4_IMPL(0x004874a0, FUN_004874a0, "thiscall(ptr[0x200]:bytes, i32[0..3], f32[-2..2]) -> void")
