#include <gp4/gp4.h>

// Once only: reads 17 records of four float pairs from the track maps data file.
// The spec pins an in-memory WAD hit (the fopen fallback faults in emulation), so the
// failed-open branch is not exercised.
// FUNCTION: GP4 0x004c5030
void __cdecl FUN_004c5030() {
    char name[64];
    if (GP4_GLOBAL(uint8_t, 0x00a678fc) == 0) {
        GP4_GLOBAL(uint8_t, 0x00a678fc) = 1;
        int file = gp4::stdcall_<0x0046b1a0, int>(
            "maps\\resources\\trackmaps\\trackmaps.dat", 0x00642dd0);
        if (file != 0) {
            float* p = GP4_ARRAY(float, 0x0065eb58);
            for (int i = 0x11; i != 0; --i) {
                gp4::cdecl_<0x005dd16e, int>(file, GP4_ARRAY(const char, 0x0063f8d4), name);
                gp4::cdecl_<0x005dd16e, int>(file, GP4_ARRAY(const char, 0x0065eff4), p, p + 1);
                gp4::cdecl_<0x005dd16e, int>(file, GP4_ARRAY(const char, 0x0065eff4), p + 2, p + 3);
                gp4::cdecl_<0x005dd16e, int>(file, GP4_ARRAY(const char, 0x0065eff4), p + 4, p + 5);
                gp4::cdecl_<0x005dd16e, int>(file, GP4_ARRAY(const char, 0x0065eff4), p + 6, p + 7);
                p += 8;
            }
            gp4::stdcall_<0x0046b280, int>(file);
        }
    }
}
GP4_IMPL(0x004c5030, FUN_004c5030, "cdecl() -> void; gfields={0x00a678fc:u8{=0,1},"
    "0x00a05c28:u32{=1},0x00a05c30:u32{=0},0x00a05c38:u32{=0},0x00a05c2c:u32{=0},0x00a05c3c:u32{=0},"
    "0x00a03608:u32{=0x40},0x00a03a1c:u32{=1},0x00a03a18:u32{=0x9edc80},"
    "0x00a03a20:ptr[0x90]:{0:u32{=0x7370616d},4:u32{=0x7365725c},8:u32{=0x6372756f},0xc:u32{=0x745c7365},"
    "0x10:u32{=0x6b636172},0x14:u32{=0x7370616d},0x18:u32{=0x6172745c},0x1c:u32{=0x616d6b63},"
    "0x20:u32{=0x642e7370},0x24:u32{=0x7461},0x80:u32{=0xffffffff}},"
    "0x009edc80:ptr[0x800]:u32{=0x0a352c31,0x0a392c32,0x0a332c38,0x0a372c34},0x009edc84:u32{=0x800},0x009edc8c:u32{=9},"
    "0x009edc90:u32{=0x7f},0x009edc98:u32{=0x1000}}")
