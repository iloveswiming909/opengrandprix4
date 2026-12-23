#include <gp4/gp4.h>

#pragma pack(push, 1)
struct PtrList_004fd140 {
    uint8_t Unknown00[4];
    uint32_t Count;
    uint8_t Unknown08[4];
    uint32_t Items[1];
};
#pragma pack(pop)

// Clears GUI list 0xab, fills it with the pointers of the list (count at +4, items from +0xc) and
// then selects the entry given by the second argument.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004fd140
void __stdcall MenuBridge_FillGuiList0xAB_FromPtrList(const PtrList_004fd140* list, int32_t selection) {
    gp4::cdecl_<0x005b4c00, uint8_t>(0xab);
    for (uint32_t i = 0; i < list->Count; ++i) {
        gp4::cdecl_<0x005b4bd0, int32_t>(0xab, i, list->Items[i]);
    }
    gp4::cdecl_<0x005b4b30, int32_t>(0xab, selection);
}
GP4_IMPL(0x004fd140, MenuBridge_FillGuiList0xAB_FromPtrList, "stdcall(ptr[0x100]:{4:u32[0..8]}, i32) -> void")
