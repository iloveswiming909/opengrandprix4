#include <gp4/gp4.h>

// One screen mode's detail levels, as the graphics menu edits them.
#pragma pack(push, 1)
struct DetailProfile {
    uint8_t Unknown00[0x2e];
    uint8_t Unknown2E;
    uint8_t Unknown2F[3];
    uint8_t Unknown32;  // needs cube maps
    uint8_t Unknown33;  // needs cube maps
    uint8_t Unknown34;
    uint8_t Unknown35;
    uint8_t Unknown36;
};
#pragma pack(pop)

#define g_nCardCubeMaps GP4_GLOBAL(int32_t, 0x009fa974)
#define g_pActiveProfile GP4_GLOBAL(DetailProfile*, 0x00642bf0)
#define g_bGfxMenu_MirrorsOn GP4_GLOBAL(uint8_t, 0x007ad838)
#define g_bGfxMenu_DynamicVideoWallsOn GP4_GLOBAL(uint8_t, 0x007ad839)

// The card's highest level for each setting; -1 when it has no limit.
#define g_nLimitMirrors GP4_GLOBAL(int32_t, 0x00a4a2b0)
#define g_nLimitVideoWalls GP4_GLOBAL(int32_t, 0x00a4a2b4)
#define g_nLimit2E GP4_GLOBAL(int32_t, 0x00a4a2b8)
#define g_nLimit32 GP4_GLOBAL(int32_t, 0x00a4a2bc)
#define g_nLimit33 GP4_GLOBAL(int32_t, 0x00a4a2c0)
#define g_nLimit34 GP4_GLOBAL(int32_t, 0x00a4a2c4)
#define g_nLimit35 GP4_GLOBAL(int32_t, 0x00a4a2c8)
#define g_nLimit36 GP4_GLOBAL(int32_t, 0x00a4a2cc)

// Lowers the setting to the limit. "compared" receives the setting's old level when there is a limit.
static void ClampLevel(uint8_t* setting, int32_t limit, uint32_t* compared) {
    if (limit == -1) return;
    const int32_t level = *setting;
    *compared = static_cast<uint32_t>(level);
    if (level > limit) *setting = static_cast<uint8_t>(limit);
}

// Reads the card's overrides from cards.txt, then lowers every detail level of the active profile that is above
// the card's limit; without cube maps the two levels that need them become 0.
// Written as a register routine: callers read the ecx (the last limit) and edx (the last level compared) left
// behind.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004789f0
void __cdecl GfxDetail_ClampActiveProfileToCardLimits(gp4::Regs* r) {
    gp4::call_regs(0x00478dd0, *r);

    if (g_nCardCubeMaps == 0) {
        g_pActiveProfile->Unknown32 = 0;
        g_pActiveProfile->Unknown33 = 0;
        r->edx = reinterpret_cast<uint32_t>(g_pActiveProfile);
    }

    ClampLevel(&g_bGfxMenu_MirrorsOn, g_nLimitMirrors, &r->ecx);
    ClampLevel(&g_bGfxMenu_DynamicVideoWallsOn, g_nLimitVideoWalls, &r->edx);
    ClampLevel(&g_pActiveProfile->Unknown2E, g_nLimit2E, &r->edx);
    ClampLevel(&g_pActiveProfile->Unknown32, g_nLimit32, &r->edx);
    ClampLevel(&g_pActiveProfile->Unknown33, g_nLimit33, &r->edx);
    ClampLevel(&g_pActiveProfile->Unknown34, g_nLimit34, &r->edx);
    ClampLevel(&g_pActiveProfile->Unknown35, g_nLimit35, &r->edx);

    const int32_t lastLimit = g_nLimit36;
    ClampLevel(&g_pActiveProfile->Unknown36, lastLimit, &r->edx);
    r->eax = reinterpret_cast<uint32_t>(g_pActiveProfile);
    r->ecx = static_cast<uint32_t>(lastLimit);
}
GP4_IMPL(0x004789f0, GfxDetail_ClampActiveProfileToCardLimits, "regs() -> (ecx, edx); gfields={0x00ae673c:u32[0..4], 0x0066b9b0:i32[0..3], 0x0066bac0*5/0x200:u8[0x41..0x5a], 0x0066bac1*5/0x200:u8[0x20..0x7a], 0x0066bac2*5/0x200:u8[0x30..0x39], 0x0066bac3*5/0x200:u8{=0,0x20,0x41}, 0x0066bac4*5/0x200:u8{=0}, 0x00a4a2d0:i32, 0x00a709a8*15/4:i32, 0x0065f038*7/4:i32, 0x00a69538:i32, 0x009fa948*20/4:i32{0,1}, 0x009fa9e0*3/4:i32{0,1}, 0x008339ae:u8{=0,1,2}, 0x00642bf0:ptr[0x40]:bytes, 0x007ad838:u8, 0x007ad839:u8, 0x00a4a2b0*8/4:i32{=-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,2,60,130,256,-2}}")
