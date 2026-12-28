#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f0580.h>
#include <gp4/types/Class_005f0584.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct MeshVertex {
    uint32_t Pos[3];
    uint32_t Normal[3];
    uint32_t Diffuse;
    uint32_t Specular;
};
struct MeshTexCoords {
    uint32_t U[8];
    uint32_t V[8];
};
// Vertex of the indexed input form: 0x60 bytes.
struct FullVertex {
    MeshVertex Vertex;
    MeshTexCoords Tex;
};
// Node of the welded vertex list (0x00459a40).
struct VertexNode {
    MeshVertex Vertex;
    MeshTexCoords Tex;
    int32_t SmoothKey;
    int32_t Refs;
    VertexNode* Next;
};
// One material/group combination: a run of faces sharing the same attribute.
struct MeshSubset {
    uint32_t TextureKeys[8];
    uint32_t Unknown20;
    uint32_t GroupIndex;
    uint32_t Fvf;
    uint32_t FaceStart;
    uint32_t FaceCount;
    uint32_t VertexStart;
    uint32_t VertexCount;
    uint32_t AttribId;
};
// Node of the subset list (0x004598c0).
struct SubsetNode {
    MeshSubset Subset;
    uint32_t Refs;
    SubsetNode* Next;
};
// Input triangle: vertex indices, a texture coordinate block per corner, the material.
struct MeshTriangle {
    int32_t Index[3];
    MeshTexCoords Tex[3];
    MeshSubset Subset;
    int32_t SmoothKey;
    uint8_t Unknown110[4];
};
struct MeshGroup {
    uint8_t Unknown00[0x10];
    int32_t OwnerId;
    uint8_t Unknown14[0x20];
};
struct MeshOwner {
    uint8_t Unknown00[0x1b0];
    uint32_t GroupCount;
    MeshGroup* Groups;
};
// First face, face count and write cursor of a subset.
struct FaceRun {
    uint32_t Start;
    uint32_t Count;
    uint32_t Cursor;
    uint32_t Unknown0c;
};
struct FullIndex {
    int32_t Index[3];
};
struct MeshBuilder {
    uint8_t Unknown00[4];
    MeshOwner* Owner;
    int32_t Id;
    uint32_t Fvf;
    uint8_t Unknown10[0x120];
    ID3DXMesh* Mesh;
    void* VertexRemap;
    uint8_t Unknown138[0x28];
    uint32_t* Adjacency;
    uint8_t Unknown164[0xc];
    uint32_t SubsetCount;
    MeshSubset* Subsets;
    uint32_t VertexCount;
    MeshVertex* Vertices;
    uint32_t FaceCount;
    MeshTriangle* Triangles;
    FullVertex* FullVertices;
    FullIndex* FullIndices;
    uint32_t* FaceGroups;
    uint32_t* FaceAttributes;
    uint32_t Flags;
    uint8_t KeepVertices;
};
#pragma pack(pop)
static_assert(sizeof(MeshTriangle) == 0x114, "triangle stride");
static_assert(offsetof(MeshBuilder, KeepVertices) == 0x19c, "builder layout");

static MeshGroup* FindGroup(const MeshBuilder* self, uint32_t index) {
    MeshOwner* owner = self->Owner;
    return index < owner->GroupCount ? &owner->Groups[index] : nullptr;
}

static void GrowGroupBounds(const MeshBuilder* self, uint32_t group, const MeshVertex* v) {
    gp4::thiscall_<0x0045b540, void>(FindGroup(self, group), v->Pos[0], v->Pos[1], v->Pos[2]);
}

// Gives every unclaimed group of the owner the list of this mesh's subsets that belong to it.
static void AssignSubsetsToGroups(MeshBuilder* self) {
    const uint32_t groups = self->Owner->GroupCount;
    for (uint32_t g = 0; g < groups; ++g) {
        if (FindGroup(self, g)->OwnerId != -1) continue;
        int count = 0;
        for (uint32_t s = 0; s < self->SubsetCount; ++s) {
            if (self->Subsets[s].GroupIndex == g) {
                ++count;
                FindGroup(self, g)->OwnerId = self->Id;
            }
        }
        uint32_t* out = gp4::thiscall_<0x0045b000, uint32_t*>(FindGroup(self, g), self->Id, count);
        for (uint32_t s = 0; s < self->SubsetCount; ++s) {
            if (self->Subsets[s].GroupIndex == g) {
                *out++ = s;
            }
        }
    }
}

