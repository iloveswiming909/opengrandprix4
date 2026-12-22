#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005b9560 {
    int32_t Key00;
    char* Name04;
    uint8_t Unknown08[0x100];
    Node_005b9560* Next108;
};
struct List_005b9560 {
    Node_005b9560* Head00;
};
#pragma pack(pop)

static inline void ReadField(void* dst, int32_t size, int32_t handle) {
    gp4::cdecl_<0x005c2890, uint32_t>(dst, size, 1, handle);
}

// Reads a count from the stream, then count-1 records (key, zero-terminated name), pushing each
// at the head of the singly linked list.
// FUNCTION: GP4 0x005b9560
void __fastcall Menu_ReadNameList(List_005b9560* self, void* /*edx*/, int32_t handle) {
    int32_t count;
    char buffer[0x100];
    ReadField(&count, 4, handle);
    for (int32_t i = 0; i < count - 1; i++) {
        Node_005b9560* node = (Node_005b9560*)gp4::cdecl_<0x00446a40, int32_t>(0x10c);
        if (node != 0) {
            node = (Node_005b9560*)gp4::thiscall_<0x005b94d0, int32_t>(node);
        }
        ReadField(node, 4, handle);
        char* p = buffer;
        do {
            p++;
            ReadField(p, 1, handle);
        } while (*p != 0);
        uint32_t len = 0;
        while (buffer[1 + len] != 0) len++;
        len++;
        for (uint32_t k = 0; k < len; k++) node->Name04[k] = buffer[1 + k];
        node->Next108 = self->Head00;
        self->Head00 = node;
    }
}
GP4_IMPL(0x005b9560, Menu_ReadNameList, "thiscall(ptr[0x10]:{0:nptr[0x10c]:bytes}, i32[0..7]) -> void; gfields={0x00b47670*32/4:ptr[0x1000]:{4*60/1:u8{=0,0x41,0x42}, 0:i32{=1,2,3,4}}, 0x00b476b0*32/4:i32{=0x1000}, 0x00b476d0*32/4:i32{=0}, 0x00b4771b*8/1:u8{=0}}")
