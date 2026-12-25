#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Slot_4e3b10 { int32_t value; int32_t data; };
struct Rec_4e3b10 { uint8_t Unknown00[0x34]; uint8_t enabled; uint8_t Unknown35[3]; };
struct Self_4e3b10 {
    uint8_t Unknown00[0x28];
    Rec_4e3b10* flags;
    uint8_t* items;
    int32_t count;
    uint8_t Unknown34[4];
    uint8_t* fallback;
    Slot_4e3b10* slots;
};
#pragma pack(pop)

static inline int FirstFree(const Self_4e3b10* self) {
    int i = 0;
    while (i < self->count) {
        if (self->slots[i].value == 0) break;
        ++i;
    }
    return i;
}

// FUNCTION: GP4 0x004e3b10
int __fastcall FUN_004e3b10(Self_4e3b10* self, void* /*edx*/, int a, int b, int index, int item, int* handle) {
    if (self->flags[index].enabled == 0) {
        *handle = -1;
        return (int)(self->fallback + index * 8);
    }
    int result = FirstFree(self);
    int free = FirstFree(self);
    int old = *handle;
    if (free < self->count) {
        gp4::stdcall_<0x004e0ef0, void>(self->items + item * 0x38, self->slots, free);
        gp4::thiscall_<0x004e0fc0, void>(self, a, b, self->items + item * 0x38, self->slots, free, old);
        result = free;
    }
    if (*handle != -1) {
        gp4::thiscall_<0x004e3620, void>(self, *handle);
    }
    *handle = result;
    return (int)(self->slots + result);
}
GP4_IMPL(0x004e3b10, FUN_004e3b10, "thiscall(ptr[0x40]:{0x28:ptr[0x100]:u8{0,1}, 0x2c:ptr[0x100]:{8:u32{=0}, 0x40:u32{=0}, 0x78:u32{=0}, 0x14:ptr[0x100]:u32[3..14], 0x4c:ptr[0x100]:u32[3..14], 0x84:ptr[0x100]:u32[3..14]}, 0x30:i32[0..4], 0x38:i32, 0x3c:ptr[0x40]:{0:u32{=0,1}, 8:u32{=0,1}, 16:u32{=0,1}, 24:u32{=0,1}}}, i32, i32, i32[0..3], i32[0..2], ptr[0x10]:{0:i32{=-1,0,1,2}}) -> i32")
