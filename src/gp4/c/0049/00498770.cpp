#include <gp4/gp4.h>
#include <gp4/x87.h>

namespace {
using gp4::x87::Ext;

// __ftol (CRT, excluded) at 0x005daabc: truncates st0 and returns the low dword in eax.
int32_t ftol(const Ext& v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// CRT pow (excluded) at 0x005dbcd0: st0 = exponent, st1 = base.
Ext crt_pow(const Ext& base, const Ext& exponent) {
    gp4::Regs c{};
    c.st_in = 2;
    c.st_out = 1;
    gp4::x87::set_in_st(c, 0, exponent);
    gp4::x87::set_in_st(c, 1, base);
    gp4::call_regs(0x005dbcd0, c);
    return gp4::x87::out_st(c, 0);
}

// Builds one 256-entry 16-bit curve from a {minimum, maximum, gamma} triple of raw settings.
__forceinline void build_curve(uint32_t raw_gamma, uint32_t raw_max, uint32_t raw_min,
                               float inverse_level, uint16_t* table) {
    using namespace gp4::x87;
    const float gamma = narrow_f32((ext_i64(static_cast<int64_t>(raw_gamma)) -
                                    ext_f32(GP4_GLOBAL(float, 0x005f051c))) *
                                   ext_f32(inverse_level) * ext_f32(GP4_GLOBAL(float, 0x005f04e4)));
    const Ext top = (ext_i64(static_cast<int64_t>(raw_max)) - ext_f32(GP4_GLOBAL(float, 0x005f051c))) *
                    ext_f32(GP4_GLOBAL(float, 0x005f04e4));
    const float bottom = narrow_f32(
        (ext_i64(static_cast<int64_t>(raw_min)) - ext_f32(GP4_GLOBAL(float, 0x005f051c))) *
        ext_f32(GP4_GLOBAL(float, 0x005f04e4)));
    const float range = narrow_f32(top - ext_f32(bottom));
    uint32_t i = 0;
    do {
        const Ext x = ext_i64(static_cast<int64_t>(i)) * ext_f32(GP4_GLOBAL(float, 0x005f0514));
        Ext v = (crt_pow(x, ext_f32(gamma)) * ext_f32(range) + ext_f32(bottom)) *
                ext_f32(GP4_GLOBAL(float, 0x005f0448));
        if ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0420)), v) & 0x4100) != 0 &&
            (fcom(ext_f32(GP4_GLOBAL(float, 0x005f0448)), v) & 0x500) == 0x100) {
            v = ext_f32(GP4_GLOBAL(float, 0x005f0448));
        } else if ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0420)), v) & 0x4100) == 0) {
            v = ext_f32(GP4_GLOBAL(float, 0x005f0420));
        }
        table[i] = static_cast<uint16_t>(ftol(v));
        i++;
    } while (i < 0x100);
}

// Level while the current fade runs: from the level it started at towards the target.
__forceinline int8_t fade_level(uint32_t now_lo, int32_t now_hi, uint32_t start_lo,
                                float duration, int8_t target) {
    using namespace gp4::x87;
    uint32_t elapsed = now_lo - start_lo;
    const int32_t start_hi = GP4_GLOBAL(int32_t, 0x00a51fcc);
    if (now_hi < start_hi || (now_hi == start_hi && now_lo < start_lo)) elapsed--;
    Ext t = ext_i64(static_cast<int64_t>(elapsed)) / ext_f32(duration);
    const float one = GP4_GLOBAL(float, 0x005f0428);
    if ((fcom(ext_f32(one), t) & 0x500) == 0x100) t = ext_f32(one);
    const Ext from = (ext_f32(GP4_GLOBAL(float, 0x005f0428)) - t) *
                     ext_i32(static_cast<int8_t>(GP4_GLOBAL(int8_t, 0x00a51340)));
    return static_cast<int8_t>(ftol(from + ext_i32(target) * t));
}
}  // namespace

