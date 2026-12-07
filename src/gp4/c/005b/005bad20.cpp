#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005bad20 {
    Node_005bad20* Next00;
    uint8_t Unknown04[0xc];
    int32_t Key10;
};
struct List_005bad20 {
    uint8_t Unknown00[0x10];
    Node_005bad20* Head10;
};
#pragma pack(pop)

// Finds the node in the list at +0x10 whose key at +0x10 equals `key`; if found calls 0x005ba130 on it with
// `arg` and returns its result, else returns 0 (`ret 8`).
// FUNCTION: GP4 0x005bad20
int32_t __fastcall FUN_005bad20(List_005bad20* self, void* /*edx*/, int32_t key, int32_t arg) {
    Node_005bad20* node = self->Head10;
    if (node == 0) {
        return 0;
    }
    while (node->Key10 != key) {
        node = node->Next00;
        if (node == 0) {
            return 0;
        }
    }
    return gp4::thiscall_<0x005ba130, int32_t>(node, arg);
}
GP4_IMPL(0x005bad20, FUN_005bad20, "thiscall(ptr[0x20]:{0x10:nptr[0x40]:{0:nptr[0x40]:{0:nptr[0x40]:{0:u32{=0}, 0x10:i32{=1,2,3}}, 0x10:i32{=1,2,3}}, 0x10:i32{=1,2,3}}}, i32{=1,2,3}, i32) -> i32")
