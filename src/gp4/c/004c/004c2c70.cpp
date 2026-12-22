#include <gp4/gp4.h>

#define g_dwBridgeVar_878 GP4_GLOBAL(int32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(int32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(int32_t, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(int32_t, 0x00a69884)
#define g_dwBridgeVar_888 GP4_GLOBAL(int32_t, 0x00a69888)

static void CallNoRegs(uint32_t addr) {
    gp4::Regs r = {};
    gp4::call_regs(addr, r);
}

// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwBridgeVar_878, g_dwBridgeVar_87C, g_dwBridgeVar_880, g_dwBridgeVar_884, g_dwBridgeVar_888.
// FUNCTION: GP4 0x004c2c70
void __fastcall CGP4TVOverlay_CollectStats(uint8_t* self) {
    int32_t* best = reinterpret_cast<int32_t*>(self + 0xd80);
    for (int i = 0; i < 22; ++i) {
        best[i] = 99999;
        *reinterpret_cast<int32_t*>(self + 0x84 + i * 0x98) = 99999;
    }
    for (int i = 0; i < 22; ++i) {
        g_dwBridgeVar_878 = i;
        CallNoRegs(0x0051624b);
        int32_t k = g_dwBridgeVar_87C;
        if (k != 99999) {
            best[i] = k;
            uint8_t* rec = self + k * 0x98;
            *reinterpret_cast<int32_t*>(rec + 0x84) = i;
            *reinterpret_cast<int32_t*>(rec + 0x90) = g_dwBridgeVar_880;
            *reinterpret_cast<int32_t*>(rec + 0xfc) = g_dwBridgeVar_884;
            *reinterpret_cast<int32_t*>(rec + 0x100) = g_dwBridgeVar_888;
        }
    }
    CallNoRegs(0x005167d4);
    *reinterpret_cast<int32_t*>(self + 0x14) = g_dwBridgeVar_87C;
    CallNoRegs(0x00516697);
    *reinterpret_cast<int32_t*>(self + 0x18) = g_dwBridgeVar_87C;
    CallNoRegs(0x005166ae);
    *reinterpret_cast<int32_t*>(self + 0x1c) = g_dwBridgeVar_87C;
    CallNoRegs(0x005167ab);
    *reinterpret_cast<int32_t*>(self + 0x20) = g_dwBridgeVar_87C;
    *reinterpret_cast<int32_t*>(self + 0x10) = best[0];
    if (best[0] == 99999) *reinterpret_cast<int32_t*>(self + 0x10) = *reinterpret_cast<int32_t*>(self + 0xc);
}
GP4_IMPL(0x004c2c70, CGP4TVOverlay_CollectStats, "thiscall(ptr[0xe40]:bytes) -> void; globals=fuzz:i32; gfields={0x007c2ea9:u8{=0,0x80}, 0x00675958*22/1:u8[1..26], 0x007c31dc*22/1:u8[1..26], 0x0066ff6c*22/0x41c:u8[1..22], 0x0066ff6a*22/0x41c:u8{=0,0x40,0x80,1}}")