// Fades the view's brightness level and rebuilds the gamma ramp tables when it changes.
// FUNCTION: GP4 0x00498770
void __cdecl FUN_00498770() {
    using namespace gp4::x87;
    if (GP4_GLOBAL(uint32_t, 0x00a663d8) == 0) return;

    uint8_t two_view = 0;
    uint8_t changed = 0;
    int8_t level;
    float intensity;

    if (GP4_GLOBAL(uint8_t, 0x00a6e21c) == 0x80) {
        level = GP4_GLOBAL(int8_t, 0x00a562ec);
        GP4_GLOBAL(uint8_t, 0x00a562eb) = 0;
        if (level == 8) goto full_scale;
        changed = 1;
        level = 8;
        GP4_GLOBAL(int8_t, 0x00a562ec) = level;
        goto full_scale;
    } else {
        const int32_t camera = GP4_GLOBAL(int32_t, 0x00a5110c);
        if (GP4_GLOBAL(int8_t, 0x006459b0) != camera) {
            GP4_GLOBAL(int8_t, 0x006459b0) = static_cast<int8_t>(camera);
            GP4_GLOBAL(uint8_t, 0x00a562eb) = 0;
            level = 8;
            changed = 1;
            GP4_GLOBAL(uint8_t, 0x00a562ed) = 8;
            GP4_GLOBAL(int8_t, 0x00a562ec) = level;
            goto full_scale;
        }

        uint8_t* car = GP4_ARRAY(uint8_t*, 0x00a51fd8)[camera];
        uint8_t dark = 0;
        const uint32_t zone = GP4_FIELD(uint32_t, GP4_FIELD(uint8_t*, car, 0x4a30), 0x30);
        if (zone != 0 && (zone & 0xff) <= 0xc0) dark = 1;

        uint8_t* weather = GP4_GLOBAL(uint8_t*, 0x00a53348);
        Ext sun = ext_f32(GP4_FIELD(float, weather, 0x18)) - ext_f32(GP4_GLOBAL(float, 0x005f0424));
        if ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0420)), sun) & 0x4100) == 0)
            sun = ext_f32(GP4_GLOBAL(float, 0x005f0420));
        const int32_t now_hi = GP4_GLOBAL(int32_t, 0x00a53374);
        const uint32_t now_lo = GP4_GLOBAL(uint32_t, 0x00a53370);
        const float scale = narrow_f32(sun + sun);

        uint32_t start_lo;
        uint8_t state;
        int8_t target;
        if (dark == 0) {
            state = GP4_GLOBAL(uint8_t, 0x00a562eb);
            if (state == 1) {
                level = static_cast<int8_t>(
                    ftol(ext_f32(scale) * ext_f32(GP4_GLOBAL(float, 0x005f0a48))));
                state = 2;
                target = 8;
                start_lo = now_lo;
                GP4_GLOBAL(int8_t, 0x00a562ec) = level;
                GP4_GLOBAL(uint8_t, 0x00a562eb) = state;
                GP4_GLOBAL(int8_t, 0x00a562ed) = target;
                GP4_GLOBAL(uint32_t, 0x00a51fc8) = start_lo;
                GP4_GLOBAL(int32_t, 0x00a51fcc) = now_hi;
                GP4_GLOBAL(int8_t, 0x00a51340) = level;
            } else {
                start_lo = GP4_GLOBAL(uint32_t, 0x00a51fc8);
                level = GP4_GLOBAL(int8_t, 0x00a562ec);
                if (state == 0) {
                    target = 8;
                    GP4_GLOBAL(int8_t, 0x00a562ed) = target;
                } else {
                    target = GP4_GLOBAL(int8_t, 0x00a562ed);
                }
            }
        } else {
            if (GP4_GLOBAL(uint8_t, 0x00a562eb) != 1) {
                level = static_cast<int8_t>(
                    ftol(ext_f32(GP4_GLOBAL(float, 0x005f06e4)) -
                         ext_f32(scale) * ext_f32(GP4_GLOBAL(float, 0x005f06e4))));
                start_lo = now_lo;
                GP4_GLOBAL(int8_t, 0x00a562ec) = level;
                GP4_GLOBAL(uint32_t, 0x00a51fc8) = start_lo;
                GP4_GLOBAL(int32_t, 0x00a51fcc) = now_hi;
                GP4_GLOBAL(int8_t, 0x00a51340) = level;
            } else {
                level = GP4_GLOBAL(int8_t, 0x00a562ec);
                start_lo = GP4_GLOBAL(uint32_t, 0x00a51fc8);
            }
            state = 1;
            target = 8;
            GP4_GLOBAL(uint8_t, 0x00a562eb) = state;
            GP4_GLOBAL(int8_t, 0x00a562ed) = target;
        }

        switch (static_cast<int8_t>(state)) {
        case 0:
            if (level != target) {
                level = target;
                changed = 1;
                GP4_GLOBAL(int8_t, 0x00a562ec) = level;
            }
            break;
        case 1:
            if (level < target) {
                level = fade_level(now_lo, now_hi, start_lo, GP4_GLOBAL(float, 0x006459b4), target);
                changed = 1;
                GP4_GLOBAL(int8_t, 0x00a562ec) = level;
            }
            break;
        case 2:
            if (level > target) {
                level = fade_level(now_lo, now_hi, start_lo, GP4_GLOBAL(float, 0x006459b8), target);
                changed = 1;
                GP4_GLOBAL(int8_t, 0x00a562ec) = level;
            } else {
                level = 8;
                changed = 1;
                GP4_GLOBAL(int8_t, 0x00a562ed) = 8;
                GP4_GLOBAL(int8_t, 0x00a562ec) = level;
                GP4_GLOBAL(uint8_t, 0x00a562eb) = 0;
                goto full_scale;
            }
            break;
        }

        if (level < 8) {
            intensity = narrow_f32((ext_i32(level) * ext_f32(GP4_GLOBAL(float, 0x005f06e0)) +
                                    ext_f32(GP4_GLOBAL(float, 0x005f0428))) *
                                   ext_f32(GP4_GLOBAL(float, 0x005f0424)));
            goto apply;
        }
    }

