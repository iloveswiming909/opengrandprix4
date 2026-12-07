#include <gp4/gp4.h>

// Clears an 0x4008-byte block: two header dwords at +0 and +4, then 0x1000 dwords from +8. Returns this.
// FUNCTION: GP4 0x005bad80
uint32_t __fastcall FUN_005bad80(uint32_t* self, void* /*edx*/) {
    self[0] = 0;
    self[1] = 0;
    for (int i = 0; i < 0x1000; i++) {
        self[2 + i] = 0;
    }
    return (uint32_t)(uintptr_t)self;
}
GP4_IMPL(0x005bad80, FUN_005bad80, "thiscall(ptr[0x4010]:bytes) -> u32")
