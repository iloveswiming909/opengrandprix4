#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046fda0 { uint8_t Unknown00[0x54]; uint32_t Value54; };
#pragma pack(pop)

// Copies the byte global at 0x00a6e21c (zero-extended) into +0x54 and returns (value == 0).
// Callers can read more than eax after the call, so the outputs are the registers the original leaves.
// FUNCTION: GP4 0x0046fda0
void __cdecl FUN_0046fda0(gp4::Regs* r, int32_t /*unused stack arg*/) {
    const uint32_t value = GP4_GLOBAL(uint8_t, 0x00a6e21c);
    reinterpret_cast<Unknown_0046fda0*>(r->ecx)->Value54 = value;
    r->eax = r->ecx = value == 0;
}
GP4_IMPL(0x0046fda0, FUN_0046fda0, "regs(ecx:ptr[0x60]:bytes, arg0:i32) -> (eax, ecx); pop=4; globals=fuzz:i32")
