#include <gp4/gp4.h>

#pragma pack(push, 1)
struct TextureSlot {
    void* Unknown00;
    uint8_t Unknown04[0x48];
};
struct TextureSlotOwner {
    uint8_t Unknown00[8];
    uint32_t SlotCount;
    uint8_t Unknown0c[0x18];
    TextureSlot* Slots;
    uint8_t Unknown28[4];
    void** Objects;
    uint8_t Unknown30[0x14];
    uint32_t ObjectCount;
};
#pragma pack(pop)

// Test inputs pin both callees to their short paths.
// FUNCTION: GP4 0x00450fa0
void __fastcall RebuildAllTextureSlots(TextureSlotOwner* self) {
    for (uint32_t i = 0; i < self->SlotCount; i++) {
        if (self->Slots[i].Unknown00 != 0) {
            gp4::thiscall_<0x0044f5f0, void>(self, i);
        }
    }
    for (uint32_t j = 0; j < self->ObjectCount; j++) {
        if (self->Objects[j] != 0) {
            gp4::thiscall_<0x00458320, void>(self->Objects[j]);
        }
    }
}
GP4_IMPL(0x00450fa0, RebuildAllTextureSlots, "thiscall(ptr[0x100]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 8:u32[0..3], 0x20:u8{=0}, 0x24:ptr[0xe4]:{0:u32{=0,1}, 0x4c:u32{=0,1}, 0x98:u32{=0,1}, 8:u8{=1}, 0x54:u8{=1}, 0xa0:u8{=1}, 0xc:u32{=0x16}, 0x58:u32{=0x16}, 0xa4:u32{=0x16}}, 0x2c:ptr[0x10]:{0:nptr[0x2a0]:{0xa0:u8{=0}, 0x1a4:u32{=0}, 0x1b0:u32{=0}}, 4:nptr[0x2a0]:{0xa0:u8{=0}, 0x1a4:u32{=0}, 0x1b0:u32{=0}}, 8:nptr[0x2a0]:{0xa0:u8{=0}, 0x1a4:u32{=0}, 0x1b0:u32{=0}}}, 0x44:u32[0..3]}) -> void; comfail=off")
