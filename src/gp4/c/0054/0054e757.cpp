#include <gp4/gp4.h>

#define DAT_007a9470 GP4_GLOBAL(uint16_t, 0x007a9470)
#define DAT_007a9476 GP4_GLOBAL(uint16_t, 0x007a9476)
#define DAT_007a9478 GP4_GLOBAL(uint32_t, 0x007a9478)
#define DAT_007a947c GP4_GLOBAL(uint32_t, 0x007a947c)
#define DAT_007aafff GP4_GLOBAL(uint8_t, 0x007aafff)
#define DAT_007ab003 GP4_GLOBAL(uint8_t, 0x007ab003)
#define DAT_0081e5bc GP4_GLOBAL(uint32_t, 0x0081e5bc)
#define DAT_0083000c GP4_GLOBAL(uint32_t, 0x0083000c)
#define DAT_00838e74 GP4_GLOBAL(uint32_t, 0x00838e74)

// Per-tick countdown timers: runs the accepted tick helper, advances the tick counter and decays the
// pending timer, and every fourth tick bumps a frame counter and decays six more timers toward zero.
// FUNCTION: GP4 0x0054e757
void __cdecl FUN_0054e757() {
    gp4::cdecl_<0x00509fa0, uint8_t>();
    DAT_007a9478 = DAT_007a9478 + 1;
    if (DAT_007a947c != 0) {
        DAT_007a947c = DAT_007a947c - 1;
    }
    if ((DAT_007a9478 & 3) == 0) {
        DAT_0081e5bc = DAT_0081e5bc + 1;
        if (DAT_007a9470 != 0) {
            DAT_007a9470 = DAT_007a9470 - 1;
        }
        if (DAT_007a9476 != 0) {
            DAT_007a9476 = DAT_007a9476 - 1;
        }
        if (DAT_0083000c != 0) {
            DAT_0083000c = DAT_0083000c - 1;
        }
        if (DAT_007aafff != 0) {
            DAT_007aafff = DAT_007aafff - 1;
        }
        if (DAT_007ab003 != 0) {
            DAT_007ab003 = DAT_007ab003 - 1;
        }
        if (DAT_00838e74 != 0) {
            DAT_00838e74 = DAT_00838e74 - 1;
        }
    }
}
GP4_IMPL(0x0054e757, FUN_0054e757, "cdecl() -> void; globals=fuzz:i32; gfields={0x007a9478:u32{=0,3,7,8,0xffffffff}, 0x007a947c:u32{=0,1,5}, 0x007a9470:u16{=0,1,5}, 0x007a9476:u16{=0,1,5}, 0x0083000c:u32{=0,1,5}, 0x007aafff:u8{=0,1,5}, 0x007ab003:u8{=0,1,5}, 0x00838e74:u32{=0,1,5}}")
