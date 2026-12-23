#include <gp4/gp4.h>

#define DAT_00836152 GP4_GLOBAL(const char*, 0x00836152)
#define g_abHotLap_CarLapsCompletedList_99 GP4_ARRAY(uint8_t, 0x007a9343)

// FUNCTION: GP4 0x004ff500
void __stdcall FUN_004ff500(int car) {
    char text[256];
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x00642988), DAT_00836152,
                                 (int)g_abHotLap_CarLapsCompletedList_99[car]);
    gp4::cdecl_<0x005b4b50, void>(0x27b, text);
}
GP4_IMPL(0x004ff500, FUN_004ff500, "stdcall(i32[0..21]) -> void; gfields={0x00836152:ptr[0x20]:{0:u8{=0x41,0x42}, 1:u8{=0,0x43}}, 0x007a9343*22/1:u8}")
