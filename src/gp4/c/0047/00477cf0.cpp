#include <gp4/gp4.h>

#define DAT_00a4a2dc GP4_GLOBAL(int32_t, 0x00a4a2dc)
#define DAT_00a662dc GP4_GLOBAL(uint32_t, 0x00a662dc)
#define DAT_00a4a2a8 GP4_GLOBAL(int32_t, 0x00a4a2a8)
#define DAT_007a8df4 GP4_GLOBAL(int32_t, 0x007a8df4)

// FUNCTION: GP4 0x00477cf0
int __cdecl FUN_00477cf0() {
    if (DAT_00a4a2dc == 0) {
        int32_t idx = (int32_t)(DAT_00a662dc & 0xf);
        if (idx == 9) idx = DAT_00a4a2a8;
        if (idx < 0) idx = 0;
        else if (idx > 7) idx = 7;
        int32_t v = GP4_ARRAY(int32_t, 0x00a4a2e0)[idx];
        if (v == 0) v = GP4_ARRAY(int32_t, 0x00642bf4)[idx];
        if (v < 8) v = 8;
        else if (v > 0x3c) v = 0x3c;
        int32_t* p = &GP4_GLOBAL(int32_t, 0x007ad650);
        for (int i = 8; i != 0; --i) {
            *p = v;
            p += 14;
        }
        DAT_007a8df4 = v;
        int r = gp4::cdecl_<0x004789f0, int>();
        DAT_00a4a2dc = 1;
        return r;
    }
    return DAT_00a4a2dc;
}
GP4_IMPL(0x00477cf0, FUN_00477cf0, "cdecl() -> i32; gfields={0x00a4a2dc:u32{=0,1}, 0x00a4a2a8:i32[-3..12]}")
