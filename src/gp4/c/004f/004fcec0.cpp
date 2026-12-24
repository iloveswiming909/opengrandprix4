#include <gp4/gp4.h>

// Stdcall wrapper: loads its value argument into eax for the cdecl routine 0x005b4b30,
// then passes (0xac, value) on the stack. The register input is part of the callee's contract.
// FUNCTION: GP4 0x004fcec0
int32_t __stdcall FUN_004fcec0(int32_t value) {
    gp4::Regs c = {};
    c.eax = static_cast<uint32_t>(value);
    const uint32_t args[] = {0xac, static_cast<uint32_t>(value)};
    gp4::call_regs_cdecl(0x005b4b30, c, args);
    return static_cast<int32_t>(c.eax);
}
GP4_IMPL(0x004fcec0, FUN_004fcec0, "stdcall(i32) -> i32")
