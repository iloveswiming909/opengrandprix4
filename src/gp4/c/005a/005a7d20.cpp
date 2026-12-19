#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>


// Clears slot `index` of the two parallel arrays and decrements the used count; 3 when the
// 16-bit index is out of range, 0 otherwise (also when the slot table is null).
// FUNCTION: GP4 0x005a7d20
int __fastcall SlotTable_ClearAt(SlotTable* self, void* /*edx*/, uint32_t index)
{
    uint16_t i = (uint16_t)index;
    if (i >= self->capacity) {
        return 3;
    }
    if (self->values != 0) {
        self->values[i] = 0;
        self->tags[i] = 0;
        self->count = (uint16_t)(self->count - 1);
    }
    return 0;
}
GP4_IMPL(0x005a7d20, SlotTable_ClearAt, "thiscall(ptr[0x20]:{4:u16, 6:u16[0..8], 8:nptr[0x40]:bytes, 0xc:ptr[0x40]:bytes}, u32{0,1,2,3,4,5,6,7,8,9,0x10001,0x20003}) -> i32")
