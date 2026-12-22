#include <gp4/gp4.h>

#define DAT_009fb344 GP4_GLOBAL(int32_t, 0x009fb344)

#pragma pack(push, 1)
struct TreeNode {
    int32_t Child[4];
    uint8_t Unknown10[0x2c];
};
struct TreeTable {
    uint8_t Unknown00[0xc];
    TreeNode* Nodes0c;
};
#pragma pack(pop)

// Sums the leaf values below node `index` of the 0x3c-byte-record tree at +0x0c (a first field of -1 marks a leaf
// whose value is at +0x0c). Every child that sums to zero is replaced by the marker -2 and counted in DAT_009fb344.
// FUNCTION: GP4 0x0045c860
int __fastcall Tree_SumLeaves(TreeTable* self, void* /*edx*/, int index) {
    uint32_t off = (uint32_t)index * 0x3c;
    if (*(int32_t*)((uint8_t*)self->Nodes0c + off) == -1) {
        return *(int32_t*)((uint8_t*)self->Nodes0c + off + 0xc);
    }
    int s0 = gp4::thiscall_<0x0045c860, int>(self, *(int32_t*)((uint8_t*)self->Nodes0c + off));
    int s1 = gp4::thiscall_<0x0045c860, int>(self, *(int32_t*)((uint8_t*)self->Nodes0c + off + 4));
    int s2 = gp4::thiscall_<0x0045c860, int>(self, *(int32_t*)((uint8_t*)self->Nodes0c + off + 8));
    int s3 = gp4::thiscall_<0x0045c860, int>(self, *(int32_t*)((uint8_t*)self->Nodes0c + off + 0xc));
    int sum = s3 + s2 + s1 + s0;
    if (s0 == 0) {
        *(int32_t*)((uint8_t*)self->Nodes0c + off) = -2;
        DAT_009fb344 = DAT_009fb344 + 1;
    }
    if (s1 == 0) {
        *(int32_t*)((uint8_t*)self->Nodes0c + off + 4) = -2;
        DAT_009fb344 = DAT_009fb344 + 1;
    }
    if (s2 == 0) {
        *(int32_t*)((uint8_t*)self->Nodes0c + off + 8) = -2;
        DAT_009fb344 = DAT_009fb344 + 1;
    }
    if (s3 == 0) {
        *(int32_t*)((uint8_t*)self->Nodes0c + off + 0xc) = -2;
        DAT_009fb344 = DAT_009fb344 + 1;
    }
    return sum;
}
GP4_IMPL(0x0045c860, Tree_SumLeaves, "thiscall(ptr[0x20]:{0xc:ptr[0x100]:{0x0:i32{=-1,1,2}, 0x4:i32{=1,2}, 0x8:i32{=1,2}, 0xc:i32{=1,2}, 0x3c:i32{=-1}, 0x48:i32{=0,1,5}, 0x78:i32{=-1}, 0x84:i32{=0,1,3}}}, i32{=0,0,0,1,2}) -> i32; gfields={0x009fb344:u32[0..100]}")
