#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a7e20 {
    uint8_t Unknown00[6];
    uint16_t Count06;
    uint8_t Unknown08[4];
    uint16_t* Values0C;
};
#pragma pack(pop)

// Returns 3 when the index (low word) is above the count at +6; otherwise stores table[index] (words at +0xc)
// through the out pointer and returns 0.
// FUNCTION: GP4 0x005a7e20
int32_t __fastcall FUN_005a7e20(Unknown_005a7e20* self, void* /*edx*/, uint32_t index, uint16_t* out) {
    if ((uint16_t)index > self->Count06) {
        return 3;
    }
    *out = self->Values0C[index & 0xffff];
    return 0;
}
GP4_IMPL(0x005a7e20, FUN_005a7e20, "thiscall(ptr[0x20]:{6:u16[0..8], 0xc:ptr[0x20]:i16[0..3]}, i32[0..10], ptr[4]:bytes) -> i32")
