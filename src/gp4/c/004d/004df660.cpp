#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct SearchNode_004df660 {
    SearchNode_004df660* Next00;
    int32_t Id04;
    int32_t ParentId08;
    float Cost0c;
    float Dist10;
    float Total14;
    uint8_t Pad18[8];
};
struct SceneMgr_004df660 {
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
#define DAT_00a94c1c GP4_GLOBAL(int32_t, 0x00a94c1c)
#define DAT_00a94c20 GP4_GLOBAL(SearchNode_004df660*, 0x00a94c20)
#define DAT_00a94c24 GP4_GLOBAL(SearchNode_004df660*, 0x00a94c24)
#define DAT_00a94c28 GP4_GLOBAL(int32_t, 0x00a94c28)
#define DAT_00a94e40 GP4_GLOBAL(SearchNode_004df660*, 0x00a94e40)
#define DAT_00a94e48 GP4_GLOBAL(int32_t, 0x00a94e48)
#define DAT_00a94e4c GP4_GLOBAL(int32_t, 0x00a94e4c)
#define DAT_00a94e54 GP4_GLOBAL(int32_t, 0x00a94e54)
#define DAT_00662530 GP4_ARRAY(const char, 0x00662530)

// Pops nodes off the open list at 0x00a94e40 until the node whose Id equals the
// target id is found (then writes its ancestor chain out, copies the chain's
// points into the manager's out array and returns 1) or the list runs empty
// (logs "DoSearch() failed." and returns 0). Each non-matching node scans its
// neighbourhood: for every neighbour it computes the point distance plus the
// node cost, checks the closed list at 0x00a94c20 and the remaining open list,
// and may insert a new node into the open list via 0x004df340. The scanned node
// is then pushed onto the closed list.
// FUNCTION: GP4 0x004df660
uint8_t __fastcall C3DANIM_SceneManager_DoSearch(SceneMgr_004df660* self, void* /*edx*/, int32_t arg1, int32_t targetId) {
    for (;;) {
        SearchNode_004df660* node = DAT_00a94e40;
        if (node == nullptr) {
            GP4_IAT(OutputDebugStringA_t, 0x5f0290)(DAT_00662530);
            return 0;
        }
        DAT_00a94e40 = node->Next00;
        DAT_00a94e48 = DAT_00a94e48 - 1;
        int32_t nodeId = node->Id04;
        if (nodeId == targetId) {
            gp4::cdecl_<0x004df470, void>(arg1, node, self);
            for (int32_t i = 0; i < self->Count04; i++) {
                int32_t id = self->Ids08[i];
                self->Out0c[i][0] = self->Points8c[id][0];
                self->Out0c[i][1] = self->Points8c[id][1];
            }
            gp4::thiscall_<0x004e8b30, uint32_t>(DAT_00a94c18, node);
            return 1;
        }
        for (int32_t k = 0; k < self->NeighCount84[nodeId]; k++) {
            int32_t iVar9 = self->NeighPtrs88[nodeId][k];
            gp4::x87::Ext dx = gp4::x87::ext_f32(self->Points8c[iVar9][0]) - gp4::x87::ext_f32(self->Points8c[nodeId][0]);
            gp4::x87::Ext dy = gp4::x87::ext_f32(self->Points8c[iVar9][1]) - gp4::x87::ext_f32(self->Points8c[nodeId][1]);
            float fVar4 = gp4::x87::narrow_f32(gp4::x87::fsqrt(dy * dy + dx * dx) + gp4::x87::ext_f32(node->Cost0c));
            SearchNode_004df660* local_28 = nullptr;
            if (DAT_00a94e48 != 0) {
                SearchNode_004df660* p = DAT_00a94e40;
                while (p != nullptr && p->Id04 != iVar9) p = p->Next00;
                if (p != nullptr) {
                    if (p->Cost0c < fVar4) { DAT_00a94e54 = DAT_00a94e54 + 1; continue; }
                    local_28 = p;
                }
            }
            if (DAT_00a94c28 != 0 && DAT_00a94c20 != nullptr) {
                SearchNode_004df660* q = DAT_00a94c20;
                while (q != nullptr && q->Id04 != iVar9) q = q->Next00;
                if (q != nullptr) {
                    if (q->Cost0c < fVar4) { DAT_00a94e4c = DAT_00a94e4c + 1; continue; }
                    gp4::cdecl_<0x004df3e0, void>(&DAT_00a94c20, iVar9);
                }
            }
            if (local_28 != nullptr) gp4::cdecl_<0x004df3e0, void>(&DAT_00a94e40, iVar9);
            SearchNode_004df660* nn = (SearchNode_004df660*)gp4::thiscall_<0x004e8b00, int32_t>(DAT_00a94c18);
            DAT_00a94c1c = DAT_00a94c1c + 1;
            nn->ParentId08 = nodeId;
            nn->Id04 = iVar9;
            nn->Cost0c = fVar4;
            nn->Next00 = nullptr;
            gp4::x87::Ext dx2 = gp4::x87::ext_f32(self->Points8c[targetId][0]) - gp4::x87::ext_f32(self->Points8c[iVar9][0]);
            gp4::x87::Ext dy2 = gp4::x87::ext_f32(self->Points8c[targetId][1]) - gp4::x87::ext_f32(self->Points8c[iVar9][1]);
            gp4::x87::Ext s2 = gp4::x87::fsqrt(dy2 * dy2 + dx2 * dx2);
            nn->Dist10 = gp4::x87::narrow_f32(s2);
            nn->Total14 = gp4::x87::narrow_f32(s2 + gp4::x87::ext_f32(fVar4));
            gp4::cdecl_<0x004df340, void>(&DAT_00a94e40, nn);
        }
        SearchNode_004df660* oldHead = DAT_00a94c20;
        DAT_00a94c20 = node;
        if (oldHead == nullptr) {
            DAT_00a94c24 = node;
            DAT_00a94c28 = 1;
        } else {
            node->Next00 = oldHead;
            DAT_00a94c28 = DAT_00a94c28 + 1;
        }
    }
}
GP4_IMPL(0x004df660, C3DANIM_SceneManager_DoSearch, "thiscall(ptr[0x100]:{0x08:ptr[0x10]:i32{=0,1,2}, 0x0c:ptr[0x20]:f32{=0.5,1.0,2.0,-1.0}, 0x84:ptr[0x10]:u8{=0,1,2,3}, 0x88:ptr[0xc]:{0:ptr[0x10]:u8{=0}, 4:ptr[0x10]:u8{=0}, 8:ptr[0x10]:u8{=0}}, 0x8c:ptr[0x20]:f32{=0.5,1.0,2.0,-1.0}}, i32, i32{=0}) -> u8; gfields={0x00a94c18:ptr[0x20]:{0:i32{=8}, 4:i32{=0x20}, 0xc:ptr[0x10]:u8{=0}, 0x10:u32{=0x00a94c30}}, 0x00a94c1c:i32{=0,1,2,3}, 0x00a94c20:ptr[0x20]:{0:u32{=0}, 4:i32{=0}, 8:i32{=0xffffffff}, 0xc:f32{=0.5}, 0x10:f32{=0.5}, 0x14:f32{=0.5}}, 0x00a94c24:u32{=0x00a94d40}, 0x00a94c28:i32{=0,1}, 0x00a94e40:u32{=0,0x00a94d40}, 0x00a94e44:u32{=0x00a94d60}, 0x00a94e48:i32{=0,1,2,3}, 0x00a94e4c:i32{=0,1,2,3}, 0x00a94e54:i32{=0,1,2,3}, 0x00a94d40:u32{=0,0x00a94d60}, 0x00a94d44:i32{=1,2}, 0x00a94d48:i32{=0}, 0x00a94d4c:f32{=1.0,2.0}, 0x00a94d50:f32{=1.0}, 0x00a94d54:f32{=1.0}, 0x00a94d60:u32{=0}, 0x00a94d64:i32{=1,2}, 0x00a94d68:i32{=0}, 0x00a94d6c:f32{=1.0,2.0}, 0x00a94d70:f32{=1.0}, 0x00a94d74:f32{=1.0}}")
