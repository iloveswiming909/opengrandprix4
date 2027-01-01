#include <gp4/gp4.h>

typedef uint32_t(__stdcall* GetNumFaces_t)(void*);
typedef int32_t(__stdcall* GenerateAdjacency_t)(void*, float epsilon, uint32_t* adjacency);
typedef int32_t(__stdcall* Optimize_t)(void*, uint32_t flags, const uint32_t* adjacency, uint32_t* newAdjacency, uint32_t* faces,
                                       void** vertices, void** mesh);
typedef uint32_t(__stdcall* Release_t)(void*);
typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int32_t(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* block);


enum { kRelease = 2, kGetNumFaces = 0x10 / 4, kGenerateAdjacency = 0x54 / 4, kOptimize = 0x60 / 4, kFlags = 0x7000000 };
#define MESH(Type, slot) reinterpret_cast<Type>((*reinterpret_cast<void***>(*mesh))[slot])

static void* MeshList(uint8_t* object)
{
    return GP4_FIELD(void*, GP4_FIELD(void*, GP4_FIELD(uint8_t*, object, 4), 0x1ac), 4);
}

// Replaces the D3DX mesh of an object by its optimised form. Writes the neighbours of its faces to newAdjacency.
// FUNCTION: GP4 0x00464cb0
void __cdecl FUN_00464cb0(uint8_t* object, void** mesh, uint32_t* newAdjacency, void** vertices)
{
    const uint32_t faces = MESH(GetNumFaces_t, kGetNumFaces)(*mesh);
    uint32_t* const adjacency = static_cast<uint32_t*>(
        GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, faces * 12));
    MESH(GenerateAdjacency_t, kGenerateAdjacency)(*mesh, 0.0f, adjacency);
    void* optimised = mesh;  // as the original, which reuses this parameter: what stays there when the call fails
    MESH(Optimize_t, kOptimize)(*mesh, kFlags, adjacency, newAdjacency, 0, vertices, &optimised);
    gp4::thiscall_<0x0044f050, void>(MeshList(object), *mesh);
    MESH(Release_t, kRelease)(*mesh);
    *mesh = optimised;
    gp4::thiscall_<0x0044ef50, void>(MeshList(object), optimised, object, 0x0063f624);  // "GP4VB.CPP"
    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, adjacency);
}
GP4_IMPL(0x00464cb0, FUN_00464cb0, "cdecl(ptr[0x10]:{4:ptr[0x1b0]:{0x1ac:ptr[8]:bytes}}, ptr[4]:{0:ptr[16]:com=ID3DXMesh}, nptr[0x300]:bytes, u32{=0}) -> void; model=0x44f050+0x44ef50")
