#include <gp4/gp4.h>
#include <gp4/x87.h>

// One of the three alike blocks of the graphics settings (one main block and two secondary ones).
#pragma pack(push, 1)
struct GfxViewSettings {
    uint8_t Unknown00[0x10];
    int32_t Unknown10;
    int32_t Unknown14;
    int32_t Unknown18;
    int32_t Unknown1C;
    uint8_t Unknown20[8];
    int32_t Unknown28;
    int32_t Unknown2C;
    uint32_t Unknown30;
    uint32_t Unknown34;
    int32_t Unknown38;
    uint8_t Unknown3C[0xc];
    int32_t Unknown48;
    uint8_t Unknown4C[4];
    int32_t Unknown50;
    uint8_t Unknown54[0x94];
    int32_t UnknownE8;
    int32_t UnknownEC;
    int32_t UnknownF0;
    int32_t UnknownF4;
    uint8_t UnknownF8[4];
};
#pragma pack(pop)
static_assert(sizeof(GfxViewSettings) == 0xfc, "stride of the settings blocks");

#define g_anGfxCfg_Settings_0x11f GP4_GLOBAL(int32_t, 0x00a662b8)
#define DAT_00a66314 GP4_GLOBAL(int32_t, 0x00a66314)
#define DAT_00a66318 GP4_GLOBAL(int32_t, 0x00a66318)
#define DAT_00a6631c GP4_GLOBAL(int32_t, 0x00a6631c)
#define DAT_00a6632c GP4_GLOBAL(int32_t, 0x00a6632c)
#define DAT_00a66340 GP4_GLOBAL(int32_t, 0x00a66340)
#define DAT_00a66350 GP4_GLOBAL(int32_t, 0x00a66350)
#define DAT_00a66390 GP4_GLOBAL(int32_t, 0x00a66390)
#define g_MainView GP4_GLOBAL(GfxViewSettings, 0x00a66440)
#define g_ViewB GP4_GLOBAL(GfxViewSettings, 0x00a6653c)
#define g_ViewC GP4_GLOBAL(GfxViewSettings, 0x00a66638)

// The detail levels of the graphics menu, one byte each.
#define g_dwDetailLevels GP4_GLOBAL(uint32_t, 0x007ad824)  // the first two bytes are used here
#define g_bDetail26 GP4_GLOBAL(uint8_t, 0x007ad826)
#define g_bDetail28 GP4_GLOBAL(uint8_t, 0x007ad828)
#define g_bDetail29 GP4_GLOBAL(uint8_t, 0x007ad829)
#define g_bDetail2A GP4_GLOBAL(uint8_t, 0x007ad82a)
#define g_bDetail2B GP4_GLOBAL(uint8_t, 0x007ad82b)
#define g_bDetail2C GP4_GLOBAL(uint8_t, 0x007ad82c)
#define g_bDetail2D GP4_GLOBAL(uint8_t, 0x007ad82d)
#define g_bDetail2E GP4_GLOBAL(uint8_t, 0x007ad82e)

#define CONST_Exponent GP4_GLOBAL(const double, 0x005f0810)
#define CONST_PowerScale GP4_GLOBAL(const float, 0x005f063c)
#define CONST_Minuend GP4_GLOBAL(const float, 0x005f0808)
#define CONST_ResultScale GP4_GLOBAL(const float, 0x005f051c)

// (Minuend - pow(base, Exponent) * PowerScale) * ResultScale, truncated to an integer.
static int32_t LevelFromBase(double base) {
    gp4::Regs power = {};
    power.st_in = 2;
    power.st_out = 1;
    gp4::x87::set_in_st(power, 0, gp4::x87::ext(CONST_Exponent));
    gp4::x87::set_in_st(power, 1, gp4::x87::ext(base));
    gp4::call_regs(0x005dbcd0, power);

    gp4::x87::Ext value = gp4::x87::out_st(power, 0) * gp4::x87::ext_f32(CONST_PowerScale);
    value = gp4::x87::ext_f32(CONST_Minuend) - value;
    value = value * gp4::x87::ext_f32(CONST_ResultScale);

    gp4::Regs truncated = {};
    truncated.st_in = 1;
    gp4::x87::set_in_st(truncated, 0, value);
    gp4::call_regs(0x005daabc, truncated);
    return static_cast<int32_t>(truncated.eax);
}

