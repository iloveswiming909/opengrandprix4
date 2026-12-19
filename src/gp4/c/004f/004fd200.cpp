#include <gp4/gp4.h>

// FUNCTION: GP4 0x004fd200
void __stdcall FUN_004fd200(int32_t count) {
    int32_t* p = (int32_t*)gp4::cdecl_<0x005b4bb0, int32_t>(0xb5);
    gp4::cdecl_<0x005b4c00, uint8_t>(0xb5);
    int32_t n = count + 1;
    for (int32_t i = 0; i < n; i++) {
        gp4::cdecl_<0x005b4bd0, uint8_t>(0xb5, i, GP4_ARRAY(int32_t, 0x00835efa)[i]);
    }
    gp4::cdecl_<0x005b4b30, uint8_t>(0xb5, *p);
}
GP4_IMPL(0x004fd200, FUN_004fd200, "stdcall(i32[0..8]) -> void; globals=fuzz:i32")
