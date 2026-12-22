#include <gp4/gp4.h>

#define g_wMenuTimer_TickCountdown GP4_GLOBAL(uint16_t, 0x007a9470)
#define g_wTimer_Countdown4Ticks GP4_GLOBAL(uint16_t, 0x007a9476)
#define g_nTimer_TickCount GP4_GLOBAL(uint32_t, 0x007a9478)
#define g_nTimer_Countdown_NoWriter GP4_GLOBAL(uint32_t, 0x007a947c)
#define g_bJoyMenu_RepeatDelay GP4_GLOBAL(uint8_t, 0x007aafff)
#define g_bMenuMouse_RepeatDelay GP4_GLOBAL(uint8_t, 0x007ab003)
#define g_nTimer_QuarterTickCount GP4_GLOBAL(uint32_t, 0x0081e5bc)
#define g_nNet_PacketWaitCountdown GP4_GLOBAL(uint32_t, 0x0083000c)
#define g_nTooltip_DelayCountdown GP4_GLOBAL(uint32_t, 0x00838e74)

// Per-tick countdown timers: runs the accepted tick helper, advances the tick counter and decays the
// pending timer, and every fourth tick bumps a frame counter and decays six more timers toward zero.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bJoyMenu_RepeatDelay, g_bMenuMouse_RepeatDelay, g_nNet_PacketWaitCountdown, g_nTimer_Countdown_NoWriter, g_nTimer_QuarterTickCount, g_nTimer_TickCount, g_nTooltip_DelayCountdown, g_wMenuTimer_TickCountdown, g_wTimer_Countdown4Ticks.
// FUNCTION: GP4 0x0054e757
void __cdecl Timer_OnMultimediaTick16ms_Callback() {
    gp4::cdecl_<0x00509fa0, uint8_t>();
    g_nTimer_TickCount = g_nTimer_TickCount + 1;
    if (g_nTimer_Countdown_NoWriter != 0) {
        g_nTimer_Countdown_NoWriter = g_nTimer_Countdown_NoWriter - 1;
    }
    if ((g_nTimer_TickCount & 3) == 0) {
        g_nTimer_QuarterTickCount = g_nTimer_QuarterTickCount + 1;
        if (g_wMenuTimer_TickCountdown != 0) {
            g_wMenuTimer_TickCountdown = g_wMenuTimer_TickCountdown - 1;
        }
        if (g_wTimer_Countdown4Ticks != 0) {
            g_wTimer_Countdown4Ticks = g_wTimer_Countdown4Ticks - 1;
        }
        if (g_nNet_PacketWaitCountdown != 0) {
            g_nNet_PacketWaitCountdown = g_nNet_PacketWaitCountdown - 1;
        }
        if (g_bJoyMenu_RepeatDelay != 0) {
            g_bJoyMenu_RepeatDelay = g_bJoyMenu_RepeatDelay - 1;
        }
        if (g_bMenuMouse_RepeatDelay != 0) {
            g_bMenuMouse_RepeatDelay = g_bMenuMouse_RepeatDelay - 1;
        }
        if (g_nTooltip_DelayCountdown != 0) {
            g_nTooltip_DelayCountdown = g_nTooltip_DelayCountdown - 1;
        }
    }
}
GP4_IMPL(0x0054e757, Timer_OnMultimediaTick16ms_Callback, "cdecl() -> void; globals=fuzz:i32; gfields={0x007a9478:u32{=0,3,7,8,0xffffffff}, 0x007a947c:u32{=0,1,5}, 0x007a9470:u16{=0,1,5}, 0x007a9476:u16{=0,1,5}, 0x0083000c:u32{=0,1,5}, 0x007aafff:u8{=0,1,5}, 0x007ab003:u8{=0,1,5}, 0x00838e74:u32{=0,1,5}}")
