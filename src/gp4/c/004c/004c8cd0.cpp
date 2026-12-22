#include <gp4/gp4.h>

#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define DAT_00a6c0f8 GP4_GLOBAL(uint32_t, 0x00a6c0f8)
#define DAT_00a51fd0 GP4_GLOBAL(uint32_t, 0x00a51fd0)

static __declspec(noinline) uint32_t WeatherPatternNames() { return 0x0065fce0; }
static __declspec(noinline) uint32_t WeatherMapNames() { return 0x0065fd60; }

// Selects the weather preset g_dwBridgeVar_878: formats the pattern file name ("maps\resources\weather\%s.jam")
// into the buffer at g_dwBridgeVar_87C and loads the matching map bitmap through 0x004839d0. Returns 1.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwBridgeVar_878, g_dwBridgeVar_87C.
// FUNCTION: GP4 0x004c8cd0
int __cdecl LoadWeatherPatternCloudMap() {
    char local[0x40];
    gp4::Regs r = {};
    gp4::call_regs(0x004ac170, r);
    uint32_t index = g_dwBridgeVar_878;
    DAT_00a6c0f8 = index;
    gp4::cdecl_<0x005db088, int>(g_dwBridgeVar_87C, (int)0x0066011c, ((const int*)WeatherPatternNames())[index]);
    gp4::cdecl_<0x005db088, int>((int)(uintptr_t)local, (int)0x006600fc, ((const int*)WeatherMapNames())[DAT_00a6c0f8]);
    gp4::thiscall_<0x004839d0, int>((void*)(uintptr_t)DAT_00a51fd0, local);
    return 1;
}
GP4_IMPL(0x004c8cd0, LoadWeatherPatternCloudMap, "cdecl() -> i32; gfields={0x00a69878:u32[0..2], 0x00a6987c:ptr[0x100]:bytes, 0x00a51fd0:ptr[0x40500]:{0x40490:u32{=0}}}; emu=skip:win32 LoadImageA")
