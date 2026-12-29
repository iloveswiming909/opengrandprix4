#include <gp4/gp4.h>

// What the graphics card can do (detected, then overridden by cards.txt).
#define g_nCardHasTnl GP4_GLOBAL(int32_t, 0x009fa948)
#define g_nCardSurfaceAsRenderTarget GP4_GLOBAL(int32_t, 0x009fa95c)
#define g_nCardCompressedTextures GP4_GLOBAL(int32_t, 0x009fa970)
#define g_nCardCubeMaps GP4_GLOBAL(int32_t, 0x009fa974)
#define g_nCardFmtA8R8G8B8 GP4_GLOBAL(int32_t, 0x009fa994)
#define g_nCardDotproduct3 GP4_GLOBAL(int32_t, 0x009fa9e4)
#define DAT_009fa9e8 GP4_GLOBAL(int32_t, 0x009fa9e8)

// The graphics settings that need those capabilities.
#define g_nGfxCfg_EnableHwTnL GP4_GLOBAL(int32_t, 0x00a662c8)
#define DAT_00a66328 GP4_GLOBAL(int32_t, 0x00a66328)
#define DAT_00a6632c GP4_GLOBAL(int32_t, 0x00a6632c)
#define DAT_00a66338 GP4_GLOBAL(int32_t, 0x00a66338)
#define DAT_00a66340 GP4_GLOBAL(int32_t, 0x00a66340)
#define DAT_00a66350 GP4_GLOBAL(int32_t, 0x00a66350)
#define DAT_00a66390 GP4_GLOBAL(int32_t, 0x00a66390)
#define DAT_00a663bc GP4_GLOBAL(int32_t, 0x00a663bc)
#define DAT_00a66468 GP4_GLOBAL(int32_t, 0x00a66468)
#define DAT_00a66474 GP4_GLOBAL(int32_t, 0x00a66474)
#define DAT_00a664b4 GP4_GLOBAL(int32_t, 0x00a664b4)
#define DAT_00a664e0 GP4_GLOBAL(int32_t, 0x00a664e0)
#define DAT_00a66564 GP4_GLOBAL(int32_t, 0x00a66564)
#define DAT_00a665b0 GP4_GLOBAL(int32_t, 0x00a665b0)
#define DAT_00a66660 GP4_GLOBAL(int32_t, 0x00a66660)

// Reads the card's overrides from cards.txt, then switches off every graphics setting the card cannot do.
// Without render-target surfaces a whole group of settings goes back to its plain values.
// Written as a register routine: callers read the ecx and edx left behind.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00478950
void __cdecl GfxCfg_DisableFeaturesUnsupportedByCard(gp4::Regs* r) {
    gp4::call_regs(0x00478dd0, *r);

    const int32_t capability = DAT_009fa9e8;
    r->ecx = static_cast<uint32_t>(capability);
    if (capability == 0) DAT_00a66338 = 0;
    if (g_nCardCompressedTextures == 0) DAT_00a66328 = 0;
    if (g_nCardFmtA8R8G8B8 == 0) DAT_00a6632c = 0;
    if (g_nCardCubeMaps == 0) DAT_00a66340 = 0;
    if (g_nCardHasTnl == 0) g_nGfxCfg_EnableHwTnL = 0;
    if (g_nCardDotproduct3 == 0) DAT_00a66350 = 0;
    if (g_nCardSurfaceAsRenderTarget == 0) {
        DAT_00a665b0 = 0;
        DAT_00a66468 = 1;
        DAT_00a66564 = 1;
        DAT_00a66660 = 1;
        DAT_00a664b4 = 0;
        DAT_00a664e0 = 0;
        DAT_00a663bc = 0;
        DAT_00a66390 = 0;
        DAT_00a66474 = 0;
        r->ecx = 1;
    }
    r->eax = 0;
}
GP4_IMPL(0x00478950, GfxCfg_DisableFeaturesUnsupportedByCard, "regs() -> (eax, ecx, edx); gfields={0x00ae673c:u32[0..4], 0x0066b9b0:i32[0..3], 0x0066bac0*5/0x200:u8[0x41..0x5a], 0x0066bac1*5/0x200:u8[0x20..0x7a], 0x0066bac2*5/0x200:u8[0x30..0x39], 0x0066bac3*5/0x200:u8{=0,0x20,0x41}, 0x0066bac4*5/0x200:u8{=0}, 0x00a4a2d0:i32, 0x00a709a8*15/4:i32, 0x0065f038*7/4:i32, 0x00a69538:i32, 0x009fa948*20/4:i32{0,1}, 0x009fa9e0*3/4:i32{0,1}, 0x008339ae:u8{=0,1,2}, 0x00a662c8:i32, 0x00a66328*11/4:i32, 0x00a66390:i32, 0x00a663bc:i32, 0x00a66468:i32, 0x00a66474:i32, 0x00a664b4:i32, 0x00a664e0:i32, 0x00a66564:i32, 0x00a665b0:i32, 0x00a66660:i32}")
