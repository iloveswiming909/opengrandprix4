#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct SearchNode_004df540 {
    SearchNode_004df540* Next00;
    int32_t Id04;
    int32_t ParentId08;
    float Cost0c;
    float Dist10;
    float Total14;
    uint8_t Pad18[8];
};
struct SceneMgr_004df540 {
    uint8_t Pad00[4];
    int32_t Count04;
    int32_t* Ids08;
    float (*Out0c)[2];
    uint8_t Pad10[0x74];
    int8_t* NeighCount84;
    int8_t** NeighPtrs88;
    float (*Points8c)[2];
};
#pragma pack(pop)

typedef int (__stdcall *OutputDebugStringA_t)(const char*);

#define DAT_00a94c18 GP4_GLOBAL(void*, 0x00a94c18)
#define DAT_00a94c20 GP4_GLOBAL(SearchNode_004df540*, 0x00a94c20)
#define DAT_00a94c24 GP4_GLOBAL(SearchNode_004df540*, 0x00a94c24)
#define DAT_00a94c28 GP4_GLOBAL(int32_t, 0x00a94c28)
#define DAT_00a94e40 GP4_GLOBAL(SearchNode_004df540*, 0x00a94e40)
#define DAT_00a94e44 GP4_GLOBAL(SearchNode_004df540*, 0x00a94e44)
#define DAT_00a94e48 GP4_GLOBAL(int32_t, 0x00a94e48)
#define DAT_00a94e4c GP4_GLOBAL(int32_t, 0x00a94e4c)
#define DAT_00a94e50 GP4_GLOBAL(int32_t, 0x00a94e50)
#define DAT_00a94e54 GP4_GLOBAL(int32_t, 0x00a94e54)
#define DAT_00662500 GP4_ARRAY(const char, 0x00662500)

// Allocates a search node from the pool at the manager object 0x00a94c18 (slot allocator
// 0x004e8b00), fills its id (arg2), parent (-1), cost 0 and the 80-bit x87 distance between
// the arg3 and arg2 points of the scene manager, then links the node onto the open list at
// 0x00a94e40 (both lists are reset first, so the non-empty-list branch below only runs if the
// slot allocator's used-flags alias the list head) and runs C3DANIM_SceneManager_DoSearch.
// The manager's scratch buffer is zeroed via 0x004e8ae0 on both exits; a failed search logs
// "Search failed. Returning start and end nodes.".
// The test spec pins the target id and the neighbourhood ids to the target so the search
// succeeds through a neighbourhood node (whose parent is then on the closed list); a lead
// layout for the scene manager would let these vary naturally.
// FUNCTION: GP4 0x004df540
uint8_t __fastcall FUN_004df540(SceneMgr_004df540* self, void* /*edx*/, int32_t arg1, int32_t arg2, int32_t arg3) {
    DAT_00a94e48 = 0;
    DAT_00a94e40 = nullptr;
    DAT_00a94e44 = nullptr;
    DAT_00a94c28 = 0;
    DAT_00a94c20 = nullptr;
    DAT_00a94c24 = nullptr;
    SearchNode_004df540* node = (SearchNode_004df540*)gp4::thiscall_<0x004e8b00, int32_t>(DAT_00a94c18);
    node->Cost0c = 0.0f;
    gp4::x87::Ext dx = gp4::x87::ext_f32(self->Points8c[arg3][0]) - gp4::x87::ext_f32(self->Points8c[arg2][0]);
    gp4::x87::Ext dy = gp4::x87::ext_f32(self->Points8c[arg3][1]) - gp4::x87::ext_f32(self->Points8c[arg2][1]);
    node->ParentId08 = -1;
    node->Id04 = arg2;
    gp4::x87::Ext sum = (dy * dy) + (dx * dx);
    node->Next00 = nullptr;
    float dist = gp4::x87::narrow_f32(gp4::x87::fsqrt(sum));
    node->Dist10 = dist;
    node->Total14 = dist;
    self->Count04 = 0;
    SearchNode_004df540* oldHead = DAT_00a94e40;
    DAT_00a94e40 = node;
    if (oldHead == nullptr) {
        DAT_00a94e44 = node;
        DAT_00a94e48 = 1;
    } else {
        node->Next00 = oldHead;
        DAT_00a94e48 = DAT_00a94e48 + 1;
    }
    DAT_00a94e50 = 0;
    DAT_00a94e4c = 0;
    DAT_00a94e54 = 0;
    uint8_t found = gp4::thiscall_<0x004df660, uint8_t>(self, arg1, arg3);
    if (found == 0) {
        gp4::thiscall_<0x004e8ae0, int32_t>(DAT_00a94c18);
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(DAT_00662500);
        return 0;
    }
    gp4::thiscall_<0x004e8ae0, int32_t>(DAT_00a94c18);
    return 1;
}
GP4_IMPL(0x004df540, FUN_004df540, "thiscall(ptr[0x100]:{0x08:ptr[0x10]:i32{=0,1,2}, 0x0c:ptr[0x20]:f32{=0.5,1.0,2.0,-1.0}, 0x84:ptr[0x10]:u8{=0,1}, 0x88:ptr[0xc]:{0:ptr[0x10]:u8{=1}, 4:ptr[0x10]:u8{=1}, 8:ptr[0x10]:u8{=1}}, 0x8c:ptr[0x20]:f32{=0.5,1.0,2.0,-1.0}}, i32, i32{=0,2}, i32{=1}) -> u8; gfields={0x00a94c18:ptr[0x20]:{0:i32{=8}, 4:i32{=0x20}, 0xc:ptr[0x20]:u8{=0}, 0x10:u32{=0x00a94c30}}, 0x00a94c1c:i32{=0,1,2,3}}")
