#include <gp4/gp4.h>

// Resets a record to defaults: a 4x4 float identity block at +0x1d0, copied to +0x210, plus a few flags
// and 0x19 / -1 markers.
// FUNCTION: GP4 0x00485bc0
void __fastcall FUN_00485bc0(uint8_t* self) {
    self[0x170] = 1;
    self[0x171] = 0;
    uint32_t* m = (uint32_t*)(self + 0x1d0);
    m[0x0f] = 0x3f800000;
    m[0x0a] = 0x3f800000;
    m[0x05] = 0x3f800000;
    m[0x00] = 0x3f800000;
    m[0x0e] = 0;
    m[0x0d] = 0;
    m[0x0c] = 0;
    m[0x0b] = 0;
    m[0x09] = 0;
    m[0x08] = 0;
    m[0x07] = 0;
    m[0x06] = 0;
    m[0x04] = 0;
    m[0x03] = 0;
    m[0x02] = 0;
    m[0x01] = 0;
    uint32_t* dst = (uint32_t*)(self + 0x210);
    for (int i = 0; i < 16; i++) {
        dst[i] = m[i];
    }
    *(uint32_t*)(self + 8) = 0x19;
    *(uint32_t*)(self + 0xc) = 0x19;
    *(uint32_t*)(self + 4) = 0x19;
    *(uint32_t*)(self + 0x18) = 0x19;
    *(uint32_t*)(self + 0x290) = 0;
    self[0x10] = 1;
    *(uint32_t*)(self + 0x1c) = 0xffffffff;
    self[0x2c] = 1;
}
GP4_IMPL(0x00485bc0, FUN_00485bc0, "thiscall(ptr[0x2a0]:bytes) -> void")
