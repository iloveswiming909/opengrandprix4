#include <gp4/gp4.h>
#include <gp4/flags.h>

// Clears the byte 0x007c2ea5 and the word 0x007c2e70 and returns CF = 1 (stc); the other flags are unchanged.
// FUNCTION: GP4 0x00511d75
void __cdecl FUN_00511d75(gp4::Regs* r) {
    GP4_GLOBAL(uint8_t, 0x007c2ea5) = 0u;
    GP4_GLOBAL(uint16_t, 0x007c2e70) = 0u;
    r->eflags |= static_cast<uint32_t>(gp4::flags::CF);
}
GP4_IMPL(0x00511d75, FUN_00511d75, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
