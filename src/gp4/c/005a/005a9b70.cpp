#include <gp4/gp4.h>

// Gain from the direction cone of a source relative to a listener: the bearing of
// (targetX - x, targetY - y) is taken from the heading, and the result is
// 1 / (1 - (cos(heading + bearing - DAT_005f9be8 - tilt) * tiltDepth + cos(bearing) * depth) * amount),
// with amount first scaled by DAT_005f0424 and the cosine arguments scaled by DAT_005f0e8c.
// FUNCTION: GP4 0x005a9b70
double __stdcall FUN_005a9b70(float x, float y, float depth, float heading, float targetX, float targetY,
                              float tiltDepth, float tilt, int32_t /*unused9*/, int32_t /*unused10*/,
                              float amount) {
    amount = amount * GP4_GLOBAL(float, 0x005f0424);
    const float dx = targetX - x;
    const double dyWide = static_cast<double>(targetY) - y;
    const float dy = static_cast<float>(dyWide);
    const float length = static_cast<float>(
        gp4::cdecl_<0x005a7a30, double>(static_cast<float>(dyWide * dy + static_cast<double>(dx) * dx)));

    double angle = GP4_GLOBAL(float, 0x005f0420);
    float cosine = dx / length;
    if (static_cast<double>(dx) / length < GP4_GLOBAL(float, 0x005f06b0)) {
        cosine = -1.0f;
    } else if (cosine > GP4_GLOBAL(float, 0x005f0428)) {
        cosine = 1.0f;
    }
    if (length != GP4_GLOBAL(float, 0x005f0420)) {
        angle = gp4::cdecl_<0x005a7a10, double>(cosine) * GP4_GLOBAL(double, 0x005f9bf8);
    }
    if (dy < GP4_GLOBAL(float, 0x005f0420)) {
        angle = GP4_GLOBAL(float, 0x005f0a40) - angle;
    }
    angle -= heading;
    float bearing = static_cast<float>(angle);
    if (angle > GP4_GLOBAL(float, 0x005f0a40)) {
        bearing = static_cast<float>(angle - GP4_GLOBAL(float, 0x005f9be4));
    }
    if (bearing < GP4_GLOBAL(float, 0x005f9be8)) {
        bearing -= GP4_GLOBAL(float, 0x005f9be4);
    }
    const float radians = bearing * GP4_GLOBAL(float, 0x005f0e8c);
    gp4::cdecl_<0x005a79f0, double>(radians);
    const float front = static_cast<float>(gp4::cdecl_<0x005a7a00, double>(radians) * depth);
    const float tiltAngle = static_cast<float>(
        (-static_cast<double>(tilt) - (GP4_GLOBAL(float, 0x005f9be8) - (static_cast<double>(heading) + bearing))) *
        GP4_GLOBAL(float, 0x005f0e8c));
    return GP4_GLOBAL(float, 0x005f9bf4) /
           (GP4_GLOBAL(float, 0x005f9bf4) -
            (gp4::cdecl_<0x005a7a00, double>(tiltAngle) * tiltDepth + front) * amount);
}
GP4_IMPL(0x005a9b70, FUN_005a9b70,
         "stdcall(f32{=0,0,1,-1,2.5,100.0,-37.25,1e-30,-1e-30}, f32{=0,0,1,-1,2.5,100.0}, f32[-2..2], f32[-400..400], f32{=0,0,1,-1,2.5,100.0,-37.25,1e-30,-1e-30}, f32{=0,0,1,-1,2.5,100.0}, f32[-2..2], f32[-400..400], i32, i32, f32[-2..2]) -> f64")
