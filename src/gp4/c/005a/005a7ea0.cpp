#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>

typedef void (__thiscall *SlotTable_Virtual1c)(SlotTable* self);

// Inserts a value and its tag in front of the entry holding `before`, shifting the later entries up.
// Returns 1000 when the table is full and 0x3ec when `before` is not found.
// FUNCTION: GP4 0x005a7ea0
int32_t __fastcall FUN_005a7ea0(SlotTable* self, void* /*edx*/, uint32_t value, uint16_t tag, uint32_t before) {
    reinterpret_cast<SlotTable_Virtual1c>(self->vtable[7])(self);
    int count = self->count;
    int capacity = self->capacity;
    if (count + 1 > capacity) {
        return 1000;
    }
    for (int i = 0; i < capacity; i++) {
        if (self->values[i] == before) {
            for (int j = count; j > i; j--) {
                self->values[j] = self->values[j - 1];
                self->tags[j] = self->tags[j - 1];
            }
            self->values[i] = value;
            self->tags[i] = tag;
            self->count++;
            return 0;
        }
    }
    return 0x3ec;
}
GP4_IMPL(0x005a7ea0, FUN_005a7ea0, "thiscall(ptr[0x20]:{0:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 4:u16[0..6], 6:u16[0..8], 8:ptr[0x40]:u32[0..3], 0xc:ptr[0x40]:bytes}, i32, i32, i32[0..3]) -> i32")
