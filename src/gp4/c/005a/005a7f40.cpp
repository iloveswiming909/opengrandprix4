#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>


// Clears every slot of the two parallel arrays and resets the used count.
// FUNCTION: GP4 0x005a7f40
int __fastcall SlotTable_Clear(SlotTable* self, void* /*edx*/)
{
    uint16_t i = 0;
    if (self->capacity != 0) {
        do {
            uint32_t idx = i;
            i = (uint16_t)(i + 1);
            self->values[idx] = 0;
            self->tags[idx] = 0;
        } while (i < self->capacity);
    }
    self->count = 0;
    return 0;
}
GP4_IMPL(0x005a7f40, SlotTable_Clear, "thiscall(ptr[0x20]:{4:u16[0..8], 6:u16[0..8], 8:ptr[0x40]:bytes, 0xc:ptr[0x40]:bytes}) -> i32")
