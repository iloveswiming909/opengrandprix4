#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>


// Stores (value, tag) in the first free slot (a zero entry of the dword table at +8) among the
// Capacity06 slots: writes the slot number to *outIndex, the value to the dword table, the low word of
// the tag to the word table at +0xc and increments the count at +4. Returns 0, or 1000 when no slot is free.
// FUNCTION: GP4 0x005a7b60
int32_t __fastcall SlotTable_Add(SlotTable* self, void* /*edx*/, uint32_t value, uint32_t tag, uint16_t* outIndex) {
    uint16_t capacity = self->capacity;
    uint16_t index = 0;
    if (capacity != 0) {
        do {
            if (self->values[index] == 0) {
                *outIndex = index;
                self->values[index] = value;
                self->tags[index] = static_cast<uint16_t>(tag);
                self->count = static_cast<uint16_t>(self->count + 1);
                return 0;
            }
            index = static_cast<uint16_t>(index + 1);
        } while (index < capacity);
    }
    return 1000;
}
GP4_IMPL(0x005a7b60, SlotTable_Add, "thiscall(ptr[0x18]:{*bytes, 6:u16[0..8], 8:ptr[0x40]:u32{0,1,2,0xffffffff}, 0xc:ptr[0x20]:bytes}, u32, u32, ptr[8]:bytes) -> i32")
