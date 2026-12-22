#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005bac50 {
    Node_005bac50* Next00;
    Node_005bac50* Prev04;
    int32_t Value08;
    int32_t Value0c;
    int32_t Value10;
};
struct List_005bac50 {
    uint8_t Unknown00[8];
    int32_t Version08;
    int32_t Count0c;
    Node_005bac50* Head10;
    Node_005bac50* Tail14;
};
#pragma pack(pop)

static inline void ReadField(void* dst, int32_t handle) {
    gp4::cdecl_<0x005c2890, uint32_t>(dst, 4, 1, handle);
}

// Reads the list header (version, count) from the stream, then count nodes, appending each at the tail.
// FUNCTION: GP4 0x005bac50
void __fastcall Menu_ReadNodeList(List_005bac50* self, void* /*edx*/, int32_t handle) {
    ReadField(&self->Version08, handle);
    if (self->Version08 == 0x5ea) {
        self->Version08 = 0x5ea;
    }
    ReadField(&self->Count0c, handle);
    for (int32_t i = 0; i < self->Count0c; i++) {
        Node_005bac50* node = (Node_005bac50*)gp4::cdecl_<0x00446a40, int32_t>(0x14);
        if (node != 0) {
            node = (Node_005bac50*)gp4::thiscall_<0x005ba0c0, int32_t>(node);
        }
        ReadField(&node->Value10, handle);
        ReadField(&node->Value08, handle);
        ReadField(&node->Value0c, handle);
        if (self->Tail14 == 0) {
            self->Tail14 = node;
            self->Head10 = node;
        } else {
            node->Prev04 = self->Tail14;
            self->Tail14->Next00 = node;
            self->Tail14 = node;
        }
    }
}
GP4_IMPL(0x005bac50, Menu_ReadNodeList, "thiscall(ptr[0x40]:{0x14:u32{=0}}, i32[0..7]) -> void; gfields={0x00b47670*32/4:ptr[0x100]:i32{=0,1,2,3,0x5ea}, 0x00b476b0*32/4:i32{=4,5,8,16,40}, 0x00b476d0*32/4:i32{=0,1,2,3}, 0x00b4771b*8/1:u8{=0,0,1}}")
