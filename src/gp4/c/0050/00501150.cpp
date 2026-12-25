#include <gp4/gp4.h>

// Kept out of line so that the callee is not cached in a register across the two calls.
static __declspec(noinline) void SetMenuValue(int id, int value) {
    gp4::cdecl_<0x005b4b90, void>(id, value);
}

// FUNCTION: GP4 0x00501150
void __cdecl FUN_00501150() {
    GP4_GLOBAL(uint32_t, 0x00abc0f0) = 1;
    gp4::cdecl_<0x005317fb, void>();
    if (GP4_GLOBAL(uint32_t, 0x00a4a2d4) != 0) {
        gp4::cdecl_<0x005b4da0, void>(0x5ff, 0);
        gp4::cdecl_<0x005b4b30, void>(0x5c, 1);
        gp4::cdecl_<0x005b4da0, void>(0x1023c, 0);
        gp4::cdecl_<0x005b4da0, void>(0x2023c, 1);
    } else {
        gp4::cdecl_<0x005b4da0, void>(0x5ff, 1);
        gp4::cdecl_<0x005b4b30, void>(0x5c, 0);
        gp4::cdecl_<0x005b4da0, void>(0x1023c, 1);
        gp4::cdecl_<0x005b4da0, void>(0x2023c, 0);
    }
    if (GP4_GLOBAL(uint8_t, 0x00abc0ec) != 0) {
        GP4_GLOBAL(uint8_t, 0x00abc0ec) = 0;
        return;
    }
    const uint32_t mode = GP4_GLOBAL(uint32_t, 0x007ad87c);
    GP4_GLOBAL(uint8_t, 0x007ad832) = static_cast<uint8_t>(mode);
    GP4_GLOBAL(uint8_t, 0x007ad830) = GP4_ARRAY(uint8_t, 0x007ad84c)[mode * 4];
    GP4_GLOBAL(uint8_t, 0x007ad833) = 1;
    gp4::cdecl_<0x005b4b70, void>(0x114, 0x12);
    SetMenuValue(0x114, static_cast<int>(GP4_GLOBAL(uint16_t, 0x007a8e34)));
    gp4::stdcall_<0x00503b70, int>(0x0066b410);
    gp4::cdecl_<0x005b4da0, void>(0x8ae, 1);
    int level = GP4_GLOBAL(uint32_t, 0x00a662dc) & 0xf;
    if (level == 9) {
        level = GP4_GLOBAL(int32_t, 0x00a4a2a8);
    }
    gp4::cdecl_<0x005b4b70, void>(0x8c, level - 7);
    SetMenuValue(0x8c, level);
}
GP4_IMPL(0x00501150, FUN_00501150, "cdecl() -> void; globals=layout=sel_00531859; gfields={0x00a4a2d4:u32{=0,1}, 0x00abc0ec:u8{=0,1}, 0x007ad84c:u32,0x007ad850:u32, 0x007ad854:u32, 0x007ad858:u32, 0x007a8e34:u16, 0x00a662dc:u32{9,7,8,0x19}, 0x00a4a2a8:u32[7..12]}")
