#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>


// Searches the first Count06 words of the table at +0xc for the (low word of the) id; on a hit stores
// its index through the out pointer and returns 0, otherwise returns 0x3ea.
// FUNCTION: GP4 0x005a7e50
int32_t __fastcall SlotTable_FindTag(SlotTable* self, void* /*edx*/, int16_t id, uint16_t* out) {
    uint16_t i = 0;
    if (self->capacity != 0) {
        do {
            if ((*reinterpret_cast<int16_t**>(const_cast<void*>(static_cast<const void*>(&self->tags))))[i] == id) {
                *out = i;
                return 0;
            }
            i = (uint16_t)(i + 1);
        } while (i < self->capacity);
    }
    return 0x3ea;
}
GP4_IMPL(0x005a7e50, SlotTable_FindTag, "thiscall(ptr[0x20]:{6:u16[0..8], 0xc:ptr[0x20]:i16[0..3]}, i32[-1..5], ptr[4]:bytes) -> i32")
