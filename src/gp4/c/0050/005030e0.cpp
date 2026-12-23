#include <gp4/gp4.h>

// FUNCTION: GP4 0x005030e0
void __stdcall FUN_005030e0(int selected, int row) {
    // sete cl on the first argument: its upper bytes are passed on.
    const uint32_t enabled = (static_cast<uint32_t>(selected) & 0xffffff00u) | (selected == row ? 1u : 0u);
    gp4::Regs r = {};
    r.eax = static_cast<uint32_t>(row) + 0x16f0;
    r.ecx = enabled;
    const uint32_t args[2] = {r.eax, enabled};
    gp4::call_regs_cdecl(0x005b4da0, r, args);
}
GP4_IMPL(0x005030e0, FUN_005030e0, "stdcall(i32{0,1,2,0x100}, i32{0,1,2,0x100}) -> void")
