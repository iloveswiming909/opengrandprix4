#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ItemOwner {
    uint8_t Unknown00[0xc];
    void** Items0C[1];  // each item starts with its vtable
};
#pragma pack(pop)

typedef int(__thiscall* ItemMethod18_t)(void** item, int value);

// Forwards `value` to virtual slot 6 of item `index`.
// FUNCTION: GP4 0x0047f3f0
int __fastcall FUN_0047f3f0(ItemOwner* self, void* /*edx*/, int index, int value) {
    void** item = self->Items0C[index];
    return ((ItemMethod18_t)((void**)*item)[6])(item, value);
}
GP4_IMPL(0x0047f3f0, FUN_0047f3f0, "thiscall(ptr[0x30]:{0xc*8/4:ptr[0x40]:{*bytes, 0:ptr[0x20]:u32{=0x0045ef40,0x004614b0}}}, i32[0..7], i32) -> i32")
