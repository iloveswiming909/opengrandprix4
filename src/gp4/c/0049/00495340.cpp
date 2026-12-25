#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define DAT_005f04e4 GP4_GLOBAL(float, 0x005f04e4)
#define DAT_005f0514 GP4_GLOBAL(float, 0x005f0514)
#define DAT_005f051c GP4_GLOBAL(float, 0x005f051c)
#define DAT_00a50b08 GP4_ARRAY(int16_t, 0x00a50b08)
#define DAT_00a50d08 GP4_ARRAY(int16_t, 0x00a50d08)
#define DAT_00a50f08 GP4_ARRAY(int16_t, 0x00a50f08)
#define DAT_00a663d8 GP4_GLOBAL(uint32_t, 0x00a663d8)
#define DAT_00a663dc GP4_GLOBAL(uint32_t, 0x00a663dc)
#define DAT_00a663e4 GP4_GLOBAL(uint32_t, 0x00a663e4)
#define DAT_00a663e8 GP4_GLOBAL(uint32_t, 0x00a663e8)
#define DAT_00a663f0 GP4_GLOBAL(uint32_t, 0x00a663f0)
#define DAT_00a663f4 GP4_GLOBAL(uint32_t, 0x00a663f4)
#define DAT_00a663fc GP4_GLOBAL(uint32_t, 0x00a663fc)
#define DAT_00a66400 GP4_GLOBAL(uint32_t, 0x00a66400)
#define DAT_00a66404 GP4_GLOBAL(uint32_t, 0x00a66404)
#define DAT_00a66408 GP4_GLOBAL(uint32_t, 0x00a66408)
#define DAT_00a6640c GP4_GLOBAL(uint32_t, 0x00a6640c)
#define DAT_00a66410 GP4_GLOBAL(uint32_t, 0x00a66410)
#define DAT_00a66414 GP4_GLOBAL(uint32_t, 0x00a66414)
#define DAT_00a66418 GP4_GLOBAL(uint32_t, 0x00a66418)
#define DAT_00a6641c GP4_GLOBAL(uint32_t, 0x00a6641c)
#define DAT_00a66420 GP4_GLOBAL(uint32_t, 0x00a66420)
#define DAT_00a66424 GP4_GLOBAL(uint32_t, 0x00a66424)

namespace x = gp4::x87;

// (value - offset), as an 80-bit x87 value
static __forceinline x::Ext Offset(uint32_t value) {
    return x::ext_i64(static_cast<int64_t>(value)) - x::ext_f32(DAT_005f051c);
}

static __forceinline float Exponent(uint32_t value, float scale) {
    return x::narrow_f32(Offset(value) * x::ext_f32(scale) * x::ext_f32(DAT_005f04e4));
}

static __forceinline float Level(uint32_t value) {
    return x::narrow_f32(Offset(value) * x::ext_f32(DAT_005f04e4));
}

// 256-entry curve: (pow(i * step, exponent) * range + base) * top, clamped, truncated.
// The inputs are references into the argument slots; pow ignores ecx, which keeps those slots live.
static __forceinline void BuildRamp(int16_t* table, const float& exponent, const float& base, const float& range,
                                    const float* slots) {
    uint32_t i = 0;
    do {
        gp4::Regs c{};
        c.ecx = reinterpret_cast<uint32_t>(slots);
        c.st_in = 2;
        x::set_in_st(c, 0, x::ext_f32(exponent));
        x::set_in_st(c, 1, x::ext_i64(static_cast<int64_t>(i)) * x::ext_f32(DAT_005f0514));
        c.st_out = 1;
        gp4::call_regs(0x005dbcd0, c);
        x::Ext v = (x::out_st(c, 0) * x::ext_f32(range) + x::ext_f32(base)) * x::ext_f32(DAT_005f0448);
        if ((x::fcom(x::ext_f32(DAT_005f0420), v) & 0x4100) == 0)
            v = x::ext_f32(DAT_005f0420);
        else if ((x::fcom(x::ext_f32(DAT_005f0448), v) & 0x500) == 0x100)
            v = x::ext_f32(DAT_005f0448);
        gp4::Regs t{};
        t.st_in = 1;
        x::set_in_st(t, 0, v);
        gp4::call_regs(0x005daabc, t);
        table[i] = static_cast<int16_t>(t.eax);
        i++;
    } while (i < 0x100);
}

