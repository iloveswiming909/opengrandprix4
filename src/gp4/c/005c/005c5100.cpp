#include <gp4/gp4.h>
#include <gp4/x87.h>

// Picks one of the 12-byte sub-objects at +0x2e4 from the scaled fifth argument (9 is clamped to 8)
// and forwards the arguments to it.
// FUNCTION: GP4 0x005c5100
int __fastcall FUN_005c5100(uint8_t* self, void* /*edx*/, int a1, int a2, int a3, int a4, float a5, int a6) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(a5) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa2a4)));
    gp4::call_regs(0x005daabc, c);
    int index = static_cast<int>(c.eax);
    if (index == 9) {
        index = 8;
    }
    // The original leaves the first argument in edx at the call.
    typedef int(__fastcall* Forward)(void*, int, void*, int, int, int, int, float, int);
    return reinterpret_cast<Forward>(0x005c4920)(self + 0x2e4 + index * 12, a1, self, a1, a2, a3, a4, a5, a6);
}
GP4_IMPL(0x005c5100, FUN_005c5100, "thiscall(ptr[0x400]:{*bytes,0x90:f32{=1.0,2.0},0x2b8:f32{=0.25,0.5},0x2c0:f32{=1.0,4.0},0x2e4*40/4:u32{=0xffffffff}}, i32, i32, ptr[0x20]:bytes, i32{=3,6,12}, f32{=0.0,0.1,0.25,0.5,0.6,0.75,0.9,1.0,1.1,1.2}, i32) -> i32")
