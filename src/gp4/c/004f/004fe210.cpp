#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_00abbc8c GP4_GLOBAL(float, 0x00abbc8c)     // scale applied to the four table floats
#define DAT_00aa3598 GP4_GLOBAL(int32_t, 0x00aa3598)   // cached FUN_005b4740(0x14af) block pointer
#define DAT_0082fcf1 GP4_GLOBAL(int32_t, 0x0082fcf1)
#define DAT_0082fcf5 GP4_GLOBAL(int32_t, 0x0082fcf5)
#define g_nDatalogGraph_ZoomRectX1 GP4_GLOBAL(int32_t, 0x0082fcd0)
#define g_nDatalogGraph_ZoomRectX2 GP4_GLOBAL(int32_t, 0x0082fcd8)

// The CRT float-to-int routine (0x005daabc): fistp qword under a truncating control word.
static int32_t FToI(const gp4::x87::Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// When the first argument is 0 the four-float block at FUN_005b4740(0x14af) is scaled by the
// float global 0x00abbc8c and truncated (through __ftol) into 0x0082fcf1/fcf5/fcd0/fcd8, with the
// block pointer cached at 0x00aa3598. Then FUN_005b4720 gets (arg0, offset) where offset unpacks
// the arg1 bitfields: ((arg1 & 0x1f) + ((arg1 & 0x3e0) + (arg1 & 0x7c00) * 8 - 0x40000) * 8) * 8.
// Spec pins the callee path: 0x00b2dd0c non-null and table[0x14af] non-null with +0x30 = 0xb
// so FUN_005b4740/FUN_005b6520 return a readable block; their null/!=0xb branches stay untested.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nDatalogGraph_ZoomRectX1, g_nDatalogGraph_ZoomRectX2.
// FUNCTION: GP4 0x004fe210
void __stdcall FUN_004fe210(int32_t p1, uint32_t p2) {
    using namespace gp4::x87;
    if (p1 == 0) {
        gp4::Regs r = {};
        gp4::call_regs(0x005b4710, r);
        const float* block = reinterpret_cast<const float*>(
            gp4::cdecl_<0x005b4740, int32_t>(0x14af));
        DAT_00aa3598 = reinterpret_cast<int32_t>(block);
        const Ext scale = ext_f32(DAT_00abbc8c);
        DAT_0082fcf1 = FToI(scale * ext_f32(block[0]));
        DAT_0082fcf5 = FToI(scale * ext_f32(block[1]));
        g_nDatalogGraph_ZoomRectX1 = FToI(scale * ext_f32(block[2]));
        g_nDatalogGraph_ZoomRectX2 = FToI(scale * ext_f32(block[3]));
    }
    const uint32_t mid = (p2 & 0x3e0) + (p2 & 0x7c00) * 8 - 0x40000;
    const uint32_t offset = ((p2 & 0x1f) + mid * 8) << 3;
    gp4::cdecl_<0x005b4720, void>(p1, static_cast<int32_t>(offset));
}
GP4_IMPL(0x004fe210, FUN_004fe210,
    "stdcall(i32{0,1}, i32) -> void; globals=fuzz:i32; gfields={0x00abbc8c:f32, "
    "0x00b2dd0c:ptr[0x40]:bytes, "
    "0x00b427e8:ptr[0x300]:{0x30:u32{=0xb}, 0x2ac:f32, 0x2b0:f32, 0x2c4:f32, 0x2c8:f32}}")
