#include <gp4/gp4.h>

// FUNCTION: GP4 0x005c2ad0
int32_t __fastcall FUN_005c2ad0(uint32_t* self) {
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *(uint32_t*)(p + 0xc4) = 1;
    *(uint32_t*)(p + 0xe8) = 0;
    *(uint32_t*)(p + 0xec) = 0;
    *(uint32_t*)(p + 0x04) = 0;
    *(uint32_t*)(p + 0x08) = 0;
    *(uint32_t*)(p + 0x18) = 0;
    *(uint32_t*)(p + 0x1c) = 0;
    *(uint32_t*)(p + 0x28) = 0;
    *(uint32_t*)(p + 0x2c) = 0;
    *(uint32_t*)(p + 0x30) = 0;
    *(uint32_t*)(p + 0x34) = 0;
    *(uint32_t*)(p + 0x38) = 0;
    *(uint32_t*)(p + 0x24) = 0;
    *(uint32_t*)(p + 0x58) = 0;
    *(uint32_t*)(p + 0x5c) = 0;
    *(uint32_t*)(p + 0x88) = 0;
    *(uint32_t*)(p + 0x90) = 0;
    *(uint32_t*)(p + 0x8c) = 0;
    *(uint32_t*)(p + 0x94) = 0;
    *(uint32_t*)(p + 0x98) = 0;
    *(uint32_t*)(p + 0x9c) = 0;
    *(uint32_t*)(p + 0xa0) = 0;
    *(uint32_t*)(p + 0xac) = 0;
    *(uint32_t*)(p + 0xb0) = 0;
    *(uint32_t*)(p + 0xbc) = 0;
    *(uint32_t*)(p + 0xc0) = 0;
    *(uint32_t*)(p + 0xc8) = 100;
    *(uint32_t*)(p + 0xd4) = 0;
    *(uint32_t*)(p + 0xd8) = 0;
    *(uint32_t*)(p + 0xdc) = 0;
    *(uint32_t*)(p + 0xe0) = 0;
    *(uint32_t*)(p + 0xe4) = 0;
    return 0;
}
GP4_IMPL(0x005c2ad0, FUN_005c2ad0, "thiscall(ptr[0x100]:bytes) -> i32")
