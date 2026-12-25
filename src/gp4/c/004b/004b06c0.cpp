#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004b06c0 {
    uint8_t Unknown00[0x10];
    uint32_t Value10;
    uint8_t Unknown14[0x34 - 0x14];
    uint32_t Value34;
    uint8_t Unknown38[0x64 - 0x38];
    int32_t Mode64;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004b06c0
uint32_t __fastcall FUN_004b06c0(Unknown_004b06c0* self, void* /*edx*/, char alternate)
{
    int32_t mode = self->Mode64;
    if (mode != 1 && mode != 4) {
        if (mode != 2 && mode != 3) {
            return 0;
        }
        if (alternate != 0) {
            return self->Value34;
        }
    }
    return self->Value10;
}
GP4_IMPL(0x004b06c0, FUN_004b06c0, "thiscall(ptr[0x68]:{0x10:u32, 0x34:u32, 0x64:u32{0,1,2,3,4}}, i32{0,1,0x100,0x101}) -> i32")
