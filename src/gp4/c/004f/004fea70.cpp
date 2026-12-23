#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_00abbc7c GP4_GLOBAL(int32_t, 0x00abbc7c)
#define DAT_00abbc74 GP4_GLOBAL(int32_t, 0x00abbc74)
#define DAT_00abbc80 GP4_GLOBAL(int32_t, 0x00abbc80)
#define DAT_005f0fc4 GP4_GLOBAL(float, 0x005f0fc4)

// Draws the two lines of chart item 0x1546 and the text ending the row. Both arguments are unused.
// FUNCTION: GP4 0x004fea70
void __stdcall LapChartGui_EndRowLine(int32_t, int32_t) {
    gp4::cdecl_<0x005b4c60, int>(0x1546, 0, 0x43a00000, 0, 0);
    gp4::cdecl_<0x005b4c90, int>(0x1546, 0, 0x43b40000, 0, 0);
    const float y = gp4::x87::narrow_f32(gp4::x87::ext_i32(DAT_00abbc80) - gp4::x87::ext_f32(DAT_005f0fc4));
    gp4::cdecl_<0x005b4c20, int>(0x1546, DAT_00abbc7c, 0, GP4_ARRAY(uint8_t, 0x00aa35a0), DAT_00abbc74, y,
                                 GP4_ARRAY(uint8_t, 0x00abbc40), 0, 0x3f800000);
}
GP4_IMPL(0x004fea70, LapChartGui_EndRowLine, "stdcall(i32, i32) -> void; globals=fuzz:i32")
