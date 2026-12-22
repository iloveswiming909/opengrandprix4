#include <gp4/gp4.h>

#define DAT_00a53a94 GP4_GLOBAL(uint32_t, 0x00a53a94)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint8_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint8_t, 0x00a6987c)

// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwBridgeVar_878, g_dwBridgeVar_87C.
// FUNCTION: GP4 0x0049dab0
int __cdecl CarGfx_RefreshTextureQueues() {
    uint32_t i = 0;
    if (DAT_00a53a94 != 0) {
        do {
            uint8_t* car = GP4_ARRAY(uint8_t*, 0x00a51fd8)[i];
            if (car[0x4a54] != 0) {
                gp4::stdcall_<0x00510b64, void>(GP4_ARRAY(int, 0x00a532f0)[i]);
                uint8_t a = g_dwBridgeVar_878;
                uint8_t b = g_dwBridgeVar_87C;
                a = (a < 2) ? a : 1;
                if (b > 5) b = 5;
                switch (b) {
                case 0:
                case 1: b = 0; break;
                case 2: b = 1; break;
                case 3:
                case 4: b = 2; break;
                case 5: b = 3; break;
                }
                gp4::thiscall_<0x00486d40, void>(GP4_ARRAY(uint8_t*, 0x00a51fd8)[i], (int)a, (int)b);
            }
            i++;
        } while (i < DAT_00a53a94);
    }
    return (int)DAT_00a53a94;
}
GP4_IMPL(0x0049dab0, CarGfx_RefreshTextureQueues, "cdecl() -> i32; globals=fuzz:i32+layout=carbg_0066fef0; gfields={0x00a53a94:u32[0..3], 0x00a51fd8*4/4:ptr[0x4a60]:{0x4a54:u8{=0,1}, 0x28:ptr[16]:{0:u32{=0x616c636d,0x616c634d}, 4:u32{=0x006e6572,0x006e6552}}}, 0x00a532f0*4/4:i32[0..21],0x0066ff6f*22/0x41c:u8{=0,1,2,3,4,5,9}, 0x007c2e75:u8{=0}, 0x007c2acc*128/4:u16{=0x334,0x335,0x336,0x400}}")
