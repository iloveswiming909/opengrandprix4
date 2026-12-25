#include <gp4/gp4.h>

#pragma pack(push, 1)
struct IdNode_004df3e0 {
    IdNode_004df3e0* Next00;
    int32_t Id04;
};
struct IdList_004df3e0 {
    IdNode_004df3e0* Head00;
    IdNode_004df3e0* Tail04;
    int32_t Count08;
};
#pragma pack(pop)

#define DAT_00a94c18 GP4_GLOBAL(void*, 0x00a94c18)

// Removes the first node with `id` from the singly linked list and returns it to the pool.
// FUNCTION: GP4 0x004df3e0
void __cdecl FUN_004df3e0(IdList_004df3e0* list, int32_t id) {
    if (list->Count08 == 0) {
        return;
    }
    IdNode_004df3e0* prev = list->Head00;
    if (prev->Id04 == id) {
        list->Head00 = prev->Next00;
        list->Count08--;
        gp4::thiscall_<0x004e8b30, uint32_t>(DAT_00a94c18, prev);
        return;
    }
    for (IdNode_004df3e0* cur = prev->Next00; cur->Next00 != nullptr; cur = prev->Next00) {
        if (cur->Id04 == id) {
            IdNode_004df3e0* found = prev->Next00;
            prev->Next00 = found->Next00;
            gp4::thiscall_<0x004e8b30, uint32_t>(DAT_00a94c18, found);
            list->Count08--;
            return;
        }
        prev = cur;
    }
    IdNode_004df3e0* last = prev->Next00;
    if (last->Id04 == id) {
        prev->Next00 = nullptr;
        list->Tail04 = prev;
        list->Count08--;
        gp4::thiscall_<0x004e8b30, uint32_t>(DAT_00a94c18, last);
    }
}
GP4_IMPL(0x004df3e0, FUN_004df3e0, "cdecl(ptr[0xc]:{0:ptr[8]:{0:ptr[8]:{0:nptr[8]:{0:nptr[8]:{0:u32{=0}, 4:u32[0..4]}, 4:u32[0..4]}, 4:u32[0..4]}, 4:u32[0..4]}, 4:u32[0..3], 8:u32[0..3]}, u32[0..4]) -> void; gfields={0x00a94c18:ptr[0x20]:{4:i32{=0x10000}, 0xc:ptr[0x8000]:bytes, 0x10:i32{=0}}}")
