#include <gp4/gp4.h>
#include <gp4/x87.h>

// Writes the two look angles of entry `index` (float arrays at +0xc84 and +0xc8c), each minus the
// constant at 0x005f04bc. Returns the second output pointer (eax on exit).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046f5a0
float* __fastcall Cockpit_GetLookAngleDeltas(uint8_t* self, void* /*edx*/, int index, float* out0, float* out1) {
    *out0 = *reinterpret_cast<float*>(self + index * 4 + 0xc84) - GP4_GLOBAL(float, 0x005f04bc);
    *out1 = *reinterpret_cast<float*>(self + index * 4 + 0xc8c) - GP4_GLOBAL(float, 0x005f04bc);
    return out1;
}
GP4_IMPL(0x0046f5a0, Cockpit_GetLookAngleDeltas, "thiscall(ptr[0xca0]:f32, i32[0..1], ptr[8]:f32, ptr[8]:f32) -> i32")
