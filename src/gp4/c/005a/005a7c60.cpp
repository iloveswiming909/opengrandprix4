#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>


// Packs the table: moves every nonzero dword of Values08[0..Capacity06) (with its word in Tags0c) down to the
// next free slot, zeroing the slot it came from, and counts them in Count04. Returns 0x3e9 when that count
// differs from the number of used slots reported by 0x005a7cf0 (low 16 bits compared), otherwise 0.
// FUNCTION: GP4 0x005a7c60
int32_t __fastcall SlotTable_Pack(SlotTable* self, void* /*edx*/) {
    self->count = 0;
    if (self->capacity != 0) {
        uint16_t index = 0;
        do {
            const uint32_t value = self->values[index];
            if (value != 0) {
                self->values[self->count] = value;
                self->tags[self->count] = self->tags[index];
                if (index != self->count) {
                    self->values[index] = 0;
                    self->tags[index] = 0;
                }
                self->count = self->count + 1;
            }
            index++;
        } while (index < self->capacity);
    }
    const uint16_t used = (uint16_t)gp4::thiscall_<0x005a7cf0, int32_t>(self);
    return (self->count != used) ? 0x3e9 : 0;
}
GP4_IMPL(0x005a7c60, SlotTable_Pack, "thiscall(ptr[0x20]:{4:u16{=0,3}, 6:u16[0..8], 8:ptr[0x40]:u32{0,1,2,0xffffffff}, 0xc:ptr[0x20]:bytes}) -> i32")
