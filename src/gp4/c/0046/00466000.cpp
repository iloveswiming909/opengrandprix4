#include <gp4/gp4.h>

#define DAT_005f0514 GP4_GLOBAL(float, 0x005f0514)
#define DAT_005f04e0 GP4_GLOBAL(float, 0x005f04e0)

// Kept out of line so the conversion temporaries stay below the compared stack.
static __declspec(noinline) void UnpackColour(float* r, uint32_t v) {
    r[0] = (v >> 24) * DAT_005f0514;
    r[1] = ((v >> 16) & 0xff) * DAT_005f0514;
    r[2] = ((v >> 8) & 0xff) * DAT_005f0514;
    r[3] = (v & 0xff) * DAT_005f0514;
}

// Unpacks a vertex element of the given type into four floats (missing components are zero).
// FUNCTION: GP4 0x00466000
void __cdecl FUN_00466000(float* out, const void* in, uint32_t type) {
    struct Vec4 { float x, y, z, w; } r;
    r.x = 0.0f;
    r.y = 0.0f;
    r.z = 0.0f;
    r.w = 0.0f;
    switch (type) {
    case 3:
        r.w = ((const float*)in)[3];
    case 2:
        r.z = ((const float*)in)[2];
    case 1:
        r.y = ((const float*)in)[1];
    case 0:
        r.x = ((const float*)in)[0];
        break;
    case 4:
        UnpackColour((float*)&r, *(const uint32_t*)in);
        break;
    case 7:
        r.w = (float)((const uint16_t*)in)[3];
        r.z = (float)((const uint16_t*)in)[2];
    case 6:
        r.x = ((const uint16_t*)in)[0] * DAT_005f04e0;
        r.y = ((const uint16_t*)in)[1] * DAT_005f04e0;
        r.z *= DAT_005f04e0;
        r.w *= DAT_005f04e0;
        break;
    case 5: {
        const uint8_t* b = (const uint8_t*)in;
        r.x = (float)b[0];
        r.y = (float)b[1];
        r.z = (float)b[2];
        r.w = (float)b[3];
        r.x *= DAT_005f0514;
        r.y *= DAT_005f0514;
        r.z *= DAT_005f0514;
        r.w *= DAT_005f0514;
        break;
    }
    }
    *(Vec4*)out = r;
}
GP4_IMPL(0x00466000, FUN_00466000, "cdecl(ptr[0x18]:bytes, ptr[0x18]:bytes, u32[0..9]) -> void")
