#include <gp4/gp4.h>

// Polls the joysticks with the axis mask in edx, then smooths 12 calibrated axis values:
// smoothed = (raw * w + smoothed * (256 - w)) >> 8. All registers are preserved (pushal/popal).
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x00534896
void __cdecl JoyCal_PollAndSmoothAxes(gp4::Regs* r) {
    gp4::stdcall_<0x005064f0, void>(r->edx);
    const int32_t keep = 0x100 - GP4_GLOBAL(int32_t, 0x00828204);
    const int32_t* raw = GP4_ARRAY(int32_t, 0x007ab02c);
    int32_t* smoothed = GP4_ARRAY(int32_t, 0x008281d4);
    int n = 12;
    do {
        const uint32_t a = static_cast<uint32_t>(*raw) * GP4_GLOBAL(uint32_t, 0x00828204);
        const uint32_t b = static_cast<uint32_t>(*smoothed) * static_cast<uint32_t>(keep);
        *smoothed = static_cast<int32_t>(a + b) >> 8;
        raw += 4;
        ++smoothed;
    } while (--n);
}
GP4_IMPL(0x00534896, JoyCal_PollAndSmoothAxes, "regs(edx:u32) -> (); gfields={0x007ab02c*12/16:i32, 0x008281d4*12:i32, 0x00828204:i32[0..256]}")
