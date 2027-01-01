#include <gp4/gp4.h>

// `call 0x0052a2c4 ; ret`: tail wrapper. The callee waits for the front-end screen (0x00527f80,
// 0x0053e4db, then the wait 0x0053c8af and a dispatch on its result); the poll reaches the message
// pump 0x00509b50 (via 0x0053d350 / 0x0054a2c3) and so PeekMessageA. Registers and flags come back
// as the callee leaves them.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053371e
void __cdecl Menu_Op77_RunWeatherForecastMenu(gp4::Regs* r) {
    gp4::call_regs(0x0052a2c4, *r);
}
GP4_IMPL(0x0053371e, Menu_Op77_RunWeatherForecastMenu, "regs(ebp:u32, edi:u32, esi:u32, edx:u32, ecx:u32, ebx:u32, eax:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; model=0x52a2c4")