static void SetRangeE8(GfxViewSettings& view, int32_t e8, int32_t ec, int32_t f0) {
    view.UnknownE8 = e8;
    view.UnknownEC = ec;
    view.UnknownF0 = f0;
    view.UnknownF4 = ec;
}

static void SetRange10(GfxViewSettings& view, int32_t v10, int32_t v18, int32_t v1c) {
    view.Unknown10 = v10;
    view.Unknown14 = 5;
    view.Unknown18 = v18;
    view.Unknown1C = v1c;
}

static void SetSwitches(int32_t v314, int32_t v318, int32_t v32c) {
    DAT_00a66314 = v314;
    DAT_00a66318 = v318;
    DAT_00a6632c = v32c;
}

// Turns the detail levels of the graphics menu into the graphics settings, switches off what the card cannot do
// and saves the settings file. Does nothing when the first setting is on.
// Written as a register routine: callers read the ecx and edx left behind.
// FUNCTION: GP4 0x004781b0
void __cdecl GfxCfg_ApplyDetailLevelsAndSave(gp4::Regs* r) {
    const int32_t locked = g_anGfxCfg_Settings_0x11f;
    if (locked != 0) {
        r->eax = static_cast<uint32_t>(locked);
        return;
    }

    const uint32_t levels = g_dwDetailLevels;
    switch (levels & 0xff) {
    case 0:
        SetRangeE8(g_MainView, 0x16, 60, 360);
        SetRangeE8(g_ViewB, 0xd, 0x34, 240);
        SetRangeE8(g_ViewC, 0xe, 0x35, 0x100);
        break;
    case 1:
        SetRangeE8(g_MainView, 0x2e, 80, 680);
        SetRangeE8(g_ViewB, 0x13, 0x39, 320);
        SetRangeE8(g_ViewC, 0x16, 0x3c, 0x16f);
        break;
    case 2:
        SetRangeE8(g_MainView, 0x46, 100, 1000);
        SetRangeE8(g_ViewB, 0x19, 0x3e, 400);
        SetRangeE8(g_ViewC, 0x1f, 0x43, 0x1df);
        break;
    }

    switch ((levels >> 8) & 0xff) {
    case 0: {
        DAT_00a6631c = 1;
        const int32_t shared = LevelFromBase(GP4_GLOBAL(const double, 0x005f07f0));
        SetRange10(g_MainView, 700, shared, 99);
        SetRange10(g_ViewB, 475, LevelFromBase(GP4_GLOBAL(const double, 0x005f07e0)), 112);
        SetRange10(g_ViewC, 700, shared, 99);
        break;
    }
    case 1:
        DAT_00a6631c = 0;
        SetRange10(g_MainView, 1600, LevelFromBase(GP4_GLOBAL(const double, 0x005f07f8)), 49);
        SetRange10(g_ViewB, 700, LevelFromBase(GP4_GLOBAL(const double, 0x005f07f0)), 99);
        SetRange10(g_ViewC, 925, LevelFromBase(GP4_GLOBAL(const double, 0x005f07e8)), 87);
        break;
    case 2:
        DAT_00a6631c = 0;
        SetRange10(g_MainView, 2500, LevelFromBase(GP4_GLOBAL(const double, 0x005f07c0)), 0);
        SetRange10(g_ViewB, 812, LevelFromBase(GP4_GLOBAL(const double, 0x005f0568)), 93);
        SetRange10(g_ViewC, 1037, LevelFromBase(GP4_GLOBAL(const double, 0x005f0800)), 81);
        break;
    }

    switch (g_bDetail26) {
    case 0: SetSwitches(2, 0, 0); break;
    case 1: SetSwitches(0, 0, 0); break;
    case 2: SetSwitches(0, 0, 1); break;
    case 3: SetSwitches(0, 1, 1); break;
    }

    gp4::cdecl_<0x004787b0, void>(&g_MainView, g_bDetail28 + 1, 1);
    gp4::cdecl_<0x004787b0, void>(&g_ViewC, g_bDetail28 + 1, 0);
    gp4::cdecl_<0x004787b0, void>(&g_ViewB, static_cast<int32_t>(g_bDetail29), 0);

    DAT_00a66340 = g_bDetail2A;

    // The secondary views never keep a switch that the main view has off.
    const int32_t level2B = g_bDetail2B;
    g_MainView.Unknown48 = level2B == 1 || level2B == 2;
    g_MainView.Unknown50 = level2B == 2;
    if (g_MainView.Unknown48 == 0) {
        g_ViewB.Unknown48 = 0;
        g_ViewC.Unknown48 = 0;
    }
    if (g_MainView.Unknown50 == 0) {
        g_ViewB.Unknown50 = 0;
        g_ViewC.Unknown50 = 0;
    }

    DAT_00a66350 = g_bDetail2C;
    const int32_t level2D = g_bDetail2D;
    DAT_00a66390 = level2D == 2 ? 2 : 0;
    g_MainView.Unknown38 = level2D == 1 || level2D == 2;
    if (g_MainView.Unknown38 == 0) {
        g_ViewB.Unknown38 = 0;
        g_ViewC.Unknown38 = 0;
    }

    int32_t main28 = 0;
    int32_t main2C = 0;
    int32_t secondary28 = 1;
    switch (g_bDetail2E) {
    case 1: main28 = 1; break;
    case 2: main28 = 2; break;
    case 3: main28 = 3; break;
    case 4:
        main28 = 3;
        main2C = 9;
        break;
    default: secondary28 = 0; break;
    }
    g_MainView.Unknown28 = main28;
    g_MainView.Unknown2C = main2C;
    g_ViewB.Unknown28 = secondary28;
    g_ViewC.Unknown28 = secondary28;

    // The secondary views get half of the main view's two sizes.
    const uint32_t half30 = g_MainView.Unknown30 >> 1;
    const uint32_t half34 = g_MainView.Unknown34 >> 1;
    g_ViewB.Unknown30 = half30;
    g_ViewB.Unknown34 = half34;
    g_ViewC.Unknown30 = half30;
    g_ViewC.Unknown34 = half34;

    r->eax = half30;
    r->ecx = half34;
    gp4::call_regs(0x00478950, *r);
    const uint32_t saveArgs[3] = {0, 0, 0};  // the settings in memory, the default file, not forced
    gp4::call_regs_cdecl(0x004b2cc0, *r, saveArgs);
}
GP4_IMPL(0x004781b0, GfxCfg_ApplyDetailLevelsAndSave, "regs() -> (eax, ecx, edx); gfields={0x00ae673c:u32[0..4], 0x0066b9b0:i32[0..3], 0x0066bac0*5/0x200:u8[0x41..0x5a], 0x0066bac1*5/0x200:u8[0x20..0x7a], 0x0066bac2*5/0x200:u8[0x30..0x39], 0x0066bac3*5/0x200:u8{=0,0x20,0x41}, 0x0066bac4*5/0x200:u8{=0}, 0x00a4a2d0:i32, 0x00a709a8*15/4:i32, 0x0065f038*7/4:i32, 0x00a69538:i32, 0x009fa948*20/4:i32{0,1}, 0x009fa9e0*3/4:i32{0,1}, 0x008339ae:u8{=0,1,2}, 0x00a662bc*286/4:i32, 0x00a662b8:u32{=0,0,0,0,0,0,0,1}, 0x00a4a2e0*8/4:u32, 0x007ad824:u8{=0,1,2,3}, 0x007ad825:u8{=0,1,2,3}, 0x007ad826:u8{=0,1,2,3,4}, 0x007ad827:u8, 0x007ad828:u8{=0,1,2,3,255}, 0x007ad829:u8{=0,1,2,3,255}, 0x007ad82a:u8, 0x007ad82b:u8{=0,1,2,3}, 0x007ad82c:u8, 0x007ad82d:u8{=0,1,2,3}, 0x007ad82e:u8{=0,1,2,3,4,5}}; maxinsn=100000000; wall=3600")
