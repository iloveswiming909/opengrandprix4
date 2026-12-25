#include <gp4/gp4.h>

// Pushes the track car-setup flags into the UI controls (0x15d..0x161, 0x2ac, 0x4c).
// FUNCTION: GP4 0x00502f90
void __cdecl FUN_00502f90() {
    gp4::cdecl_<0x005b4b30, void>(0x15d, ~GP4_GLOBAL(uint8_t, 0x0081d1d7) & 1);
    gp4::cdecl_<0x005b4b30, void>(0x15e, (~GP4_GLOBAL(uint8_t, 0x0081d1d7) >> 1) & 1);
    gp4::cdecl_<0x005b4b30, void>(0x15f, (~GP4_GLOBAL(uint8_t, 0x0081d1d7) >> 2) & 1);
    gp4::cdecl_<0x005b4b30, void>(0x160, (~GP4_GLOBAL(uint8_t, 0x0081d1d7) >> 3) & 1);
    const int32_t useQual = GP4_GLOBAL(uint8_t, 0x0081d1d6) != 0 ? 1 : 0;
    gp4::Regs c = {};
    const uint32_t args[2] = {0x161u, static_cast<uint32_t>(useQual)};
    gp4::call_regs_cdecl(0x005b4af0, c, args);
    gp4::cdecl_<0x005b4b30, void>(0x2ac, GP4_GLOBAL(uint32_t, 0x0081d1d4) & 0xff);
    gp4::cdecl_<0x005b4b30, void>(0x4c, GP4_GLOBAL(uint8_t, 0x0081d1fb) >> 7);
}
GP4_IMPL(0x00502f90, FUN_00502f90, "cdecl() -> void; globals=fuzz:i32")
