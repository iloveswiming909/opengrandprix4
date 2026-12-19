#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>
// FUNCTION: GP4 0x005a7c10
int32_t __fastcall SlotTable_GetAt(SlotTable* self, void*, uint32_t index, uint32_t* value, uint16_t* tag) {
    uint16_t i = (uint16_t)index;
    if (i > self->capacity) {
        *value = 0;
        *tag = 0;
        return 3;
    }
    *value = self->values[i];
    *tag = self->tags[i];
    return 0;
}
GP4_IMPL(0x005a7c10, SlotTable_GetAt, "thiscall(ptr[0x18]:{*bytes, 6:u16[0..8], 8:ptr[0x40]:bytes, 0xc:ptr[0x20]:bytes}, u32{=0,1,2,3,4,5,6,7,8,9,0xffff,0x10001,0x20003}, ptr[8]:bytes, ptr[8]:bytes) -> i32")
