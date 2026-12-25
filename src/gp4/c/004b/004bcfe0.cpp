#include <gp4/gp4.h>

#define g_bTvDirector_EnabledFlags GP4_GLOBAL(uint8_t, 0x007ad88e)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)

// Renders the driving HUD unless the TV director forbids it (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x004bcfe0
uint8_t __fastcall CGP4TVOverlay_RenderDrivingHudIfAllowed(uint8_t* self, void* /*edx*/)
{
    if (*reinterpret_cast<int32_t*>(self + 0x1cc0) != 0x10 && g_bTvDirector_EnabledFlags != 0)
        return 0;
    gp4::cdecl_<0x005164da, void>();
    *reinterpret_cast<uint32_t*>(self + 0x1ee8) = g_dwBridgeVar_87C;
    gp4::cdecl_<0x0051634b, void>();
    if (g_dwBridgeVar_878 != 0)
        gp4::thiscall_<0x004c4740, int>(self, 0xf);
    else
        gp4::thiscall_<0x004c4740, int>(self, 0x10);
    return 1;
}
GP4_IMPL(0x004bcfe0, CGP4TVOverlay_RenderDrivingHudIfAllowed, "thiscall(ptr[0x1f00]:{*bytes, 0x1cc0:u32{0x10}}) -> u8; globals=fuzz:i32+layout=state_0044334d+clock_0066d814+sel_0051634b; gfields={0x007ad88e:u8{=0,1}, 0x00a53ad0:u32{=1}}")
