#include <gp4/gp4.h>
#include <gp4/x87.h>

// Appends one sample point: x is taken as unsigned, the raw value is converted according to the
// channel type code (sign/width of the raw value and a scale constant) and both are stored as floats.
// Also tracks the minimum and maximum raw value seen.
// FUNCTION: GP4 0x004fe530
void __stdcall FUN_004fe530(uint32_t x, uint32_t raw, const uint32_t* typeCode) {
    gp4::x87::Ext value = gp4::x87::ext_i64((int64_t)(uint64_t)raw);
    GP4_GLOBAL(uint32_t, 0x00abbc80) = x;
    if (raw < GP4_GLOBAL(uint32_t, 0x00abbc84)) {
        GP4_GLOBAL(uint32_t, 0x00abbc84) = raw;
    }
    if (raw > GP4_GLOBAL(uint32_t, 0x00abbc88)) {
        GP4_GLOBAL(uint32_t, 0x00abbc88) = raw;
    }
    uint32_t type = *typeCode;
    if (type == 2) {
        value = value * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0fc0));
    } else if (type == 4) {
        value = gp4::x87::ext_i32((int16_t)raw) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0fbc));
    } else if (type == 8) {
        value = value * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0fb8));
    } else if (type == 9) {
        value = value * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0fb8));
    } else if (type >= 0xb && type <= 0xe) {
        value = gp4::x87::ext_i32((int32_t)(raw & 0xff)) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0fb4));
    } else if (type >= 0xf && type <= 0x12) {
        value = gp4::x87::ext_i32((int32_t)(raw & 0xff)) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0fb0));
    } else if (type >= 0x13 && type <= 0x16) {
        value = value * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0fac));
    } else if (type >= 0x17) {
        value = gp4::x87::ext_i32((int8_t)raw);
    }
    gp4::x87::Ext position = gp4::x87::ext_i64((int64_t)(uint64_t)x);
    int32_t index = GP4_GLOBAL(int32_t, 0x00abbc74) + 1;
    GP4_GLOBAL(int32_t, 0x00abbc74) = index;
    GP4_ARRAY(float, 0x00aaf8ec)[index] = gp4::x87::narrow_f32(position);
    GP4_ARRAY(float, 0x00aa359c)[index] = gp4::x87::narrow_f32(value);
}
GP4_IMPL(0x004fe530, FUN_004fe530, "stdcall(u32, u32, ptr[8]:{0:u32[0..26]}) -> void; globals=fuzz:i32; gfields={0x00abbc74:u32[0..12000]}")
