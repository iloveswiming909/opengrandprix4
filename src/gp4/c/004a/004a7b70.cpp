#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Item_004a7b70 {
    uint8_t Unknown00[0x10];
    float Pos10[3];
    uint8_t Unknown1c[0x24];
    uint8_t Hidden40;
    uint8_t Unknown41[3];
    uint32_t Active44;
};
struct Mat_004a7b70 { uint32_t m[16]; };
struct Self_004a7b70 {
    uint8_t Unknown00[4];
    uint8_t* Renderer04;
    uint8_t Unknown08[0x0c];
    Item_004a7b70* Items14[16];
    uint8_t Count54;
};
#pragma pack(pop)

// For each item that is not hidden and is active, transforms its position by the matrix at
// renderer+0x2058 and queues it on the renderer with callback 0x004a76e0, keyed by the depth.
// FUNCTION: GP4 0x004a7b70
void __fastcall FUN_004a7b70(Self_004a7b70* self) {
    for (uint8_t i = 0; i < self->Count54; ++i) {
        Item_004a7b70* item = self->Items14[i];
        if (item->Hidden40 == 0 && item->Active44 != 0) {
            Mat_004a7b70 mat = *reinterpret_cast<Mat_004a7b70*>(self->Renderer04 + 0x2058);
            float out[4];
            gp4::stdcall_<0x0055bd51, int>(out, item->Pos10, &mat);
            gp4::thiscall_<0x0044bf00, int>(self->Renderer04, 0x004a76e0, out[2], self->Items14[i]);
        }
    }
}
GP4_IMPL(0x004a7b70, FUN_004a7b70, "thiscall(ptr[0x58]:{*bytes, 4:ptr[0x24c0]:{0x2058*16/4:f32[-10..10], 0x24a8:u32[0..3], 0x24ac:u32{=8}, 0x24b0:ptr[0x400]:bytes, 0x24b4:ptr[0x40]:bytes}, 0x14*3/4:ptr[0x48]:{0x10*3/4:f32[-10..10], 0x40:u8{=0,1}, 0x44:u32{=0,1}}, 0x54:u8{=0,1,2,3}}) -> void")
