#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>


// Stores `value` and the low word of `tag` in slot `index` (low word) of the two parallel tables at +8 and
// +0xc, then refreshes the used-slot count at +4 with 0x005a7cf0 and returns 0. Returns 3 without
// storing when the slot index is not below the capacity at +6 (the setter of the getter 0x005a7c10).
// FUNCTION: GP4 0x005a7bc0
int32_t __fastcall SlotTable_SetAt(SlotTable* self, void* /*edx*/, uint32_t value, uint32_t tag, uint32_t index) {
    const uint16_t slot = static_cast<uint16_t>(index);
    if (slot >= self->capacity) {
        return 3;
    }
    self->values[slot] = value;
    self->tags[slot] = static_cast<uint16_t>(tag);
    self->count = static_cast<uint16_t>(gp4::thiscall_<0x005a7cf0, int32_t>(self));
    return 0;
}
GP4_IMPL(0x005a7bc0, SlotTable_SetAt, "thiscall(ptr[0x18]:{*bytes, 6:u16[0..8], 8:ptr[0x40]:u32{0,1,2,0xffffffff}, 0xc:ptr[0x20]:bytes}, u32{0,1,2,0xffffffff}, u32, u32{=0,1,2,3,4,5,6,7,8,9,0xffff,0x10001,0x20003}) -> i32")
