#include <gp4/gp4.h>

// Byte k of the result is the sum of three product-table bytes T[(half[i] << 8) | row_k[i]].
static inline uint8_t sum3(const uint8_t* lo) {
    const uint8_t* table = GP4_ARRAY(const uint8_t, 0x0096a3d8);
    const uint8_t* hi = GP4_ARRAY(const uint8_t, 0x009e1713);
    return static_cast<uint8_t>(table[(hi[0] << 8) | lo[0]] + table[(hi[1] << 8) | lo[1]] +
                                table[(hi[2] << 8) | lo[2]]);
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Stores the object-space half vector bytes, or the override dword when it is not -1
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0050b0c8
void __cdecl Light_Dead_HalfVecToObjectSpace() {
    uint8_t* out = GP4_ARRAY(uint8_t, 0x009e164c);
    if (GP4_GLOBAL(int32_t, 0x00933ac4) != -1) {
        const uint32_t value = GP4_GLOBAL(uint32_t, 0x00933ac4);
        out[0] = static_cast<uint8_t>(value);
        out[1] = static_cast<uint8_t>(value >> 8);
        out[2] = static_cast<uint8_t>(value >> 16);
    } else {
        const uint8_t* matrix = GP4_ARRAY(const uint8_t, 0x009e165c);
        out[0] = sum3(matrix);
        out[1] = sum3(matrix + 3);
        out[2] = sum3(matrix + 6);
    }
}
GP4_IMPL(0x0050b0c8, Light_Dead_HalfVecToObjectSpace, "cdecl() -> void; globals=fuzz:i32; gfields={0x00933ac4:u32{=0xffffffff,0x00a1b2c3}, 0x0096a3d8*4096/4:u32, 0x0096e3d8*4096/4:u32, 0x009723d8*4096/4:u32, 0x009763d8*4096/4:u32}")
