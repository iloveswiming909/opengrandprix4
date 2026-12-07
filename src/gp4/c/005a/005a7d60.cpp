#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a7d60 {
    uint8_t   Unknown00[6];
    uint16_t  Capacity06;
    uint32_t* Slots08;
    uint16_t* Values0C;
};
#pragma pack(pop)

// Clears every slot whose 16-bit value equals the low word of `key` (value and slot pointer zeroed).
// Returns 0 when at least one was cleared, else 0x3ea (also when the capacity is 0).
// FUNCTION: GP4 0x005a7d60
int __fastcall FUN_005a7d60(Unknown_005a7d60* self, void* /*edx*/, uint32_t key) {
    uint8_t found = 0;
    uint16_t i = 0;
    if (self->Capacity06 > 0) {
        uint16_t want = (uint16_t)key;
        do {
            uint16_t* value = &self->Values0C[i];
            if (*value == want) {
                *value = 0;
                found = 1;
                self->Slots08[i] = 0;
            }
            i++;
        } while (i < self->Capacity06);
        if (found == 1) {
            return 0;
        }
    }
    return 0x3ea;
}
GP4_IMPL(0x005a7d60, FUN_005a7d60, "thiscall(ptr[0x20]:{6:u16[0..6], 8:ptr[0x40]:bytes, 0xc:ptr[0x40]:u16{0,1,2,3}}, u32{0,1,2,3,0x10001}) -> i32")
