#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c3b70_Node {
    uint8_t Unknown00[0xe8];
    Unknown_005c3b70_Node* Next;
};
struct Unknown_005c3b70 {
    uint8_t Unknown00[0x10];
    Unknown_005c3b70_Node* Head;
    uint8_t Unknown14[8];
    int32_t Value1c;
};
#pragma pack(pop)

// Writes the node count of the list at +0x10 to the stream, then (when not empty) the dword at +0x1c,
// then each node through FUN_005c3510.
// FUNCTION: GP4 0x005c3b70
void __fastcall FUN_005c3b70(Unknown_005c3b70* self, void* /*edx*/, int stream) {
    int count = 0;
    Unknown_005c3b70_Node* node;
    for (node = self->Head; node != 0; node = node->Next) {
        ++count;
    }
    gp4::cdecl_<0x005c2910, int>(&count, 4, 1, stream);
    if (count != 0) {
        gp4::cdecl_<0x005c2910, int>(&self->Value1c, 4, 1, stream);
    }
    for (node = self->Head; node != 0; node = node->Next) {
        gp4::thiscall_<0x005c3510, void>(node, stream);
    }
}
GP4_IMPL(0x005c3b70, FUN_005c3b70, "thiscall(ptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, i32{=0,1}) -> void; gfields={0x00b476f8*2/4:ptr[0x40]:{0:ptr[0x100]:bytes, 4:i32{=0x100}, 0xc:u32{=0x10a}, 0x18:i32{=0x1000}}}")
