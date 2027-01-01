#include <gp4/gp4.h>

typedef int32_t(__stdcall* LockBuffer_t)(void* mesh, uint32_t flags, void** data);
typedef int32_t(__stdcall* UnlockBuffer_t)(void* mesh);
typedef int32_t(__stdcall* GenerateAdjacency_t)(void* mesh, float epsilon, uint32_t* adjacency);
typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);

static __forceinline void* Allocate(uint32_t size)
{
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size);
}

#pragma pack(push, 1)
struct MeshGroup {
    uint32_t texture[8];
    uint32_t unknown20, unknown24, unknown28;
    uint32_t firstFace, faceCount;
    uint32_t firstVertex, vertexCount;
    uint32_t number;
};
struct MeshPart {
    uint8_t unknown00[0x20];
    uint32_t textureCount;
    uint8_t unknown24[0x10c];
    void* mesh;         // ID3DXMesh
    void* vertexRemap;
    uint8_t unknown138[0x28];
    uint32_t* adjacency;
    uint8_t unknown164[0xc];
    uint32_t groupCount;
    MeshGroup* groups;
    uint32_t vertexCount;
    uint8_t unknown17c[4];
    uint32_t faceCount;
    uint8_t unknown184[0x14];
    uint32_t flags;
    uint8_t unknown19c[0x28];
    void* file;
};
#pragma pack(pop)
enum { kKeywordGroups = 0x11, kOptimise = 4, kKeepRemap = 8, kLockAttributes = 0x58 / 4, kUnlockAttributes = 0x5c / 4, kGenerateAdjacency = 0x54 / 4 };
#define MESH(Type, slot) reinterpret_cast<Type>((*reinterpret_cast<void***>(self->mesh))[slot])

static uint32_t ReadNumber(void* file) { return gp4::thiscall_<0x0045a230, uint32_t>(file); }
static void NextLine(void* file) { gp4::thiscall_<0x0045a2c0, void>(file); }
static int32_t ReadKeyword(void* file) { return gp4::thiscall_<0x0045a330, int32_t>(file); }

// Reads the groups of faces with the same textures from the file of a mesh part and numbers the faces of its mesh by them.
// FUNCTION: GP4 0x004658a0
bool __fastcall FUN_004658a0(MeshPart* self)
{
    if (ReadKeyword(self->file) != kKeywordGroups) return false;
    gp4::thiscall_<0x0045a1d0, void>(self->file);
    self->groupCount = ReadNumber(self->file);
    NextLine(self->file);
    const int32_t count = self->groupCount;
    MeshGroup* const groups = static_cast<MeshGroup*>(Allocate(count * sizeof(MeshGroup)));
    if (groups != 0) {
        for (int32_t i = 0; i < count; i++) gp4::thiscall_<0x004597f0, void>(groups + i);
    }
    self->groups = groups;
    for (uint32_t i = 0; i < self->groupCount; i++) {
        self->groups[i].number = i;
        self->groups[i].firstFace = ReadNumber(self->file);
        self->groups[i].faceCount = ReadNumber(self->file);
        self->groups[i].firstVertex = 0;
        self->groups[i].vertexCount = self->vertexCount;
        self->groups[i].unknown24 = ReadNumber(self->file);
        self->groups[i].unknown20 = ReadNumber(self->file);
        uint32_t k = 0;
        for (; k < self->textureCount; k++) self->groups[i].texture[k] = ReadNumber(self->file);
        for (; k < 8; k++) self->groups[i].texture[k] = 0xffffffff;
        NextLine(self->file);
    }
    if (self->mesh != 0) {
        uint32_t* attribute;
        MESH(LockBuffer_t, kLockAttributes)(self->mesh, 0, reinterpret_cast<void**>(&attribute));
        uint32_t group = 0;
        for (uint32_t i = 0; i < self->faceCount; i++) {
            if (i == self->groups[group].faceCount + self->groups[group].firstFace) group++;
            attribute[i] = group;
        }
        MESH(UnlockBuffer_t, kUnlockAttributes)(self->mesh);
        self->adjacency = static_cast<uint32_t*>(Allocate(self->faceCount * 12));
        if ((self->flags & kOptimise) != 0) {
            void** const remap = (self->flags & kKeepRemap) != 0 ? &self->vertexRemap : 0;
            gp4::cdecl_<0x00464cb0, void>(self, &self->mesh, self->adjacency, remap);
            gp4::thiscall_<0x00466ca0, void>(self);
        } else {
            MESH(GenerateAdjacency_t, kGenerateAdjacency)(self->mesh, 0.0f, self->adjacency);
        }
    }
    ReadKeyword(self->file);
    NextLine(self->file);
    return true;
}
GP4_IMPL(0x004658a0, FUN_004658a0, "thiscall(ptr[0x1d0]:{*bytes, 0x20:u32[0..8], 0x130:nptr[16]:com=ID3DXMesh{faces=2}, 0x180:u32{=2}, 0x198:u32, 0x1c4:ptr[0x20]:{*bytes, 8:ptr[0x400]:{*bytes, 0*256/4:u32{=0,1,2}, 0:u32{=0x11,0x11,0x11,0x11,0x10}, 4:u32{=1,3,4}}, 0x10:u8{=1}, 0x11:u8{=1}}}) -> u8; comfail=off; model=0x464cb0+0x466ca0")
