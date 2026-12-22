#include <gp4/gp4.h>

#pragma pack(push, 1)
struct IdNode_004df470 {
    IdNode_004df470* Next00;
    int32_t Id04;
    int32_t ParentId08;
};
struct IdChain_004df470 {
    int32_t Unknown00;
    int32_t Count04;
    int32_t* Ids08;
};
#pragma pack(pop)

#define DAT_00a94c20 GP4_GLOBAL(IdNode_004df470*, 0x00a94c20)
#define DAT_00a94c28 GP4_GLOBAL(int32_t, 0x00a94c28)

static IdNode_004df470* FindNode_004df470(int32_t id) {
    if (DAT_00a94c28 != 0) {
        for (IdNode_004df470* p = DAT_00a94c20; p != nullptr; p = p->Next00) {
            if (p->Id04 == id) {
                return p;
            }
        }
    }
    return nullptr;
}

// Writes the ancestor chain of `item` into an id array: the item's own id at the highest index, then each
// ancestor id (following ParentId08 through the global node list until -1) at descending indexes. Count04
// of the output counts the entries.
// FUNCTION: GP4 0x004df470
void __cdecl C3DANIM_WriteAncestorChain(uint32_t /*unused*/, IdNode_004df470* item, IdChain_004df470* out) {
    out->Count04 = 1;
    IdNode_004df470* node = FindNode_004df470(item->ParentId08);
    for (int32_t id = node->ParentId08; id != -1;) {
        IdNode_004df470* p = FindNode_004df470(id);
        out->Count04 = out->Count04 + 1;
        id = p->ParentId08;
    }
    int32_t idx = out->Count04;
    out->Count04 = idx + 1;
    out->Ids08[idx] = item->Id04;
    int32_t parentId = node->ParentId08;
    for (;;) {
        idx--;
        if (parentId == -1) {
            out->Ids08[idx] = node->Id04;
            return;
        }
        out->Ids08[idx] = node->Id04;
        node = FindNode_004df470(node->ParentId08);
        parentId = node->ParentId08;
    }
}
GP4_IMPL(0x004df470, C3DANIM_WriteAncestorChain, "cdecl(u32, ptr[0x10]:{4:u32[0..9], 8:u32{=4,5,6}}, ptr[0x10]:{8:ptr[0x40]:bytes}) -> void; gfields={0x00a94c28:u32{=1,2}, 0x00a94c20:ptr[0x10]:{0:ptr[0x10]:{0:ptr[0x10]:{0:ptr[0x10]:{0:u32{=0}, 4:u32{=6}, 8:u32{=0xffffffff}}, 4:u32{=5}, 8:u32{=6}}, 4:u32{=4}, 8:u32{=5}}, 4:u32{=7}, 8:u32{=0xffffffff}}}")
