#include <gp4/gp4.h>

// Runs 0x005b4cc0 on id 0x1546, then passes the same id, 1 and the race's total lap count
// (word at 0x007c2e96) to 0x005b4e90.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004fe860
void __cdecl LapChartGui_ClearChartSetLapCount() {
    gp4::cdecl_<0x005b4cc0, void>(0x1546);
    gp4::cdecl_<0x005b4e90, void>(0x1546, 1, (int)GP4_GLOBAL(uint16_t, 0x007c2e96));
}
GP4_IMPL(0x004fe860, LapChartGui_ClearChartSetLapCount, "cdecl() -> void; globals=fuzz:i32")
