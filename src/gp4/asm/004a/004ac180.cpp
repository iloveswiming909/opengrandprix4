#include <gp4/gp4.h>
#include <gp4/x87.h>

// Resets a set of renderer tables and slots, then calls 0x004a9500.
// FUNCTION: GP4 0x004ac180
void __cdecl FUN_004ac180() {
    int32_t i;
    GP4_GLOBAL(int32_t, 0x0065f024) = -1;
    for (i = 0; i < 0x1c0; i++) GP4_ARRAY(int32_t, 0x00a70278)[i] = -1;
    GP4_GLOBAL(float, 0x0064ad00) = gp4::x87::narrow_f32(
        gp4::x87::ext_i32(GP4_GLOBAL(int32_t, 0x007a8ea2)) *
        gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0abc)));
    GP4_GLOBAL(int32_t, 0x0065f028) = -1;
    for (i = 0; i < 0x700; i++) GP4_ARRAY(int32_t, 0x00a67938)[i] = 0;
    for (i = 0; i < 0x700; i++) GP4_ARRAY(int32_t, 0x00a6e238)[i] = 0;
    GP4_GLOBAL(int32_t, 0x0065f02c) = -1;
    for (i = 0; i < 0x700; i++) GP4_ARRAY(int32_t, 0x00a6c600)[i] = -1;
    GP4_GLOBAL(int32_t, 0x0064c264) = -1;
    GP4_GLOBAL(int32_t, 0x00a64788) = 0;
    GP4_GLOBAL(int32_t, 0x0064c268) = -1;
    GP4_GLOBAL(int32_t, 0x00a6478c) = 0;
    GP4_GLOBAL(int32_t, 0x0064c26c) = -1;
    GP4_GLOBAL(int32_t, 0x00a64790) = 0;
    GP4_GLOBAL(int32_t, 0x0064c270) = -1;
    GP4_GLOBAL(int32_t, 0x00a64794) = 0;
    GP4_GLOBAL(int32_t, 0x00a70988) = 0;
    GP4_GLOBAL(int32_t, 0x00a7098c) = 0;
    GP4_GLOBAL(int32_t, 0x00a70990) = 0;
    GP4_GLOBAL(int32_t, 0x0064c274) = -1;
    GP4_GLOBAL(int32_t, 0x0064c278) = -1;
    GP4_GLOBAL(int32_t, 0x0064c27c) = -1;
    GP4_GLOBAL(int32_t, 0x0064c280) = -1;
    GP4_GLOBAL(int32_t, 0x0064c284) = -1;
    GP4_GLOBAL(int32_t, 0x0064c288) = -1;
    GP4_GLOBAL(int32_t, 0x0064c28c) = -1;
    GP4_GLOBAL(int32_t, 0x0064c290) = -1;
    GP4_GLOBAL(int32_t, 0x0064c294) = -1;
    GP4_GLOBAL(int32_t, 0x0064c298) = -1;
    GP4_GLOBAL(int32_t, 0x0064c29c) = -1;
    GP4_GLOBAL(int32_t, 0x0064c2a0) = -1;
    GP4_GLOBAL(int32_t, 0x0064c2a4) = -1;
    GP4_GLOBAL(int32_t, 0x0064c2a8) = -1;
    GP4_GLOBAL(uint8_t, 0x00a662ac) = 0;
    gp4::cdecl_<0x004a9500, void>();
    GP4_GLOBAL(uint8_t, 0x00a70a01) = 1;
    GP4_GLOBAL(uint8_t, 0x00a70a02) = 1;
    GP4_GLOBAL(uint8_t, 0x00a70a03) = 1;
}
GP4_IMPL(0x004ac180, FUN_004ac180, "cdecl() -> void; globals=fuzz:i32")
