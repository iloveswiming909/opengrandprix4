#include <gp4/gp4.h>

// A polymorphic child object; only the vtable slot at +0x1c is used here.
struct Unknown_0047f330_Item {
    virtual int Slot00() = 0;
    virtual int Slot04() = 0;
    virtual int Slot08() = 0;
    virtual int Slot0c() = 0;
    virtual int Slot10() = 0;
    virtual int Slot14() = 0;
    virtual int Slot18() = 0;
    virtual int Slot1c(int arg) = 0;
};
#pragma pack(push, 1)
struct Unknown_0047f330 { uint8_t Unknown00[8]; Unknown_0047f330_Item* Items08[21]; int32_t Count5c; uint8_t Unknown60[0x4]; };
#pragma pack(pop)

// Clamps the selection *selected into 0..count-1, calls virtual +0x1c(0) on every child object, then tail-calls
// +0x1c(1) on the selected one (children are stored from +0x0c; counted from the end).
// FUNCTION: GP4 0x0047f330
int __fastcall FUN_0047f330(Unknown_0047f330* self, void* /*edx*/, int32_t* selected) {
    if (*selected < 0) {
        *selected = 0;
    }
    if (*selected >= self->Count5c) {
        *selected = self->Count5c - 1;
    }
    for (int32_t i = 0; i < self->Count5c; i++) {
        self->Items08[i + 1]->Slot1c(0);
    }
    // The slot sets only al; eax's upper bits are the child count loaded just before the tail jump.
    uint8_t al = (uint8_t)self->Items08[self->Count5c - *selected]->Slot1c(1);
    return (int32_t)(((uint32_t)self->Count5c & 0xffffff00u) | al);
}
GP4_IMPL(0x0047f330, FUN_0047f330, "thiscall(ptr[0x68]:layout=list_0047f3a0, ptr[8]:i32[-3..25]) -> i32")
