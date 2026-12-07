#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c9920 {
    uint8_t Unknown00[0x3c4];
    int32_t Count3c4;
    uint32_t* Items3c8;
    uint8_t Unknown3cc[0x34];
};
#pragma pack(pop)

// Appends every non-zero entry of the list at +0x3c8 (+0x3c4 entries) to the output array, then
// threads the advanced pointer through 0x005ce2f0 and returns its result. `ret 4`.
// FUNCTION: GP4 0x005c9920
uint32_t* __fastcall FUN_005c9920(Unknown_005c9920* self, void* /*edx*/, uint32_t* out) {
    int32_t i = 0;
    if (self->Count3c4 > 0) {
        do {
            uint32_t item = self->Items3c8[i];
            if (item != 0) {
                *out = item;
                out++;
            }
            i++;
        } while (i < self->Count3c4);
    }
    return gp4::thiscall_<0x005ce2f0, uint32_t*>(self, out);
}
GP4_IMPL(0x005c9920, FUN_005c9920, "thiscall(ptr[0x400]:{0xd0*4/4:u32{=0}, 0x3c4:i32[-1..4], 0x3c8:ptr[0x40]:u32{=0,5,7}}, ptr[0x40]:bytes) -> u32")