full_scale:
    intensity = narrow_f32(ext_i32(level - 8) * ext_f32(GP4_GLOBAL(float, 0x005f0a4c)) +
                           ext_f32(GP4_GLOBAL(float, 0x005f0428)));

apply:
    void* cockpit = GP4_GLOBAL(void*, 0x00a4fcc8);
    GP4_GLOBAL(float, 0x006459ac) = intensity;
    const int external = gp4::thiscall_<0x0046fda0, int>(cockpit, 1);
    const uint32_t intensity_bits = GP4_GLOBAL(uint32_t, 0x006459ac);

    if (external != 0 && GP4_GLOBAL(uint8_t, 0x007c2e6c) == 0) {
        const int32_t camera = GP4_GLOBAL(int32_t, 0x00a5110c);
        two_view = 1;
        if (camera != GP4_GLOBAL(int8_t, 0x006459a8)) {
            uint8_t* car = GP4_ARRAY(uint8_t*, 0x00a51fd8)[camera];
            const uint32_t colour = GP4_FIELD(uint32_t, car, 0x98);
            const Ext red = ext_i64(static_cast<int64_t>((colour >> 16) & 0xff)) *
                            ext_f32(GP4_GLOBAL(float, 0x005f0514));
            const float green = narrow_f32(ext_i64(static_cast<int64_t>((colour >> 8) & 0xff)) *
                                           ext_f32(GP4_GLOBAL(float, 0x005f0514)));
            const float blue = narrow_f32(ext_i64(static_cast<int64_t>(colour & 0xff)) *
                                          ext_f32(GP4_GLOBAL(float, 0x005f0514)));
            const uint8_t flagged =
                (GP4_ARRAY(int8_t, 0x007c2a48)[camera] < 0) ? 1 : 0;
            if (flagged != GP4_GLOBAL(uint8_t, 0x006459bc) ||
                (fcom(red, ext_f32(GP4_GLOBAL(float, 0x006458b8))) & 0x4400) != 0x4000 ||
                (fcom(ext_f32(green), ext_f32(GP4_GLOBAL(float, 0x006458bc))) & 0x4400) != 0x4000 ||
                (fcom(ext_f32(blue), ext_f32(GP4_GLOBAL(float, 0x006458c0))) & 0x4400) != 0x4000) {
                GP4_GLOBAL(float, 0x006458b8) = narrow_f32(red);
                GP4_GLOBAL(float, 0x006458bc) = green;
                GP4_GLOBAL(float, 0x006458c0) = blue;
                changed = 1;
                GP4_GLOBAL(uint8_t, 0x006459bc) = flagged;
            }
            GP4_GLOBAL(uint8_t, 0x006459a8) = static_cast<uint8_t>(camera);
        }
        if (changed != 0) {
            const uint32_t blue_bits = GP4_GLOBAL(uint32_t, 0x006458c0);
            const uint32_t green_bits = GP4_GLOBAL(uint32_t, 0x006458bc);
            const uint32_t red_bits = GP4_GLOBAL(uint32_t, 0x006458b8);
            gp4::cdecl_<0x00495340, void>(
                (blue_bits & 0xffffff00u) | GP4_GLOBAL(uint8_t, 0x006459bc), red_bits, green_bits,
                blue_bits, intensity_bits);
        }
    } else if (changed != 0 && GP4_GLOBAL(uint32_t, 0x00a663d8) != 0) {
        const float inverse = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0428)) /
                                         ext_f32(GP4_GLOBAL(float, 0x006459ac)));
        build_curve(GP4_GLOBAL(uint32_t, 0x00a663e4), GP4_GLOBAL(uint32_t, 0x00a663e0),
                    GP4_GLOBAL(uint32_t, 0x00a663dc), inverse, GP4_ARRAY(uint16_t, 0x00a4f5c0));
        build_curve(GP4_GLOBAL(uint32_t, 0x00a663f0), GP4_GLOBAL(uint32_t, 0x00a663ec),
                    GP4_GLOBAL(uint32_t, 0x00a663e8), inverse, GP4_ARRAY(uint16_t, 0x00a4f7c0));
        build_curve(GP4_GLOBAL(uint32_t, 0x00a663fc), GP4_GLOBAL(uint32_t, 0x00a663f8),
                    GP4_GLOBAL(uint32_t, 0x00a663f4), inverse, GP4_ARRAY(uint16_t, 0x00a4f9c0));
    }

    gp4::cdecl_<0x00495920, void>(two_view, changed, intensity_bits);
}
GP4_IMPL(0x00498770, FUN_00498770, "cdecl() -> void; globals=fuzz:i32; gfields={0x00a663d8:u32{=0,1,1,1}, 0x00a6e21c:u8{=0,0,0,1,1,0x80}, 0x006459b0:u8{=1,1,1,1,2}, 0x00a5110c:u32{=1,1,1,2}, 0x00a51fd8*24/4:ptr[0x4a38]:{0x98:u32{=0,0,0,0,0x00ff8040,0x00102030,0x000000ff}, 0x4a30:ptr[0x38]:{0x30:u32{=0,0,0,0,0,1,0xc0,0xc1,0x100,0x1c0}}}, 0x00a53348:ptr[0x20]:{0x18:f32{=0.0,0.25,0.5,1.0,1.5,2.0}}, 0x00a562eb:u8{=0,1,2,2,2,3}, 0x00a562ec:u8{=0,3,7,8,9,12}, 0x00a562ed:u8{=0,3,8,12}, 0x00a51340:u8{=0,4,8,12}, 0x00a51fc8:u32{=0,1,500,1000,1000,3000,3000}, 0x00a51fcc:u32{=0,0,0,1,0xffffffff}, 0x00a53370:u32{=0,1,499,500,1000,3000}, 0x00a53374:u32{=0,0,0,1,0xffffffff}, 0x006459b4:f32{=100.0,1000.0,3000.0}, 0x006459b8:f32{=100.0,1000.0,3000.0}, 0x006459ac:f32{=1.0}, 0x00a4fcc8:u32{=0x00a66384}, 0x007c2e6c:u8{=0,0,1}, 0x006459a8:u8{=1,2,3}, 0x007c2a48*24:u8{=0,0,0,0x80,1}, 0x006458b8:f32{=0.0,0.0,0.0,1.0}, 0x006458bc:f32{=0.0,0.0,0.0,1.0}, 0x006458c0:f32{=0.0,0.0,0.0,1.0}, 0x006459bc:u8{=0,0,0,1}, 0x00a663dc:u32{=0,1,100,500,900,1000,1100,2000,5000}, 0x00a663e0:u32{=0,1,100,500,900,1000,1100,2000,5000,100000,100000,1000000000}, 0x00a663e4:u32{=0,1,100,500,900,1000,1100,2000,5000}, 0x00a663e8:u32{=0,1,100,500,900,1000,1100,2000,5000}, 0x00a663ec:u32{=0,1,100,500,900,1000,1100,2000,5000,100000,100000,1000000000}, 0x00a663f0:u32{=0,1,100,500,900,1000,1100,2000,5000}, 0x00a663f4:u32{=0,1,100,500,900,1000,1100,2000,5000}, 0x00a663f8:u32{=0,1,100,500,900,1000,1100,2000,5000,100000,100000,1000000000}, 0x00a663fc:u32{=0,1,100,500,900,1000,1100,2000,5000}, 0x00a66400:u32{=0,1,2,3,0x81}, 0x00a663ac:u32{=0,1}, 0x00a562e0:u8{=0,1}, 0x00a4dc28:ptr[0x2ae0]:{0x8:ptr[8]:{0:ptr[0x50]:{0x48:u32{=0x005a8350}}}, 0x2ac5:u8{=1}, 0x2ad8:u32{=0,0x20000}}}; wall=1500; seed=5")
