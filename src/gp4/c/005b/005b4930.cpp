#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#pragma pack(push, 1)
struct FUN_005b4930_Node {
    FUN_005b4930_Node* Next00;
    uint32_t Field04;
    uint32_t Field08;
    uint32_t Field0c;
    uint32_t Field10;
    uint32_t Field14;
};
#pragma pack(pop)

// Frees the list at 0x00b2dd04, moves the node at 0x00b2dd1c onto it, then clones the list returned by
// 0x005b6550 (for the GUI manager at 0x00b2dd0c) onto its front and releases the returned list.
// Returns the new list head.
// FUNCTION: GP4 0x005b4930
int32_t __cdecl FUN_005b4930() {
    if (GP4_GLOBAL(void*, 0x00b2dd0c) == nullptr) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("Draw Failed: Menu Not Initialised!\n");
        return 0;
    }

    FUN_005b4930_Node* node = GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd04);
    while (node != nullptr) {
        FUN_005b4930_Node* next = node->Next00;
        gp4::thiscall_<0x005ae990, void>(node);
        gp4::cdecl_<0x00446a60, int>(node);
        node = next;
    }
    GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd04) = nullptr;

    FUN_005b4930_Node* src = reinterpret_cast<FUN_005b4930_Node*>(
        gp4::thiscall_<0x005b6550, int32_t>(GP4_GLOBAL(void*, 0x00b2dd0c)));
    if (GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd1c) != nullptr) {
        FUN_005b4930_Node* n = reinterpret_cast<FUN_005b4930_Node*>(gp4::cdecl_<0x00446a40, int32_t>(0x18));
        if (n != nullptr) {
            gp4::thiscall_<0x005b4600, int32_t>(n);
        }
        n->Field04 = GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd1c)->Field04;
        n->Field08 = GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd1c)->Field08;
        n->Next00 = GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd04);
        FUN_005b4930_Node* old = GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd1c);
        GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd04) = n;
        if (old != nullptr) {
            gp4::thiscall_<0x005ae990, void>(old);
            gp4::cdecl_<0x00446a60, int>(old);
        }
        GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd1c) = old;
    }

    if (src != nullptr) {
        FUN_005b4930_Node* p = src;
        do {
            FUN_005b4930_Node* n = reinterpret_cast<FUN_005b4930_Node*>(gp4::cdecl_<0x00446a40, int32_t>(0x18));
            if (n != nullptr) {
                gp4::thiscall_<0x005b4600, int32_t>(n);
            }
            n->Field04 = p->Field04;
            n->Field08 = p->Field08;
            n->Field0c = p->Field0c;
            n->Field10 = p->Field10;
            n->Field14 = p->Field14;
            n->Next00 = GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd04);
            p = p->Next00;
            GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd04) = n;
        } while (p != nullptr);

        FUN_005b4930_Node* q = src;
        while (q != nullptr) {
            FUN_005b4930_Node* next = q->Next00;
            gp4::thiscall_<0x005b7bd0, int32_t>(q);
            gp4::cdecl_<0x00446a60, int>(q);
            q = next;
        }
        GP4_GLOBAL(uint32_t, 0x00b47670) = 0;
    }
    return static_cast<int32_t>(reinterpret_cast<uintptr_t>(GP4_GLOBAL(FUN_005b4930_Node*, 0x00b2dd04)));
}
GP4_IMPL(0x005b4930, FUN_005b4930, "cdecl() -> i32; gfields={0x00b2dd0c:nptr[0x26d0]:{0x2694:u8{=1}, 0x2696:u8{=0}}, 0x00b2dd04:nptr[0x18]:{0:nptr[0x18]:{0:u32{=0}}}, 0x00b2dd1c:nptr[0x18]:bytes, 0x00b47670:nptr[0x18]:{0:nptr[0x18]:{0:u32{=0}, 4:u32, 8:u32, 0xc:u32, 0x10:u32, 0x14:u32}, 4:u32, 8:u32, 0xc:u32, 0x10:u32, 0x14:u32}, 0x00b2dcf8:u8{=0}, 0x00b1d3dc:u32{=0}}")
