#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457580_Item {  // 0x14 bytes
    uint32_t Flags00;
    uint8_t Unknown04[0xc];
    float Value10;
};

struct Unknown_00457580_Entry {  // 0x34 bytes
    uint8_t Unknown00[8];
    Unknown_00457580_Item** Block08;
    int32_t ItemIndex0c;
    uint8_t Unknown10[0x24];
};

struct Unknown_00457580 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Unknown_00457580_Entry* Entries1b4;
};
#pragma pack(pop)

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)

// Stores `value` in the item of entry `index` (all entries when index is -1) and sets bit 0x40 of its
// flags when the value is below the limit DAT_005f0428, else clears it. eax at the end is what callers
// may read: the last flags word, the entry count after the -1 loop, or the index when nothing was done.
// FUNCTION: GP4 0x00457580
uint32_t __fastcall ItemTable_SetValue(Unknown_00457580* self, void* /*edx*/, float value, int32_t index) {
    if (index == -1) {
        uint32_t result = self->Count1b0;
        if (result != 0) {
            uint32_t i = 0;
            int32_t offset = 0;
            do {
                Unknown_00457580_Entry* entry = reinterpret_cast<Unknown_00457580_Entry*>(reinterpret_cast<uint8_t*>(self->Entries1b4) + offset);
                (*entry->Block08)[entry->ItemIndex0c].Value10 = value;
                Unknown_00457580_Item* item = &(*entry->Block08)[entry->ItemIndex0c];
                if (item->Value10 < DAT_005f0428) {
                    item->Flags00 |= 0x40u;
                } else {
                    item->Flags00 &= 0xffffffbfu;
                }
                result = self->Count1b0;
                i++;
                offset += 0x34;
            } while (i < result);
        }
        return result;
    }
    Unknown_00457580_Entry* entries = self->Entries1b4;
    if (entries != nullptr && index >= 0 && index < static_cast<int32_t>(self->Count1b0)) {
        Unknown_00457580_Entry* entry = &entries[index];
        (*entry->Block08)[entry->ItemIndex0c].Value10 = value;
        Unknown_00457580_Item* item = &(*entry->Block08)[entry->ItemIndex0c];
        if (item->Value10 < DAT_005f0428) {
            item->Flags00 |= 0x40u;
        } else {
            item->Flags00 &= 0xffffffbfu;
        }
        return item->Flags00;
    }
    return static_cast<uint32_t>(index);
}
GP4_IMPL(0x00457580, ItemTable_SetValue, "thiscall(ptr[0x200]:{0x1b0:u32[0..4], 0x1b4:ptr[0x100]:{8*4/0x34:ptr[0x10]:{0:ptr[0x100]:f32}, 0xc*4/0x34:i32[0..4]}}, f32{=0.0,0.5,1.0,-1.0}, i32{=0xffffffff,0,1,2,3,-2}) -> u32; globals=fuzz:i32")
