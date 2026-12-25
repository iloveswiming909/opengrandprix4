#include <gp4/gp4.h>

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)

struct Vec3_004c7c80 { float x, y, z; };
struct Colour_004c7c80 { Vec3_004c7c80 rgb; float a; };

// Blends two weather parameter sets: six scalars linearly, then a three-component vector.
// Name: provisional (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x004c7c80
void __cdecl WeatherParams_Lerp(float* out, const float* a, const float* b, float t) {
    const double inv = static_cast<double>(DAT_005f0428) - t;
    out[0] = static_cast<float>(inv * a[0] + static_cast<double>(t) * b[0]);
    out[1] = static_cast<float>(inv * a[1] + static_cast<double>(t) * b[1]);
    out[2] = static_cast<float>(inv * a[2] + static_cast<double>(t) * b[2]);
    out[3] = static_cast<float>(inv * a[3] + static_cast<double>(t) * b[3]);
    out[4] = static_cast<float>(inv * a[4] + static_cast<double>(t) * b[4]);
    out[5] = static_cast<float>(inv * a[5] + static_cast<double>(t) * b[5]);

    // The vector is interpolated as a four-component colour with a zero fourth component.
    const Colour_004c7c80 from = {*reinterpret_cast<const Vec3_004c7c80*>(a + 6), 0.0f};
    const Colour_004c7c80 to = {*reinterpret_cast<const Vec3_004c7c80*>(b + 6), 0.0f};
    Colour_004c7c80 result;
    gp4::stdcall_<0x0055df83, void*>(&result, &from, &to, t);
    *reinterpret_cast<Vec3_004c7c80*>(out + 6) = result.rgb;
}
GP4_IMPL(0x004c7c80, WeatherParams_Lerp, "cdecl(ptr[0x24]:f32, ptr[0x24]:f32, ptr[0x24]:f32, f32) -> void")
