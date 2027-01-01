#include <gp4/gp4.h>

#pragma pack(push, 1)
struct MeshNodeFlags {  // 0x94-byte node record
    uint8_t Unknown00[0x90];
    uint8_t Flag90;
    uint8_t Unknown91[3];
};
struct MeshNodeOwner {
    uint8_t Unknown00[0x1b0];
    int32_t NodeCount1B0;
    void* Objects1B4;
    uint8_t Unknown1B8[8];
    MeshNodeFlags* Nodes1C0;
    uint8_t Unknown1C4[0x38];
    int32_t CurrentNode1FC;
};
#pragma pack(pop)

// Returns the flag byte of node `index` (-1: the current node), or 0 when there is no such node.
// Only al is set on that path; both callers test al.
// FUNCTION: GP4 0x00457b40
uint8_t __fastcall FUN_00457b40(MeshNodeOwner* self, void* /*edx*/, int index) {
    if (index == -1) {
        index = self->CurrentNode1FC;
    } else if (!self->Objects1B4 || index < 0 || index >= self->NodeCount1B0) {
        return 0;
    }
    return self->Nodes1C0[index].Flag90;
}
GP4_IMPL(0x00457b40, FUN_00457b40, "thiscall(ptr[0x200]:{0x1b0:i32[0..8], 0x1b4:u32{=0,1,1,1}, 0x1c0:ptr[0x4a0]:bytes, 0x1fc:i32[0..7]}, i32{=0xffffffff,0xffffffff,0,1,2,3,5,7,8,0xfffffffe}) -> u8")