// Builds the three 256-entry colour ramps (0x00a50b08, 0x00a50d08, 0x00a50f08) from the settings at 0x00a663d8.
// FUNCTION: GP4 0x00495340
void __cdecl FUN_00495340(uint8_t flag, float top0, float top1, float top2, float gamma) {
    if (DAT_00a663d8 == 0) return;
    uint32_t mode = DAT_00a66400 & 0x7f;
    if (mode == 0) return;
    // The original keeps its working floats in the argument slots, which the caller can see.
    float* slot = reinterpret_cast<float*>(&flag);
    float& base = slot[0];
    float& slot1 = slot[1];
    float& slot2 = slot[2];
    float& slot4 = slot[4];
    bool direct = mode == 1;
    if (!direct) direct = *reinterpret_cast<uint8_t*>(&flag) != 0 && mode == 2;
    slot4 = x::narrow_f32(x::ext_f32(DAT_005f0428) / x::ext_f32(slot4));
    if (!direct) {
        float e = Exponent(DAT_00a663e4, slot4);
        base = Level(DAT_00a663dc);
        slot1 = x::narrow_f32(x::ext_f32(slot1) - x::ext_f32(base));
        BuildRamp(DAT_00a50b08, e, base, slot1, slot);
        slot1 = Exponent(DAT_00a663f0, slot4);
        base = Level(DAT_00a663e8);
        slot2 = x::narrow_f32(x::ext_f32(slot2) - x::ext_f32(base));
        BuildRamp(DAT_00a50d08, slot1, base, slot2, slot);
        slot4 = Exponent(DAT_00a663fc, slot4);
        base = Level(DAT_00a663f4);
        slot1 = x::narrow_f32(x::ext_f32(slot[3]) - x::ext_f32(base));
        BuildRamp(DAT_00a50f08, slot4, base, slot1, slot);
    } else {
        slot1 = Exponent(DAT_00a6640c, slot4);
        x::Ext top = Offset(DAT_00a66408) * x::ext_f32(DAT_005f04e4);
        base = Level(DAT_00a66404);
        slot2 = x::narrow_f32(top - x::ext_f32(base));
        BuildRamp(DAT_00a50b08, slot1, base, slot2, slot);
        slot1 = Exponent(DAT_00a66418, slot4);
        top = Offset(DAT_00a66414) * x::ext_f32(DAT_005f04e4);
        base = Level(DAT_00a66410);
        slot2 = x::narrow_f32(top - x::ext_f32(base));
        BuildRamp(DAT_00a50d08, slot1, base, slot2, slot);
        slot4 = Exponent(DAT_00a66424, slot4);
        top = Offset(DAT_00a66420) * x::ext_f32(DAT_005f04e4);
        base = Level(DAT_00a6641c);
        slot1 = x::narrow_f32(top - x::ext_f32(base));
        BuildRamp(DAT_00a50f08, slot4, base, slot1, slot);
    }
}
GP4_IMPL(0x00495340, FUN_00495340, "cdecl(i32{=0,1,0x100}, f32{=1.0,0.5,0.0,1.5,-0.25}, f32{=1.0,0.75,0.0,2.0}, f32{=1.0,0.25,-1.0,1.25}, f32{=1.0,0.5,2.0,0.8}) -> void; gfields={0x00a663d8:u32{=0,1,1,1}, 0x00a66400:u32{=0,1,2,3,0x80,0x81,0x82,4}, 0x00a663dc:u32[0..255], 0x00a663e4:u32[0..255], 0x00a663e8:u32[0..255], 0x00a663f0:u32[0..255], 0x00a663f4:u32[0..255], 0x00a663fc:u32[0..255], 0x00a66404:u32[0..255], 0x00a66408:u32[0..255], 0x00a6640c:u32[0..255], 0x00a66410:u32[0..255], 0x00a66414:u32[0..255], 0x00a66418:u32[0..255], 0x00a6641c:u32[0..255], 0x00a66420:u32[0..255], 0x00a66424:u32[0..255]}; wall=1800")
