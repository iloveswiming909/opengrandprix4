#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

#pragma pack(push, 1)
// Entry of the list at +0x170: a hit rectangle and a next link.
struct HitNode_005bfc30 {
    uint32_t Id;
    float Left;
    float Top;
    float Right;
    float Bottom;
    uint32_t Value14;
    uint32_t Value18;
    uint8_t Unknown1c[4];
    HitNode_005bfc30* Next;
};
// Entry of the list at +0x174: an id, a value at +0x14 and a next link at +0x18.
struct IdNode_005bfc30 {
    uint32_t Id;
    uint8_t Unknown04[0x10];
    uint32_t Value14;
    IdNode_005bfc30* Next;
};
#pragma pack(pop)

// Pointer move handler: finds the entry of the list at +0x170 whose rectangle contains the point
// (relative to the origin +0x84/+0x88), restyles the old and new entries through 0x005cf650.
// FUNCTION: GP4 0x005bfc30
uint8_t __fastcall FUN_005bfc30(Class_005fa138* self, void* /*edx*/, float x, float y) {
    x = x - self->field_84;
    HitNode_005bfc30* node = GP4_FIELD(HitNode_005bfc30*, self, 0x170);
    y = y - self->field_88;
    GP4_FIELD(float, self, 0x168) = x;
    GP4_FIELD(float, self, 0x16c) = y;
    for (;;) {
        if (node == 0) {
            if (GP4_FIELD(HitNode_005bfc30*, self, 0x170) == 0)
                return 0;
            gp4::thiscall_<0x005bfba0, int>(self);
            return 1;
        }
        if (gp4::thiscall_<0x005c0200, uint8_t>(self, node->Id) == 0 && node->Left < x && x < node->Right &&
            node->Top < y && y < node->Bottom)
            break;
        node = node->Next;
    }
    HitNode_005bfc30* old = (HitNode_005bfc30*)self->field_14c;
    if (old == node)
        return 1;
    void* list = (uint8_t*)self + 0xf4;
    if (old != 0)
        gp4::thiscall_<0x005cf650, int>(list, old->Value14, old->Value18, self->field_74[1], GP4_FIELD(uint32_t, self, 0x138));
    self->field_14c = node;
    gp4::thiscall_<0x005cf650, int>(list, node->Value14, node->Value18, self->field_74[2], GP4_FIELD(uint32_t, self, 0x13c));
    IdNode_005bfc30* item = (IdNode_005bfc30*)self->field_174;
    if (item == 0)
        return 1;
    while (item->Id != *(uint32_t*)self->field_14c) {
        item = item->Next;
        if (item == 0)
            return 1;
    }
    gp4::thiscall_<0x005d1fa0, int>((void*)(uintptr_t)item->Value14, 0, 1);
    return 1;
}
GP4_IMPL(0x005bfc30, FUN_005bfc30, "thiscall(ptr[0x180]:{0x84:f32{=0,1}, 0x88:f32{=0,1}, 0xfc:u32{=0}, 0x14c:nptr[0x40]:bytes, 0x170:nptr[0x30]:{0:u32{=1,2,3}, 4:f32{=0,1,2}, 8:f32{=0,1,2}, 0xc:f32{=3,4,5}, 0x10:f32{=3,4,5}, 0x20:nptr[0x30]:{0:u32{=1,2,3}, 4:f32{=0,1,2}, 8:f32{=0,1,2}, 0xc:f32{=3,4,5}, 0x10:f32{=3,4,5}, 0x20:u32{=0}}}, 0x174:nptr[0x20]:{0:u32{=1,2,3}, 0xc:u8{=0,1}, 0x14:ptr[0x20]:{0xc:u32{=0}}, 0x18:nptr[0x20]:{0:u32{=1,2,3}, 0xc:u8{=0,1}, 0x14:ptr[0x20]:{0xc:u32{=0}}, 0x18:u32{=0}}}}, f32{=0.5,1.5,2.5,3.5,4.5}, f32{=0.5,1.5,2.5,3.5,4.5}) -> u8")
