#include <gp4/gp4.h>

#define driverStatusEnabled GP4_GLOBAL(uint8_t, 0x007aafd4)
#define g_bSave_IsReplayOnlyFile GP4_GLOBAL(uint8_t, 0x007c2e82)
#define g_bReplay_ControlBarHidden GP4_GLOBAL(uint8_t, 0x00852da5)
#define g_dwView_ScreenBufTopLeftPtr GP4_GLOBAL(uint32_t, 0x00874ee4)
#define g_bGfx_D3DModeFlag_AlwaysFF GP4_GLOBAL(uint8_t, 0x007ad869)
#define g_bReplayKey_F1_JumpState GP4_GLOBAL(uint8_t, 0x00852d9c)
#define g_bReplayKey_F2_JumpState GP4_GLOBAL(uint8_t, 0x00852d9b)
#define g_bReplayKey_F5_RewindFlag GP4_GLOBAL(uint8_t, 0x00852d9f)
#define g_bReplayKey_F6_RewindFlag GP4_GLOBAL(uint8_t, 0x00852da0)
#define g_bReplayKey_F7_Countdown GP4_GLOBAL(uint8_t, 0x00852d9e)
#define g_bReplayKey_F8_Countdown GP4_GLOBAL(uint8_t, 0x00852d9d)
#define g_bReplay_PauseHeld GP4_GLOBAL(uint8_t, 0x00852da1)
#define g_bReplayKey_F4_SlowFlag GP4_GLOBAL(uint8_t, 0x00852da3)

// Draws one replay bar button: sprite in ebx, button slot in eax / edx. The callee's
// register changes are discarded (pushal / popal around the call).
static void DrawButton(const gp4::Regs& base, uint32_t sprite, uint32_t a, uint32_t d) {
    gp4::Regs c = base;
    c.ebx = sprite;
    c.eax = a;
    c.edx = d;
    gp4::call_regs(0x0051d25e, c);
}

// True when the key is held (ZF set by Input_IsKeyDown_ZF). ecx carries on to later calls.
static bool KeyHeld(gp4::Regs& base, uint16_t key, uint32_t sprite, uint32_t a, uint32_t d) {
    gp4::Regs c = base;
    c.ecx = (c.ecx & 0xffff0000u) | key;
    c.ebx = sprite;
    c.eax = a;
    c.edx = d;
    gp4::call_regs(0x00510e04, c);
    base.ecx = c.ecx;
    return (c.eflags & 0x40u) != 0;
}

// Replay bar: draws the nine control buttons, each with a sprite picked from its key state.
// Every register is preserved (pushal / popal).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005178bc
void __cdecl ReplayBar_DrawControlButtons(gp4::Regs* r) {
    if (driverStatusEnabled != 0 || g_bSave_IsReplayOnlyFile != 0 || g_bReplay_ControlBarHidden != 0)
        return;

    gp4::Regs base = *r;
    base.edi = g_dwView_ScreenBufTopLeftPtr;
    base.ebp = g_bGfx_D3DModeFlag_AlwaysFF != 0 ? 0x1fu : 0x21u;

    uint32_t sprite = 0x1b;
    if ((g_bReplayKey_F1_JumpState & 0x80) == 0) {
        sprite = 0x1c;
        if (g_bReplayKey_F1_JumpState != 0) sprite = 0x1d;
    }
    DrawButton(base, sprite, 0, 0);

    sprite = 0x1b;
    if ((g_bReplayKey_F2_JumpState & 0x80) == 0) {
        sprite = 0x1c;
        if (g_bReplayKey_F2_JumpState != 0) sprite = 0x1d;
    }
    DrawButton(base, sprite, 1, 1);

    sprite = 0x1e;
    if ((g_bReplayKey_F5_RewindFlag & 0x80) == 0) {
        sprite = 0x1f;
        if (g_bReplayKey_F5_RewindFlag != 0) sprite = 0x20;
    }
    DrawButton(base, sprite, 0, 2);

    sprite = 0x1e;
    if ((g_bReplayKey_F6_RewindFlag & 0x80) == 0) {
        sprite = 0x1f;
        if (g_bReplayKey_F6_RewindFlag != 0) sprite = 0x20;
    }
    DrawButton(base, sprite, 1, 3);

    sprite = 0x1e;
    if ((g_bReplayKey_F7_Countdown & 0x80) == 0) {
        sprite = 0x1f;
        if (KeyHeld(base, 0x76, sprite, 2, 4)) sprite = 0x20;
    }
    DrawButton(base, sprite, 2, 4);

    sprite = 0x1e;
    if ((g_bReplayKey_F8_Countdown & 0x80) == 0) {
        sprite = 0x1f;
        if (KeyHeld(base, 0x77, sprite, 3, 5)) sprite = 0x20;
    }
    DrawButton(base, sprite, 3, 5);

    sprite = 0x22;
    if (g_bReplay_PauseHeld == 0) sprite = 0x23;
    DrawButton(base, sprite, 0, 6);

    sprite = 0x24;
    if ((g_bReplayKey_F4_SlowFlag & 0x80) == 0) {
        sprite = 0x25;
        if (g_bReplayKey_F4_SlowFlag != 0) sprite = 0x26;
    }
    DrawButton(base, sprite, 0, 7);

    sprite = 0x24;
    if (g_bReplay_PauseHeld == 0) {
        sprite = 0x25;
        if (g_bReplay_ControlBarHidden != 0) sprite = 0x26;
    }
    DrawButton(base, sprite, 1, 8);
}
GP4_IMPL(0x005178bc, ReplayBar_DrawControlButtons, "regs() -> (edx); globals=layout=gfx_0051d1df; gfields={0x007ad844:u8{=0xff,0xff,0xff,0},0x007aafd4:u8{=0,0,0,0,0,1},0x007c2e82:u8{=0,0,0,0,0,1},0x00852da5:u8{=0,0,0,0,0,1},0x007ad869:u8{=0,0xff},0x00852d9c:u8{=0,1,0x80},0x00852d9b:u8{=0,1,0x80},0x00852d9f:u8{=0,1,0x80},0x00852da0:u8{=0,1,0x80},0x00852d9e:u8{=0,1,0x80},0x00852d9d:u8{=0,1,0x80},0x00852da1:u8{=0,1},0x00852da3:u8{=0,1,0x80},0x008245ae:u8{=0,0x40,0x80,0xc0}}")