// Builds the D3DX mesh from the loose triangle list (+0x184, vertices at +0x17c): grows the group
// bounds, welds equal vertices, sorts the faces by subset and fills the mesh buffers.
static int BuildFromTriangles(MeshBuilder* self) {
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    MeshVertex* vertices = self->Vertices;
    MeshTriangle* triangles = self->Triangles;

    Class_005f0584 vertexList;
    gp4::thiscall_<0x00459990, int>(&vertexList, self->Fvf);
    void* scratch = heapAlloc(getProcessHeap(), 0, self->FaceCount * 12);

    if (!(self->Fvf & 0x10) || (self->Flags & 2)) {
        for (uint32_t i = 0; i < self->VertexCount; ++i) {
            vertices[i].Normal[2] = 0;
            vertices[i].Normal[1] = 0;
            vertices[i].Normal[0] = 0;
        }
    }
    for (uint32_t i = 0; i < self->FaceCount; ++i) {
        MeshTriangle* tri = &triangles[i];
        if (!(self->Fvf & 0x10) || !(self->Flags & 2)) {
            tri->SmoothKey = 0;
        }
        for (int k = 0; k < 3; ++k) {
            GrowGroupBounds(self, tri->Subset.GroupIndex, &vertices[tri->Index[k]]);
        }
        for (int k = 0; k < 3; ++k) {
            tri->Index[k] = gp4::thiscall_<0x00459a40, int>(&vertexList, &vertices[tri->Index[k]], &tri->Tex[k],
                                                            tri->SmoothKey, self->Fvf);
        }
    }
    if ((self->Flags & 2) && (self->Fvf & 0x10)) {
        gp4::thiscall_<0x00459be0, void>(&vertexList, self->Triangles, self->FaceCount);
    }
    self->VertexCount = vertexList.field_08;

    if (self->KeepVertices == 1) {
        heapFree(getProcessHeap(), 0, self->Vertices);
        const int count = static_cast<int>(self->VertexCount);
        MeshVertex* welded = static_cast<MeshVertex*>(heapAlloc(getProcessHeap(), 0, count * sizeof(MeshVertex)));
        if (welded != nullptr) {
            for (int i = 0; i < count; ++i) {
                gp4::thiscall_<0x00459730, int>(&welded[i]);
            }
        }
        const VertexNode* node = static_cast<const VertexNode*>(vertexList.head_04);
        self->Vertices = welded;
        for (uint32_t i = 0; i < self->VertexCount; ++i) {
            self->Vertices[i] = node->Vertex;
            node = node->Next;
        }
    }

    gp4::thiscall_<0x00466910, void>(self);
    if (self->Mesh != nullptr) {
        uint8_t* locked;
        if (self->Mesh->LockVertexBuffer(0, &locked) >= 0) {
            const VertexNode* node = static_cast<const VertexNode*>(vertexList.head_04);
            for (uint32_t i = 0; i < self->VertexCount; ++i) {
                locked = gp4::thiscall_<0x00464ee0, uint8_t*>(self, &node->Vertex, &node->Tex, locked);
                node = node->Next;
            }
            self->Mesh->UnlockVertexBuffer();
        }

        self->SubsetCount = 0;
        uint16_t* faceSubset = static_cast<uint16_t*>(heapAlloc(getProcessHeap(), 0, self->FaceCount * 2));
        Class_005f0580 subsetList;
        gp4::thiscall_<0x00459810, int>(&subsetList);
        for (uint32_t i = 0; i < self->FaceCount; ++i) {
            MeshTriangle* tri = &triangles[i];
            tri->Subset.FaceCount = 0;
            tri->Subset.FaceStart = 0;
            tri->Subset.VertexCount = 0;
            tri->Subset.VertexStart = 0;
            tri->Subset.Fvf = self->Fvf;
            faceSubset[i] = static_cast<uint16_t>(
                gp4::thiscall_<0x004598c0, int>(&subsetList, &tri->Subset, tri->SmoothKey, self->Fvf));
        }

        const int subsetCount = static_cast<int>(subsetList.field_08);
        self->SubsetCount = subsetCount;
        MeshSubset* subsets =
            static_cast<MeshSubset*>(heapAlloc(getProcessHeap(), 0, subsetCount * sizeof(MeshSubset)));
        if (subsets != nullptr) {
            for (int i = 0; i < subsetCount; ++i) {
                gp4::thiscall_<0x004597f0, int>(&subsets[i]);
            }
        }
        self->Subsets = subsets;

        // Prefix sums of the face counts: where each subset's faces start in the index buffer.
        FaceRun* runs = static_cast<FaceRun*>(heapAlloc(getProcessHeap(), 0, self->SubsetCount * sizeof(FaceRun)));
        const SubsetNode* node = static_cast<const SubsetNode*>(subsetList.head_04);
        runs[0].Start = 0;
        runs[0].Count = node->Refs;
        runs[0].Cursor = 0;
        self->Subsets[0] = node->Subset;
        for (uint32_t i = 1; i < self->SubsetCount; ++i) {
            runs[i].Start = runs[i - 1].Start + node->Refs;
            node = node->Next;
            runs[i].Count = node->Refs;
            runs[i].Cursor = runs[i].Start;
            self->Subsets[i] = node->Subset;
        }

        if (self->Mesh->LockIndexBuffer(0, &locked) >= 0) {
            uint16_t* indices = reinterpret_cast<uint16_t*>(locked);
            for (uint32_t i = 0; i < self->FaceCount; ++i) {
                FaceRun* run = &runs[faceSubset[i]];
                indices[run->Cursor * 3] = static_cast<uint16_t>(triangles[i].Index[0]);
                indices[run->Cursor * 3 + 1] = static_cast<uint16_t>(triangles[i].Index[1]);
                indices[run->Cursor * 3 + 2] = static_cast<uint16_t>(triangles[i].Index[2]);
                run->Cursor++;
            }
            self->Mesh->UnlockIndexBuffer();
        }

        for (uint32_t i = 0; i < self->SubsetCount; ++i) {
            self->Subsets[i].AttribId = i;
            self->Subsets[i].FaceStart = runs[i].Start;
            self->Subsets[i].FaceCount = runs[i].Count;
            self->Subsets[i].VertexStart = 0;
            self->Subsets[i].VertexCount = self->VertexCount;
        }
        if (self->Flags & 1) {
            gp4::cdecl_<0x005daeba, void>(self->Subsets, self->SubsetCount, sizeof(MeshSubset),
                                          GP4_ARRAY(const uint8_t, 0x004679f0));
        }

        uint32_t* attributes;
        self->Mesh->LockAttributeBuffer(0, &attributes);
        for (uint32_t i = 0; i < self->FaceCount; ++i) {
            attributes[i] = faceSubset[i];
        }
        self->Mesh->UnlockAttributeBuffer();

        uint32_t* adjacency = static_cast<uint32_t*>(heapAlloc(getProcessHeap(), 0, self->FaceCount * 12));
        self->Adjacency = adjacency;
        if (self->Flags & 4) {
            gp4::cdecl_<0x00464cb0, void>(self, &self->Mesh, adjacency,
                                          (self->Flags & 8) ? &self->VertexRemap : nullptr);
            gp4::thiscall_<0x00466ca0, int>(self);
        } else {
            self->Mesh->GenerateAdjacency(0.0f, adjacency);
        }

        AssignSubsetsToGroups(self);

        heapFree(getProcessHeap(), 0, runs);
        heapFree(getProcessHeap(), 0, faceSubset);
        gp4::thiscall_<0x00459880, int>(&subsetList);
    }
    heapFree(getProcessHeap(), 0, scratch);
    // The destructor leaves the null list head or the last HeapFree result in eax.
    return gp4::thiscall_<0x00459a00, int>(&vertexList);
}

