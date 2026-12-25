#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <string.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f05d0 GP4_GLOBAL(double, 0x005f05d0)
#define DAT_009fb31c GP4_GLOBAL(float, 0x009fb31c)
#define DAT_009fb320 GP4_GLOBAL(float, 0x009fb320)
#define DAT_009fb324 GP4_GLOBAL(int32_t, 0x009fb324)
#define DAT_009fb328 GP4_GLOBAL(int32_t, 0x009fb328)
#define DAT_009fb32c GP4_GLOBAL(int32_t, 0x009fb32c)
#define DAT_009fb330 GP4_GLOBAL(float, 0x009fb330)
#define DAT_009fb334 GP4_GLOBAL(float, 0x009fb334)
#define DAT_009fb338 GP4_GLOBAL(float, 0x009fb338)
#define DAT_009fb33c GP4_GLOBAL(float, 0x009fb33c)
#define DAT_009fb340 GP4_GLOBAL(struct ListNode**, 0x009fb340)
#define DAT_009fb344 GP4_GLOBAL(int32_t, 0x009fb344)

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct ListNode {
    int32_t Item;
    ListNode* Next;
};
struct TreeNode {
    int32_t Child[4];
    uint8_t Unknown10[0x2c];
};
struct QuadTree {
    uint8_t Unknown00[4];
    void* Source04;
    int32_t NodeCount08;
    TreeNode* Nodes0c;
    int32_t Root10;
    int32_t LeafStart14;
    int32_t LeafCount18;
    int32_t Levels1c;
    int32_t* Items20;
};
struct Vertex {
    uint8_t Unknown00[8];
    float X;
    float Y;
    float Z;
    uint8_t Unknown14[0x28];
};
struct Face {
    int32_t Value00;
    uint8_t Unknown04[0xc];
};
struct Mesh {
    uint8_t Unknown00[4];
    Vertex* Vertices04;
    uint8_t Unknown08[8];
    Face* Faces10;
};
struct Instance {
    uint8_t Unknown00[8];
    Mesh* Mesh08;
    uint32_t Index0c;
    uint8_t Unknown10[4];
    int32_t Enabled14;
    uint8_t Unknown18[0x1c];
};
struct Scene {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Instance* Instances1b4;
};
#pragma pack(pop)

