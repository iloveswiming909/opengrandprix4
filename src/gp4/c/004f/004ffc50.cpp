#include <gp4/gp4.h>

#define DAT_00abc09c GP4_GLOBAL(uint8_t, 0x00abc09c)

// Shutdown step: if the flag byte 0x00abc09c is set, runs 0x004ddbe0 on the object at 0x00a539c0 and
// clears the flag; then 0x005b4af0(0x2d5, 0), 0x005b48d0(0) and clears 0x00abc07c.
// FUNCTION: GP4 0x004ffc50
void __cdecl FUN_004ffc50() {
    if (DAT_00abc09c != 0) {
        gp4::Regs r = {};
        r.ecx = GP4_GLOBAL(uint32_t, 0x00a539c0);
        gp4::call_regs(0x004ddbe0, r);
        DAT_00abc09c = 0;
    }
    gp4::Regs r2 = {};
    const uint32_t args[2] = {0x2d5, 0};
    gp4::call_regs_cdecl(0x005b4af0, r2, args);
    gp4::cdecl_<0x005b48d0, int>(0);
    GP4_GLOBAL(int32_t, 0x00abc07c) = 0;
}
GP4_IMPL(0x004ffc50, FUN_004ffc50, "cdecl() -> void; gfields={0x00a539c0:ptr[0x100]:{4:ptr[0x100]:bytes}, 0x00abc09c:u8{=0,1}}")