// Builds the D3DX mesh from the indexed form (+0x188 vertices, +0x18c indices, +0x190 group and
// +0x194 attribute per face), copying it into the mesh buffers unchanged.
static int BuildFromIndexed(MeshBuilder* self) {
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    FullVertex* vertices = self->FullVertices;
    const FullIndex* faces = self->FullIndices;

    if (!(self->Fvf & 0x10) || (self->Flags & 2)) {
        for (uint32_t i = 0; i < self->VertexCount; ++i) {
            vertices[i].Vertex.Normal[2] = 0;
            vertices[i].Vertex.Normal[1] = 0;
            vertices[i].Vertex.Normal[0] = 0;
        }
    }
    if (self->FaceGroups != nullptr) {
        for (uint32_t i = 0; i < self->FaceCount; ++i) {
            for (int k = 0; k < 3; ++k) {
                GrowGroupBounds(self, self->FaceGroups[i], &vertices[faces[i].Index[k]].Vertex);
            }
        }
    }

    gp4::thiscall_<0x00466910, void>(self);
    if (self->Mesh == nullptr) return 0;

    uint8_t* locked;
    if (self->Mesh->LockVertexBuffer(0, &locked) >= 0) {
        MeshVertex vertex;
        MeshTexCoords tex;
        gp4::thiscall_<0x00459730, int>(&vertex);
        gp4::thiscall_<0x00459750, int>(&tex);
        for (uint32_t i = 0; i < self->VertexCount; ++i) {
            vertex = vertices[i].Vertex;
            tex = vertices[i].Tex;
            locked = gp4::thiscall_<0x00464ee0, uint8_t*>(self, &vertex, &tex, locked);
        }
        self->Mesh->UnlockVertexBuffer();
    }
    if (self->Mesh->LockIndexBuffer(0, &locked) >= 0) {
        uint16_t* indices = reinterpret_cast<uint16_t*>(locked);
        for (uint32_t i = 0; i < self->FaceCount; ++i) {
            indices[i * 3] = static_cast<uint16_t>(faces[i].Index[0]);
            indices[i * 3 + 1] = static_cast<uint16_t>(faces[i].Index[1]);
            indices[i * 3 + 2] = static_cast<uint16_t>(faces[i].Index[2]);
        }
        self->Mesh->UnlockIndexBuffer();
    }
    uint32_t* attributes;
    self->Mesh->LockAttributeBuffer(0, &attributes);
    for (uint32_t i = 0; i < self->FaceCount; ++i) {
        attributes[i] = self->FaceAttributes[i];
    }
    self->Mesh->UnlockAttributeBuffer();

    uint32_t* adjacency = static_cast<uint32_t*>(heapAlloc(getProcessHeap(), 0, self->FaceCount * 12));
    self->Adjacency = adjacency;
    if (self->Flags & 4) {
        uint32_t* adjacencyIn = static_cast<uint32_t*>(heapAlloc(getProcessHeap(), 0, self->FaceCount * 12));
        self->Mesh->GenerateAdjacency(0.001f, adjacencyIn);
        void** vertexRemap = (self->Flags & 8) ? &self->VertexRemap : nullptr;
        self->Mesh->OptimizeInplace(0x7000000, adjacencyIn, self->Adjacency, nullptr, vertexRemap);
        gp4::thiscall_<0x00466ca0, int>(self);
        GP4_IAT(HeapFree_t, 0x005f02a0)(getProcessHeap(), 0, adjacencyIn);
    } else {
        self->Mesh->GenerateAdjacency(0.001f, adjacency);
    }

    AssignSubsetsToGroups(self);
    return 0;
}

