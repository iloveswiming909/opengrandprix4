#include <gp4/gp4.h>

// FUNCTION: GP4 0x004f9680
int __fastcall D3D_ResetDeviceState(uint8_t* self, void* /*edx*/) {
    uint32_t* dw = reinterpret_cast<uint32_t*>(self);
    for (int i = 0; i < 0x19b; ++i) {
        dw[i] = 0;
    }
    dw[0x0e4 / 4] = 0;
    dw[0x1f8 / 4] = 0;
    dw[0x194 / 4] = 0;
    dw[0x198 / 4] = 0;
    dw[0x18c / 4] = 0;
    dw[0x190 / 4] = 0;
    dw[0x0cc / 4] = 0;
    dw[0x62c / 4] = 0;
    dw[0x188 / 4] = 0;
    dw[0x1e8 / 4] = 0;
    dw[0x1e4 / 4] = 0;
    dw[0x1ec / 4] = 0;
    dw[0x620 / 4] = 0;
    dw[0x624 / 4] = 0;
    dw[0x010 / 4] = 0;
    dw[0x218 / 4] = 0;
    GP4_GLOBAL(uint32_t, 0x00aa0820) = 0;
    GP4_GLOBAL(uint32_t, 0x00aa1ae8) = 0;
    dw[0x650 / 4] = 0;
    dw[0x654 / 4] = 0;
    dw[0x658 / 4] = 0;
    dw[0x65c / 4] = 0;
    dw[0x660 / 4] = 0;
    dw[0x664 / 4] = 0;
    dw[0x228 / 4] = 0;
    dw[0x230 / 4] = 0;
    dw[0x22c / 4] = 0;
    dw[0x57c / 4] = 0;
    dw[0x63c / 4] = 0;
    dw[0x628 / 4] = 0;
    dw[0x638 / 4] = 0;
    dw[0x630 / 4] = 0xffffffffu;
    GP4_GLOBAL(uint32_t, 0x00aa1b48) = 0x16;
    GP4_GLOBAL(uint32_t, 0x00aa1b4c) = 0x33;
    GP4_GLOBAL(uint8_t, 0x00aa1b56) = 1;
    self[0x185] = 0;
    self[0x182] = 0;
    self[0x184] = 0;
    self[0x183] = 0;
    self[0x181] = 0;
    self[0x180] = 0;
    return 0;
}
GP4_IMPL(0x004f9680, D3D_ResetDeviceState, "thiscall(ptr[0x66c]:bytes) -> i32")
