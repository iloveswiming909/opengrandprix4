#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>


// Clears every slot whose 16-bit value equals the low word of `key` (value and slot pointer zeroed).
// Returns 0 when at least one was cleared, else 0x3ea (also when the capacity is 0).
// FUNCTION: GP4 0x005a7d60
int __fastcall SlotTable_ClearByTag(SlotTable* self, void* /*edx*/, uint32_t key) {
    uint8_t found = 0;
    uint16_t i = 0;
    if (self->capacity > 0) {
        uint16_t want = (uint16_t)key;
        do {
            uint16_t* value = &self->tags[i];
            if (*value == want) {
                *value = 0;
                found = 1;
                self->values[i] = 0;
            }
            i++;
        } while (i < self->capacity);
        if (found == 1) {
            return 0;
        }
    }
    return 0x3ea;
}
GP4_IMPL(0x005a7d60, SlotTable_ClearByTag, "thiscall(ptr[0x20]:{6:u16[0..6], 8:ptr[0x40]:bytes, 0xc:ptr[0x40]:u16{0,1,2,3}}, u32{0,1,2,3,0x10001}) -> i32")