// Builds a quadtree of `levels` levels over the square from -1500 to 1500, bins the scene's enabled instances
// into its leaves, then flattens the leaf lists into one index array.
// FUNCTION: GP4 0x0045c950
void __fastcall FUN_0045c950(QuadTree* self, void* /*edx*/, Scene* scene, int levels) {
    int nodeCount = 1;
    int leafCount = 1;
    self->Source04 = scene;
    self->NodeCount08 = 1;
    if (levels > 1) {
        int n = levels - 1;
        do {
            leafCount *= 4;
            nodeCount += leafCount;
        } while (--n != 0);
        self->NodeCount08 = nodeCount;
    }
    uint32_t count = scene->Count1b0;
    if (count == 0) {
        return;
    }
    uint32_t bytes = leafCount * 4;
    DAT_009fb324 = levels;
    DAT_009fb328 = leafCount;
    ListNode** cells = (ListNode**)GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, bytes);
    DAT_009fb340 = cells;
    memset(cells, 0, bytes);
    DAT_009fb320 = -1500.0f;
    DAT_009fb338 = 1500.0f;
    DAT_009fb31c = -1500.0f;
    DAT_009fb33c = 1500.0f;
    DAT_009fb334 = 3000.0f;
    DAT_009fb330 = 3000.0f;
    TreeNode* nodes = (TreeNode*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0,
                                                                 self->NodeCount08 * sizeof(TreeNode));
    self->Nodes0c = nodes;
    memset(nodes, 0, self->NodeCount08 * sizeof(TreeNode));
    self->Root10 = 0;
    self->Nodes0c->Child[0] = -1;
    self->Nodes0c[self->Root10].Child[1] = -1;
    self->Nodes0c[self->Root10].Child[2] = -1;
    self->Nodes0c[self->Root10].Child[3] = -1;
    int levelStart = 0;
    int levelCount = 1;
    int next = 1;
    if (levels > 1) {
        int n = levels - 1;
        do {
            int nextStart = next;
            for (int j = 0; j < levelCount; j++) {
                self->Nodes0c[levelStart + j].Child[0] = next++;
                self->Nodes0c[levelStart + j].Child[1] = next++;
                self->Nodes0c[levelStart + j].Child[2] = next++;
                self->Nodes0c[levelStart + j].Child[3] = next++;
            }
            levelCount *= 4;
            levelStart = nextStart;
        } while (--n != 0);
    }
    DAT_009fb32c = 0;
    for (uint32_t i = 0; i < count; i++) {
        Instance* inst = i < scene->Count1b0 ? &scene->Instances1b4[i] : 0;
        uint32_t index = inst->Index0c;
        Mesh* mesh = inst->Mesh08;
        if (mesh->Faces10[index].Value00 == -1 && inst->Enabled14 != 0) {
            Vertex* v = &mesh->Vertices04[index];
            float sizeX = DAT_009fb334;
            float dx = gp4::x87::to_f32(v->X - DAT_009fb320);
            float sizeZInit = DAT_009fb330;
            float dz = gp4::x87::to_f32(v->Z - DAT_009fb31c);
            float t = DAT_009fb334 < dx ? DAT_009fb334 : dx;
            if (DAT_005f0420 > t) {
                dx = 0.0f;
            } else if (DAT_009fb334 < dx) {
                dx = DAT_009fb334;
            }
            t = DAT_009fb330 < dz ? DAT_009fb330 : dz;
            if (DAT_005f0420 > t) {
                dz = 0.0f;
            } else if (DAT_009fb330 < dz) {
                dz = DAT_009fb330;
            }
            int depth = DAT_009fb324;
            gp4::Regs c{};
            c.st_in = 2;
            gp4::x87::set_in_st(c, 0, gp4::x87::ext_i32(depth - 1));
            gp4::x87::set_in_st(c, 1, gp4::x87::ext(DAT_005f05d0));
            c.st_out = 1;
            gp4::call_regs(0x005dbcd0, c);
            gp4::Regs f{};
            f.st_in = 1;
            gp4::x87::set_in_st(f, 0, gp4::x87::out_st(c, 0));
            gp4::call_regs(0x005daabc, f);
            int step = (int32_t)f.eax / 4;
            int cell = 0;
            if (depth > 1) {
                gp4::x87::Ext z = gp4::x87::ext_f32(dz);
                gp4::x87::Ext sizeZ = gp4::x87::ext_f32(sizeZInit);
                int n = depth - 1;
                do {
                    float half = gp4::x87::to_f32(sizeX * DAT_005f0424);
                    int quad;
                    if (dx < half) {
                        sizeZ = sizeZ * gp4::x87::ext_f32(DAT_005f0424);
                        if ((gp4::x87::fcom(z, sizeZ) & 0x500) == 0x100) {
                            quad = 0;
                        } else {
                            quad = 3;
                            z = z - sizeZ;
                        }
                    } else {
                        dx = gp4::x87::to_f32(dx - half);
                        sizeZ = sizeZ * gp4::x87::ext_f32(DAT_005f0424);
                        if ((gp4::x87::fcom(z, sizeZ) & 0x500) == 0x100) {
                            quad = 1;
                        } else {
                            quad = 2;
                            z = z - sizeZ;
                        }
                    }
                    cell += quad * step;
                    step /= 4;
                    sizeX = half;
                } while (--n != 0);
            }
            ListNode** slot = &DAT_009fb340[cell];
            ListNode* node = (ListNode*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 8);
            node->Item = i;
            node->Next = *slot;
            *slot = node;
            DAT_009fb32c = DAT_009fb32c + 1;
        }
    }
    int32_t* items = (int32_t*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0,
                                                              DAT_009fb32c * 4);
    self->Items20 = items;
    self->LeafCount18 = levelCount;
    self->LeafStart14 = levelStart;
    self->Levels1c = levels;
    int written = 0;
    for (int k = levelStart; k < levelStart + levelCount; k++) {
        self->Nodes0c[k].Child[0] = -1;
        self->Nodes0c[k].Child[1] = -1;
        self->Nodes0c[k].Child[2] = written;
        self->Nodes0c[k].Child[3] = 0;
        for (ListNode* e = DAT_009fb340[k - levelStart]; e != 0; e = e->Next) {
            self->Items20[written] = e->Item;
            written++;
            self->Nodes0c[k].Child[3]++;
        }
    }
    DAT_009fb344 = 0;
    gp4::thiscall_<0x0045c860, int>(self, 0);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    for (int m = 0; m < levelCount; m++) {
        if (DAT_009fb340[m] != 0) {
            ListNode** slot = &DAT_009fb340[m];
            ListNode* rest;
            do {
                ListNode* cur = *slot;
                rest = cur->Next;
                heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, cur);
                *slot = rest;
            } while (rest != 0);
        }
    }
    heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, DAT_009fb340);
    gp4::cdecl_<0x0045c2e0, void>(scene, self->Nodes0c, self->Items20, self->Root10);
}
GP4_IMPL(0x0045c950, FUN_0045c950,
         "thiscall(ptr[0x28]:bytes, ptr[0x1bc]:{0x1b0:u32[0..3], 0x1b4:ptr[0xa0]:{"
         "0x8:ptr[0x18]:{0x4:ptr[0x80]:{0x8:f32{=-1600.0,-750.0,0.0,750.0,1499.0,1600.0}, 0x10:f32{=-1600.0,-750.0,0.0,750.0,1499.0,1600.0}, 0x44:f32{=-1500.0,-1.0,750.0,2000.0}, 0x4c:f32{=-1500.0,-1.0,750.0,2000.0}}, 0x10:ptr[0x20]:{0x0:u32{=0xffffffff,0xffffffff,0}, 0x10:u32{=0xffffffff,0}}}, 0xc:u32[0..1], 0x14:u32{=0,1,1}, "
         "0x3c:ptr[0x18]:{0x4:ptr[0x80]:{0x8:f32{=-1000.0,100.0,1500.0}, 0x10:f32{=-1000.0,100.0,1500.0}, 0x44:f32{=0.0,3.0}, 0x4c:f32{=0.0,3.0}}, 0x10:ptr[0x20]:{0x0:u32{=0xffffffff}, 0x10:u32{=0xffffffff}}}, 0x40:u32[0..1], 0x48:u32{=0,1,1}, "
         "0x70:ptr[0x18]:{0x4:ptr[0x80]:{0x8:f32{=-200.0,700.0}, 0x10:f32{=-200.0,700.0}, 0x44:f32{=20.0,-30.0}, 0x4c:f32{=20.0,-30.0}}, 0x10:ptr[0x20]:{0x0:u32{=0xffffffff}, 0x10:u32{=0xffffffff}}}, 0x74:u32[0..1], 0x7c:u32{=0,1,1}}}, i32{=1,2,3,3,4}) -> void")
