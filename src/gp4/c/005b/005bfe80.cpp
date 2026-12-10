#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

#pragma pack(push, 1)
struct Node_005bfe80 {
    int32_t Key00;
    uint8_t Unknown04[0xc];
    void* Target10;
    uint32_t Unknown14;
    Node_005bfe80* Next18;
};
#pragma pack(pop)

// If enabled, finds the node in the list at +0x174 (next link at +0x18) whose key is index - 1 and runs 0x005d1fa0(0, 1)
// on that node's object at +0x10.
// FUNCTION: GP4 0x005bfe80
void __fastcall FUN_005bfe80(Class_005fa138* self, void* /*edx*/, char enabled, int32_t index) {
    if (enabled != 0) {
        Node_005bfe80* node = static_cast<Node_005bfe80*>(self->field_174);
        if (node != nullptr) {
            while (node->Key00 != index - 1) {
                node = node->Next18;
                if (node == nullptr) {
                    return;
                }
            }
            gp4::thiscall_<0x005d1fa0, int>(node->Target10, 0, 1);
        }
    }
}
GP4_IMPL(0x005bfe80, FUN_005bfe80, "thiscall(ptr[0x200]:{0x174:nptr[0x20]:{0:i32[0..3], 0x10:ptr[0x20]:{0xc:u32{=0}}, 0x18:nptr[0x20]:{0:i32[0..3], 0x10:ptr[0x20]:{0xc:u32{=0}}, 0x18:nptr[0x20]:{0:i32[0..3], 0x10:ptr[0x20]:{0xc:u32{=0}}}}}}, u8, i32[0..4]) -> void")
