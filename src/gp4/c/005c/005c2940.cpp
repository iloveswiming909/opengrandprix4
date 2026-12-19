#include <gp4/gp4.h>

// Releases stream slot `index`: closes its handle if open, frees its buffer and clears the slot.
// FUNCTION: GP4 0x005c2940
int32_t __cdecl FUN_005c2940(int32_t index) {
    int32_t result = 0;
    if (GP4_ARRAY(int32_t, 0x00b47670)[index] != 0) {
        if (GP4_ARRAY(uint8_t, 0x00b4771b)[index] != 0) {
            gp4::stdcall_<0x0046b280, int32_t>(GP4_ARRAY(int32_t, 0x00b476f8)[index]);
        }
        result = gp4::cdecl_<0x00446a60, int32_t>(GP4_ARRAY(int32_t, 0x00b47690)[index]);
        GP4_ARRAY(int32_t, 0x00b47690)[index] = 0;
        GP4_ARRAY(int32_t, 0x00b47670)[index] = 0;
        GP4_ARRAY(uint8_t, 0x00b476f3)[index] = 1;
        GP4_ARRAY(uint8_t, 0x00b4771b)[index] = 0;
    }
    return result;
}
GP4_IMPL(0x005c2940, FUN_005c2940, "cdecl(i32[0..7]) -> i32; globals=fuzz:i32+layout=crt_stream_table_00b476f8; gfields={0x00b47670*8/4:u32{=0,1}, 0x00b47690*8/4:nptr[0x40]:bytes, 0x00b4771b*8:u8{=0,1}}")
