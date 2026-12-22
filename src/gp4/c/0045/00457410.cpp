#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457410_Block {
    uint32_t* Flags00;
    uint8_t Unknown04[0x10];
    uint32_t* Items14;   // 0x24-byte items, dword at +0
    uint8_t* Records18;  // 0x88-byte records
};

struct Unknown_00457410_Entry {  // 0x34 bytes
    uint8_t Unknown00[8];
    Unknown_00457410_Block* Block08;
    int32_t ItemIndex0c;
    uint8_t Unknown10[0x24];
};

struct Unknown_00457410 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Unknown_00457410_Entry* Entries1b4;
};
#pragma pack(pop)

static void Apply(Unknown_00457410_Entry* e) {
    Unknown_00457410_Block* b = e->Block08;
    b->Items14[e->ItemIndex0c * 9] = *(uint32_t*)(b->Records18 + 0x80 + e->ItemIndex0c * 0x88);
    b = e->Block08;
    b->Flags00[e->ItemIndex0c * 5] |= *(uint32_t*)(b->Records18 + 0x84 + e->ItemIndex0c * 0x88);
}

// Copies the record fields into the item table for entry `index` (-1 = every entry).
// FUNCTION: GP4 0x00457410
void __fastcall ItemTable_CopyRecord(Unknown_00457410* self, void* /*edx*/, int32_t index) {
    if (index == -1) {
        for (uint32_t i = 0; i < self->Count1b0; i++) {
            Apply(self->Entries1b4 + i);
        }
        return;
    }
    Unknown_00457410_Entry* entries = self->Entries1b4;
    if (entries != nullptr && index >= 0 && index < (int32_t)self->Count1b0) {
        Apply(entries + index);
    }
}
GP4_IMPL(0x00457410, ItemTable_CopyRecord,
         "thiscall(ptr[0x210]:{0x1b0:u32[0..4], 0x1b4:ptr[0x100]:{8*5/0x34:ptr[0x40]:{0:ptr[0x100]:bytes, 0x14:ptr[0x100]:bytes, 0x18:ptr[0x400]:bytes}, 0xc*5/0x34:i32[0..5]}}, i32{=-1,-2,0,1,2,3,4}) -> void")
