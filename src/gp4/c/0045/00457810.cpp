#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457810_Block {
    uint8_t* Items00;  // array of 0x14-byte items, a dword of flags at +0
};

struct Unknown_00457810_Entry {  // 0x34 bytes
    uint8_t Unknown00[8];
    Unknown_00457810_Block* Block08;
    int32_t ItemIndex0c;
    uint8_t Unknown10[0x24];
};

struct Unknown_00457810 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Unknown_00457810_Entry* Entries1b4;
};
#pragma pack(pop)

// Sets or clears bit 5 of the flags of the item of entry `index` (-1 = every entry).
// FUNCTION: GP4 0x00457810
uint32_t __fastcall PrepareMesh(Unknown_00457810* self, void* /*edx*/, char on, int32_t index) {
    if (index == -1) {
        for (uint32_t i = 0; i < self->Count1b0; i++) {
            const Unknown_00457810_Entry* e = self->Entries1b4 + i;
            uint32_t* flags = (uint32_t*)(e->Block08->Items00 + e->ItemIndex0c * 0x14);
            if (on != 0) {
                *flags |= 0x20;
            } else {
                *flags &= 0xffffffdfu;
            }
        }
        return self->Count1b0;
    }
    if (self->Entries1b4 != nullptr && index >= 0 && index < (int32_t)self->Count1b0) {
        const Unknown_00457810_Entry* e = self->Entries1b4 + index;
        uint32_t* flags = (uint32_t*)(e->Block08->Items00 + e->ItemIndex0c * 0x14);
        if (on != 0) {
            *flags |= 0x20;
            return (uint32_t)(uintptr_t)flags;
        }
        *flags &= 0xffffffdfu;
        return (uint32_t)(uintptr_t)flags;
    }
    return (uint32_t)index;
}
GP4_IMPL(0x00457810, PrepareMesh,
         "thiscall(ptr[0x210]:{0x1b0:i32[0..4], 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes}, 0xc*4/0x34:i32[0..5]}}, i32{0,1}, i32{=-1,-2,0,1,2,3,4,5}) -> u32")