// Turns the loaded geometry (loose triangles or indexed vertices) into an ID3DXMesh with its
// subset table, then finalises the D3DX objects. Without a mesh the result is whatever the taken
// path left in eax (the SEH chain head when there is no geometry).
// FUNCTION: GP4 0x00466d70
int __fastcall FUN_00466d70(MeshBuilder* self, void* /*edx*/) {
    int result = static_cast<int>(gp4::seh_head());
    if (self->Vertices != nullptr) {
        result = BuildFromTriangles(self);
    } else if (self->FullVertices != nullptr) {
        result = BuildFromIndexed(self);
    }
    gp4::Regs r = {};
    r.eax = static_cast<uint32_t>(result);
    r.ecx = reinterpret_cast<uint32_t>(self);
    gp4::call_regs(0x004669c0, r);
    return static_cast<int>(r.eax);
}
GP4_IMPL(0x00466d70, FUN_00466d70,
         "thiscall(ptr[0x1a0]:{4:ptr[0x1b8]:{"
         "0x1ac:ptr[0x10]:{4:ptr[0xbc0]:{0xba0:u32{=2}, 0xba8:ptr[0x18]:{4:u32{=0,1}, 0x10:u32{=0,1}}@heap, 0xbac:i32{=-1,0,1}}, 8:ptr[0x10]:com=IDirect3DDevice8}, "
         "0x1b0:u32{=3,4}, "
         "0x1b4:ptr[0xd0]:{8*4/0x34:ptr[0x10]:{0:ptr[0x60]:bytes, 4:ptr[0x100]:f32{=-2.0,-1.0,0.0,1.0,2.0}}, 0xc*4/0x34:i32[0..3], 0x10*4/0x34:i32{=-1,-1,5}, 0x18*4/0x34:nptr[0x20]:bytes}}, "
         "8:i32, 0xc:u32{=0x112,0x152,0x102,0x212}, 0x10:u32[0..1], 0x12c:u32{=0x1110,0x1220,0x1880}, "
         "0x130:nptr[0x70]:{0:u32{=0x005f1aa8}, 4:u32{=0x112}, 8:u32{=0x110}, 0xc:u32{=4}, 0x10:u32{=2}, 0x14:u32{=2}, 0x20:ptr[0x10]:com=IDirect3D8, 0x24:ptr[0x10]:com=IDirect3DDevice8, "
         "0x28:ptr[0x10]:com=IDirect3DVertexBuffer8{length=576}, 0x2c:u32{=32}, 0x30:u32{=12}, 0x34:u32{=12}, 0x3c:ptr[0x10]:com=IDirect3DIndexBuffer8{length=96}, "
         "0x48:ptr[0x40]:bytes, 0x58:u32{=2}, 0x5c:u32{=2}, 0x60:u32{=1}}, "
         "0x170:u32[0..3], 0x174:ptr[0x100]:{*bytes, 0x24*4/0x40:u32[0..2]}, "
         "0x178:u32{=3,4}, 0x17c:nptr[0x80]:f32{=-2.0,-1.0,0.0,1.0,2.0}, "
         "0x180:u32{=2,3,4},0x184:ptr[0x450]:{0*4/0x114:u32[0..2], 4*4/0x114:u32[0..2], 8*4/0x114:u32[0..2], "
         "0x0c*4/0x114:f32{=0.0,1.0}, 0x4c*4/0x114:f32{=0.0,1.0}, 0x8c*4/0x114:f32{=0.0,1.0}, "
         "0xcc*4/0x114:u32{=0,1}, 0xec*4/0x114:u32{=0,1}, 0xf0*4/0x114:u32[0..2], 0x108*4/0x114:u32, 0x10c*4/0x114:u32{=0,1}}, "
         "0x188:nptr[0x180]:f32{=-2.0,-1.0,0.0,1.0,2.0}, 0x18c:ptr[0x30]:u32[0..2], 0x190:nptr[0x10]:u32[0..2], 0x194:ptr[0x10]:u32[0..2], "
         "0x198:u32[0..15], 0x19c:u8{=0,1}}) -> i32; comfail=off; emu=skip:win32 HeapValidate")
