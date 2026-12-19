#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0880 GP4_GLOBAL(float, 0x005f0880)
#define DAT_005f0f7c GP4_GLOBAL(float, 0x005f0f7c)

static bool LessEq(float a, float b) {
    return (gp4::x87::fcom(gp4::x87::ext_f32(a), gp4::x87::ext_f32(b)) & 0x4100) != 0;
}

// True when v lies in the accepted band: (v <= zero && v <= low) or (v > zero && v >= high).
static bool InBand(float v) {
    if (LessEq(v, DAT_005f0420)) {
        return LessEq(v, DAT_005f0f7c);
    }
    unsigned st = gp4::x87::fcom(gp4::x87::ext_f32(v), gp4::x87::ext_f32(DAT_005f0880));
    return ((st >> 8) & 5) == 0 || ((st >> 8) & 5) == 5;
}

// When an axis of a 2-vector lies outside its band it is zeroed and the other axis snaps to
// -1 or +1 by its sign; then the same check with the roles swapped.
// FUNCTION: GP4 0x004e3bf0
void __stdcall FUN_004e3bf0(float* v) {
    if (!InBand(v[0])) {
        v[0] = 0.0f;
        v[1] = LessEq(v[1], DAT_005f0420) ? -1.0f : 1.0f;
    }
    if (!InBand(v[1])) {
        v[1] = 0.0f;
        v[0] = LessEq(v[0], DAT_005f0420) ? -1.0f : 1.0f;
    }
}
GP4_IMPL(0x004e3bf0, FUN_004e3bf0, "stdcall(ptr[0x10]:{0:f32{=0,0.5,-0.5,1,-1,2,-2,0.05,0.1,0.2,0.25,0.4,0.6,0.75,0.9,-0.05,-0.1,-0.2,-0.25,-0.4,-0.6,-0.75,-0.9,0.001,0.01,0.02,0.0001,-0.001,-0.01,-0.02,-0.0001,3,10,100,-3,-10,-100,0.3,-0.3,0.7,-0.7,0.8,-0.8}, 4:f32{=0,0.5,-0.5,1,-1,2,-2,0.05,0.1,0.2,0.25,0.4,0.6,0.75,0.9,-0.05,-0.1,-0.2,-0.25,-0.4,-0.6,-0.75,-0.9,0.001,0.01,0.02,0.0001,-0.001,-0.01,-0.02,-0.0001,3,10,100,-3,-10,-100,0.3,-0.3,0.7,-0.7,0.8,-0.8}}) -> void")
