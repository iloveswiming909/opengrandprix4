#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef void* (__stdcall *HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int (__stdcall *HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Vertex_004eb100 {
    float position[3];
    float normal[3];
    float u;
    float v;
};
struct Self_004eb100 {
    uint8_t Unknown00[0x2c];
    uint8_t flipWinding;
    uint8_t Unknown2d[0x8968 - 0x2d];
    int32_t* vertexCounts;
    int32_t* triangleCounts;
    int32_t* unusedCounts;
    char** names;
    uint8_t Unknown8978[0x89c8 - 0x8978];
    Vertex_004eb100** vertices;
    int16_t** indices;
};
#pragma pack(pop)

static __forceinline void* heapAllocate(uint32_t size) {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size);
}

static __forceinline void fileRead(void* buffer, uint32_t size, uint32_t count, int file) {
    gp4::cdecl_<0x005dc726, int>(buffer, size, count, file);
}

// Loads mesh `index` from the named file: its name, vertices (position, normal, texture coordinates) and
// triangle indices, optionally flipping the winding, then counts the vertices no index refers to.
// FUNCTION: GP4 0x004eb100
int32_t __fastcall FUN_004eb100(Self_004eb100* self, void* /*edx*/, int32_t path, int32_t index) {
    const int file = gp4::stdcall_<0x0046b1a0, int>(gp4::stdcall_<0x0046b070, int>(path), 0x0063ea60);
    if (file == 0) {
        gp4::stdcall_<0x0046b280, int>(file);
        return (int32_t)0x80004005;
    }

    int32_t length;
    fileRead(&length, 4, 1, file);
    self->names[index] = (char*)heapAllocate(length + 1);
    fileRead(self->names[index], 1, length, file);
    self->names[index][length] = 0;

    int32_t vertexCheck1;
    int32_t vertexCheck2;
    fileRead(&self->vertexCounts[index], 4, 1, file);
    fileRead(&vertexCheck1, 4, 1, file);
    fileRead(&self->triangleCounts[index], 4, 1, file);
    fileRead(&vertexCheck2, 4, 1, file);
    if (vertexCheck1 != self->vertexCounts[index] || vertexCheck2 != self->vertexCounts[index])
        return (int32_t)0x80004005;

    self->vertices[index] = (Vertex_004eb100*)heapAllocate(self->vertexCounts[index] * sizeof(Vertex_004eb100));
    self->indices[index] = (int16_t*)heapAllocate(self->triangleCounts[index] * 6);
    Vertex_004eb100* vertices = self->vertices[index];
    int16_t* indices = self->indices[index];

    int i;
    for (i = 0; i < self->vertexCounts[index]; i++)
        fileRead(vertices[i].position, 4, 3, file);
    for (i = 0; i < self->vertexCounts[index]; i++)
        fileRead(vertices[i].normal, 4, 3, file);
    for (i = 0; i < self->triangleCounts[index] * 3; i++)
        fileRead(&indices[i], 2, 1, file);

    if (self->flipWinding) {
        for (i = 0; i < self->triangleCounts[index] * 3; i += 3) {
            const int16_t swap = indices[i + 1];
            indices[i + 1] = indices[i + 2];
            indices[i + 2] = swap;
        }
    }

    for (i = 0; i < self->vertexCounts[index]; i++) {
        fileRead(&vertices[i].u, 4, 1, file);
        fileRead(&vertices[i].v, 4, 1, file);
    }
    gp4::stdcall_<0x0046b280, int>(file);

    uint8_t* used = (uint8_t*)heapAllocate(self->vertexCounts[index]);
    for (i = 0; i < self->vertexCounts[index]; i++)
        used[i] = 0;
    self->unusedCounts[index] = 0;
    for (i = 0; i < self->triangleCounts[index] * 3; i++)
        used[indices[i]] = 1;
    for (i = 0; i < self->vertexCounts[index]; i++) {
        if (!used[i])
            self->unusedCounts[index]++;
    }
    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, used);
    return 0;
}
GP4_IMPL(0x004eb100, FUN_004eb100, "thiscall(ptr[0x89d0]:{0x2c:u8{=0,1}, 0x8968:ptr[16]:bytes, 0x896c:ptr[16]:bytes, 0x8970:ptr[16]:bytes, 0x8974:ptr[16]:bytes, 0x89c8:ptr[16]:bytes, 0x89cc:ptr[16]:bytes}, ptr[0x10]:{0:u32{=0x41}}, i32{=0,1,2}) -> i32; gfields={0x00a05c28:u32{=1}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c3c:u32{=0}, 0x00a03608:u32{=1}, 0x00a03a1c:u32{=1}, 0x00a03a20:ptr[0x88]:{0:u32{=0x41}, 0x80:u32{=0xffffffff}}, 0x00a03a18:ptr[0x60]:{0:ptr[0x200]:{0:u32{=4}, 4:u32{=0x00434241}, 8:u32{=0,3}, 0xc:u32{=0,3}, 0x10:u32{=0,2}, 0x14:u32{=0,3}, 0x18*244/2:i16[0..2]}, 4:i32{=0x200}, 8:ptr[0x40]:bytes, 0xc:u32{=9}, 0x10:i32{=0x40}, 0x18:i32{=0x1000}, 0x20:u32{=0}}}")
