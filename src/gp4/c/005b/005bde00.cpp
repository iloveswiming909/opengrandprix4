#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

#pragma pack(push, 1)
struct Node_005bde00 {
    int32_t key;
    uint8_t pad04[4];
    int32_t value;
    uint8_t pad0c[0xc];
    Node_005bde00* next;
};
#pragma pack(pop)


// Looks up the node in the list at +0x174 whose key matches *field_14c (or uses the value at +0x34 when
// field_14c is null) and passes it to 0x005bb540 on the object 0x00b2ee40 with a position offset.
// FUNCTION: GP4 0x005bde00
void __fastcall FUN_005bde00(Class_005fa138* self)
{
    float y = 0.0f;
    float x = 0.0f;
    uint8_t* cam = GP4_GLOBAL(uint8_t*, 0x00b4763c);
    if (cam != 0) {
        y = *(float*)(cam + 0x4c) + GP4_GLOBAL(float, 0x005fa118);
        x = *(float*)(cam + 0x50) + GP4_GLOBAL(float, 0x005fa114);
    }
    int32_t arg;
    if (self->field_14c == 0) {
        arg = (int32_t)self->field_34;
    } else {
        Node_005bde00* node = (Node_005bde00*)self->field_174;
        if (node == 0) {
            return;
        }
        while (node->key != *(int32_t*)self->field_14c) {
            node = node->next;
            if (node == 0) {
                return;
            }
        }
        arg = node->value;
    }
    gp4::thiscall_<0x005bb540, void>((void*)0x00b2ee40, y, x, arg);
}
GP4_IMPL(0x005bde00, FUN_005bde00, "thiscall(ptr[0x180]:{0x34:u32{=0}, 0x14c:nptr[0x10]:{0:i32[0..3]}, 0x174:nptr[0x20]:{0:i32[0..3], 8:u32{=0}, 0x18:nptr[0x20]:{0:i32[0..3], 8:u32{=0}, 0x18:nptr[0x20]:{0:i32[0..3], 8:u32{=0}, 0x18:u32{=0}}}}}) -> void; gfields={0x00b4763c:nptr[0x60]:{0x4c:f32[-100..100], 0x50:f32[-100..100]}}")
