#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_dwMenuScreen_Buf1PtrB GP4_GLOBAL(uint32_t, 0x00822260)
#define g_dwNetLink_NamesBackupPtr GP4_GLOBAL(uint32_t, 0x008334bf)

// Exchanges the driver, team and engine names (0x32e bytes at 0x007c2b3c) with the other PC: backs them up
// (in the pool block, or the menu screen buffer when that fails), sends them host -> joiner, lets the joiner
// restore its own human names, sends them joiner -> host and releases the block. Returns the flags of a final
// `cmp byte [0x7aafd3], 0xff`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054b57c
void __cdecl NetLink_ExchangeDriverAndTeamNames_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = 0x32eu;
    gp4::call_regs(0x005389b9, c);
    if ((c.eflags & gp4::flags::CF) != 0u) {
        c.eax = g_dwMenuScreen_Buf1PtrB;
    }
    g_dwNetLink_NamesBackupPtr = c.eax;

    const uint8_t* from = GP4_ARRAY(uint8_t, 0x007c2b3c);
    uint8_t* to = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(g_dwNetLink_NamesBackupPtr));
    for (uint32_t i = 0; i != 0x32eu; ++i) {
        to[i] = from[i];
    }
    c.esi = 0x007c2b3cu + 0x32eu;
    c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(to)) + 0x32eu;

    c.ebx = 0x007c2b3cu;
    c.ecx = 0x32eu;
    c.eax = c.eax & 0xffffff00u;
    c.edx = (c.edx & 0xffffff00u) | 0x1bu;
    gp4::call_regs(0x0054b10c, c);
    if ((c.eflags & gp4::flags::CF) == 0u) {
        gp4::call_regs(0x0054b5f0, c);
        c.ebx = 0x007c2b3cu;
        c.ecx = 0x32eu;
        c.eax = (c.eax & 0xffffff00u) | 1u;
        c.edx = (c.edx & 0xffffff00u) | 0x1bu;
        gp4::call_regs(0x0054b10c, c);
    }

    c.eax = g_dwNetLink_NamesBackupPtr;
    const uint32_t screen = g_dwMenuScreen_Buf1PtrB;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, screen));
    if (c.eax != screen) {
        c.eax = 0x32eu;
        gp4::call_regs(0x00538a24, c);
    }
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(g_bNetLink_IsConnected, 0xffu));
    *r = c;
}
GP4_IMPL(0x0054b57c, NetLink_ExchangeDriverAndTeamNames_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=state_0054b978+mode_007aafd3+ptr_0054b5f0+pool_005389b9; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0},0x007aafd9:u8{=0xff},0x007aafdb:u8{=0,1},0x007ab1a0:u8{=0,0xff},0x00b1c8c8:u32{=1},0x007ab4b8:u32{=1},0x007aafd0:u8{=0},0x007a97b0:u8{=0},0x007aafda:u8{=0,0,0,1},0x007aafe0:u8{=0,0,0,0xff},0x00b1bb4c:u32{=0},0x00824570*4/4:u32,0x0083321d:u32{=0x0054ac83},0x00833239:u32{=0x0054ba6b,0x0054a5c9},0x00822260:ptr[0x400]:bytes, 0x007c2a48*22:u8{=0,0x81,0x82,0x8c,0x41,0xc1}, 0x0082fcb0:u32{=0xa06100,0xa06500,0xa06600}, 0x007c2b3c*203/4:u32}; maxinsn=300000")
