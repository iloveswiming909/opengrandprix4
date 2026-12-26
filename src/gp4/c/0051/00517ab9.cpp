#include <gp4/gp4.h>
#include <gp4/x87.h>

#define raceClock GP4_GLOBAL(int32_t, 0x0066d814)
#define g_nReplay_LiveTimeAtEntry GP4_GLOBAL(int32_t, 0x00679b08)
#define DAT_00679b20 GP4_GLOBAL(int32_t, 0x00679b20)
#define g_anReplaySnap_CatHighestWrittenIdx GP4_ARRAY(int32_t, 0x00679b24)
#define g_anReplaySnap_CatNextWriteIdx GP4_ARRAY(int32_t, 0x00679b34)
#define g_anReplaySnap_CatStartIdx GP4_ARRAY(int32_t, 0x00679b9c)
#define g_dwReplaySnap_SlotSize GP4_GLOBAL(int32_t, 0x006975c4)
#define g_dwFpu_IntScratch GP4_GLOBAL(float, 0x006e2474)
#define g_dwReplaySnap_PoolBase GP4_GLOBAL(uint32_t, 0x007a8e18)
#define driverStatusEnabled GP4_GLOBAL(uint8_t, 0x007aafd4)
#define g_bGfx_D3DModeFlag_AlwaysFF GP4_GLOBAL(uint8_t, 0x007ad869)
#define g_bSave_IsReplayOnlyFile GP4_GLOBAL(uint8_t, 0x007c2e82)
#define g_bReplay_PlaybackActive GP4_GLOBAL(uint8_t, 0x00852d8c)
#define g_bReplay_ControlBarHidden GP4_GLOBAL(uint8_t, 0x00852da5)
#define g_dwView_ScreenBufTopLeftPtr GP4_GLOBAL(uint32_t, 0x00874ee4)
#define g_aHudSpriteSheets GP4_ARRAY(uint8_t, 0x0088ff50)
#define g_aHudSlotPositions GP4_ARRAY(uint8_t, 0x008904d4)
#define g_anHudSlotGroupOffsets GP4_ARRAY(int32_t, 0x00890a74)

static void DrawSlot(uint32_t screen, uint32_t sheet, uint32_t group, uint32_t slot) {
    gp4::Regs c{};
    c.edi = screen;
    c.ebx = sheet;
    c.ebp = group;
    c.edx = slot;
    c.eax = 0;
    gp4::call_regs(0x0051d25e, c);
}

static int JumpMarkX(int32_t ms, int32_t length) {
    gp4::x87::Ext ratio = gp4::x87::ext_i32(ms) / gp4::x87::ext_i32(length);
    int32_t v = gp4::x87::fistp32(gp4::x87::ext_i32(0x76) * ratio);
    g_dwFpu_IntScratch = gp4::x87::narrow_f32(ratio);
    int32_t x = (int32_t)(0xc8u - ((uint32_t)v - 0x79u));
    if (x < 0xcb) x = 0xcb;
    return x;
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00517ab9
void __cdecl ReplayBar_DrawTimeBarAndJumpMarks(gp4::Regs* /*r: every register is preserved*/) {
    if (driverStatusEnabled != 0) return;
    if (g_bSave_IsReplayOnlyFile != 0) return;
    if (g_bReplay_ControlBarHidden != 0) return;

    uint32_t screen = g_dwView_ScreenBufTopLeftPtr;
    uint32_t group = g_bGfx_D3DModeFlag_AlwaysFF != 0 ? 0x20u : 0x22u;
    DrawSlot(screen, 0x28, group, 0);

    int32_t width;
    if (g_bReplay_PlaybackActive == 0) {
        width = 0x78;
    } else {
        int32_t played = (int32_t)((uint32_t)raceClock - (uint32_t)DAT_00679b20);
        int32_t length = (int32_t)((uint32_t)g_nReplay_LiveTimeAtEntry - (uint32_t)DAT_00679b20);
        gp4::x87::Ext ratio = gp4::x87::ext_i32(played) / gp4::x87::ext_i32(length);
        width = gp4::x87::fistp32(gp4::x87::ext_i32(0x76) * ratio);
        g_dwFpu_IntScratch = gp4::x87::narrow_f32(ratio);
        if (width < 1) width = 1;
        if (width > 0x7c) width = 0x7c;
    }
    *(int32_t*)(g_aHudSpriteSheets + 0x29 * 32 + 0x10) = width;
    DrawSlot(screen, 0x29, group, 0);

    uint32_t mode = g_bGfx_D3DModeFlag_AlwaysFF != 0 ? 0x20u : 0x22u;
    uint8_t* slots = g_aHudSlotPositions + g_anHudSlotGroupOffsets[mode];

    int32_t length;
    if (g_bReplay_PlaybackActive == 0) {
        int32_t index = g_anReplaySnap_CatNextWriteIdx[2];
        if (index > g_anReplaySnap_CatHighestWrittenIdx[2]) index = g_anReplaySnap_CatStartIdx[2];
        uint32_t record = (uint32_t)index * (uint32_t)g_dwReplaySnap_SlotSize + g_dwReplaySnap_PoolBase;
        length = (int32_t)((uint32_t)raceClock - *(uint32_t*)(record + 4));
    } else {
        length = (int32_t)((uint32_t)g_nReplay_LiveTimeAtEntry - (uint32_t)DAT_00679b20);
    }
    *(int32_t*)(slots + 0x20) = JumpMarkX(0xdea8, length);
    *(int32_t*)(slots + 0x30) = JumpMarkX(0x3a98, length);

    screen = g_dwView_ScreenBufTopLeftPtr;
    group = g_bGfx_D3DModeFlag_AlwaysFF != 0 ? 0x20u : 0x22u;
    DrawSlot(screen, 0x27, group, 1);
    DrawSlot(screen, 0x27, group, 2);
    DrawSlot(screen, 0x27, group, 3);
    DrawSlot(screen, 0x27, group, 4);
}
GP4_IMPL(0x00517ab9, ReplayBar_DrawTimeBarAndJumpMarks, "regs(edx:u32) -> (edx); gfields={0x007aafd4:u8{=0,0,0,0,1}, 0x007c2e82:u8{=0,0,0,0,1}, 0x00852da5:u8{=0,0,0,0,1}, 0x007ad869:u8{=0,0xff}, 0x00852d8c:u8{=0,1}, 0x0066d814:i32[0..200000], 0x00679b08:i32[0..200000], 0x00679b20:i32[0..1000], 0x00679b2c:u32[0..3], 0x00679b3c:u32[0..3], 0x00679ba4:u32[0..3], 0x006975c4:u32{=8,16}, 0x007a8e18:ptr[0x40]:u32[0..100000], 0x00890af4:u32{=0,0x10,0x40}, 0x00890afc:u32{=0x80,0x90,0xc0}}")
