#include <gp4/gp4.h>

// Resets an object's fields; +0xa4..+0xac get the vector (-0.7070000..., same, 0).
// Callers read ecx afterwards: it is left at self+0xa4.
// FUNCTION: GP4 0x005d92b0
void __cdecl FUN_005d92b0(gp4::Regs* r) {
    uint8_t* self = (uint8_t*)r->ecx;
    *(uint32_t*)(self + 0x00) = 0;
    *(uint32_t*)(self + 0x24) = 0;
    *(uint32_t*)(self + 0x28) = 0;
    *(uint32_t*)(self + 0x2c) = 0;
    *(uint8_t*)(self + 0x30) = 0;
    *(uint32_t*)(self + 0x34) = 0;
    *(uint32_t*)(self + 0x38) = 0;
    *(uint32_t*)(self + 0x08) = 0;
    *(uint32_t*)(self + 0xb0) = 0;
    *(uint32_t*)(self + 0xb4) = 0;
    *(uint32_t*)(self + 0xb8) = 0;
    *(uint32_t*)(self + 0x04) = 0xffffffff;
    *(uint32_t*)(self + 0x1c) = 0xffffffff;
    *(uint32_t*)(self + 0x20) = 0xffffffff;
    *(uint32_t*)(self + 0xa4) = 0xbf34fdf4;
    *(uint32_t*)(self + 0xa8) = 0xbf34fdf4;
    *(uint32_t*)(self + 0xac) = 0;
    r->ecx = (uint32_t)(self + 0xa4);
}
GP4_IMPL(0x005d92b0, FUN_005d92b0, "regs(ecx:ptr[0xc4]:bytes, edx:u32) -> (ecx)")
