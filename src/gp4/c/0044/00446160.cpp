#include <gp4/gp4.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)

// Classifies a box (three floats) against the threshold DAT_005f0420 into an octant pair.
// FUNCTION: GP4 0x00446160
void __cdecl Geom_ClassifyBoxOctant(float* v, uint32_t* out) {
    float z = v[2];
    float t = DAT_005f0420;
    if (!(t < v[0])) {
        if (!(t < v[1])) {
            if (t < z) { out[0] = 1; out[1] = 6; } else { out[0] = 0; out[1] = 7; }
        } else {
            if (t < z) { out[0] = 3; out[1] = 4; } else { out[0] = 2; out[1] = 5; }
        }
    } else {
        if (!(t < v[1])) {
            if (t < z) { out[0] = 5; out[1] = 2; } else { out[0] = 4; out[1] = 3; }
        } else {
            if (t < z) { out[0] = 7; out[1] = 0; } else { out[0] = 6; out[1] = 1; }
        }
    }
}
GP4_IMPL(0x00446160, Geom_ClassifyBoxOctant, "cdecl(ptr[16]:f32[-2..2], ptr[16]:bytes) -> void")
