#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>


// Returns 3 when the index (low word) is above the count at +6; otherwise stores table[index] (words at +0xc)
// through the out pointer and returns 0.
// FUNCTION: GP4 0x005a7e20
int32_t __fastcall SlotTable_TagAt(SlotTable* self, void* /*edx*/, uint32_t index, uint16_t* out) {
    if ((uint16_t)index > self->capacity) {
        return 3;
    }
    *out = self->tags[index & 0xffff];
    return 0;
}
GP4_IMPL(0x005a7e20, SlotTable_TagAt, "thiscall(ptr[0x20]:{6:u16[0..8], 0xc:ptr[0x20]:i16[0..3]}, i32[0..10], ptr[4]:bytes) -> i32")
