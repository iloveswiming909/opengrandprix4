#include <gp4/gp4.h>

#define DAT_00b1bb74 GP4_ARRAY(uint8_t, 0x00b1bb74)
#define DAT_008374a6 GP4_ARRAY(int32_t, 0x008374a6)

// FUNCTION: GP4 0x004fd070
void __cdecl FUN_004fd070(void) {
    gp4::cdecl_<0x005b4c00, uint8_t>(0xa4);
    int32_t count = 0;
    for (int32_t i = 0; i < 4; i++) {
        if (DAT_00b1bb74[i] != 0) {
            gp4::cdecl_<0x005b4bd0, uint8_t>(0xa4, count, DAT_008374a6[i]);
            count++;
        }
    }
}
GP4_IMPL(0x004fd070, FUN_004fd070, "cdecl() -> void; globals=fuzz:i32")
