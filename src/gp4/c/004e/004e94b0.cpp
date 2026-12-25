#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_004e94b0 {
    int32_t VertexCount;                // +0x00
    int32_t RowCount;                   // +0x04
    int32_t TriangleCount;              // +0x08 Indices holds 3 per triangle
    int32_t* RowLengths;                // +0x0c
    uint8_t Unknown10[8];
    uint8_t* Indices;                   // +0x18
    int32_t** RowVertices;              // +0x1c per-row vertex indices
    float** RowBoundary;                // +0x20 per-row floats
    uint8_t Unknown24[0x10];
    uint32_t* SourceVertices;           // +0x34 8 dwords per record
    uint8_t Unknown38[4];
    int32_t** RowRefs;                  // +0x3c per-row {vertex index, weight} pairs
    uint8_t Unknown40[0x24];
    IDirect3DVertexBuffer8* VertexBuffer; // +0x64
    IDirect3DIndexBuffer8* IndexBuffer;   // +0x68
    uint32_t* ShaderVertices;           // +0x6c 16 dwords per record
};
#pragma pack(pop)

typedef void*(__stdcall* GetHeapFn)();
typedef void*(__stdcall* AllocFn)(void*, uint32_t, uint32_t);
typedef void(__stdcall* DebugStringFn)(const char*);

// FUNCTION: GP4 0x004e94b0
int32_t __fastcall FUN_004e94b0(Unknown_004e94b0* self, void* /*edx*/, uint8_t* owner) {
    const GetHeapFn getHeap = GP4_IAT(GetHeapFn, 0x5f02a4);
    const AllocFn heapAlloc = GP4_IAT(AllocFn, 0x5f02a8);
    const DebugStringFn debugString = GP4_IAT(DebugStringFn, 0x5f0290);
    int32_t i;
    int32_t row;
    int32_t j;
    int32_t shrinkable = 0;
    int32_t maximum = 0;
    char text[80];

    int32_t* uses = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)self->VertexCount << 2);
    debugString("Processing model for Vertex Shader usage...\n");
    for (i = 0; i < self->VertexCount; i++)
        uses[i] = 0;
    for (row = 0; row < self->RowCount; row++) {
        for (j = 0; j < self->RowLengths[row]; j++)
            uses[self->RowVertices[row][j]]++;
    }
    for (i = 0; i < self->VertexCount; i++) {
        if (uses[i] > maximum)
            maximum = uses[i];
    }
    gp4::cdecl_<0x005db088, int>(text, "Maximum count: %d\n", maximum);
    debugString(text);
    gp4::cdecl_<0x005db088, int>(text, "Shrinking vertices, boundary: %f\n", (double)0.05f);
    debugString(text);
    for (row = 0; row < self->RowCount; row++) {
        for (j = 0; j < self->RowLengths[row]; j++) {
            if (self->RowBoundary[row][j] < GP4_GLOBAL(float, 0x005f0628))
                shrinkable++;
        }
    }
    gp4::cdecl_<0x005db088, int>(text, "Found %d shrinkable vertices.\n", shrinkable);
    debugString(text);
    debugString("Shrinking...\n");

    self->ShaderVertices = (uint32_t*)heapAlloc(getHeap(), 0, (uint32_t)self->VertexCount << 6);
    memset(self->ShaderVertices, 0, (uint32_t)self->VertexCount << 6);
    for (i = 0; i < self->VertexCount; i++) {
        self->ShaderVertices[i * 16 + 0] = self->SourceVertices[i * 8 + 0];
        self->ShaderVertices[i * 16 + 1] = self->SourceVertices[i * 8 + 1];
        self->ShaderVertices[i * 16 + 2] = self->SourceVertices[i * 8 + 2];
        self->ShaderVertices[i * 16 + 3] = self->SourceVertices[i * 8 + 3];
        self->ShaderVertices[i * 16 + 4] = self->SourceVertices[i * 8 + 4];
        self->ShaderVertices[i * 16 + 5] = self->SourceVertices[i * 8 + 5];
        self->ShaderVertices[i * 16 + 6] = self->SourceVertices[i * 8 + 6];
        self->ShaderVertices[i * 16 + 7] = self->SourceVertices[i * 8 + 7];
    }

    uses = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)self->VertexCount << 2);
    memset(uses, 0, (uint32_t)self->VertexCount << 2);
    for (row = 0; row < self->RowCount; row++) {
        for (j = 0; j < self->RowLengths[row]; j++) {
            const int32_t vertex = self->RowRefs[row][j * 2];
            const int32_t weight = self->RowRefs[row][j * 2 + 1];
            self->ShaderVertices[uses[vertex] + vertex * 16 + 8] = weight;
            ((float*)self->ShaderVertices)[uses[vertex] + vertex * 16 + 12] =
                (float)(row * GP4_GLOBAL(float, 0x005f0570));
            uses[vertex]++;
        }
    }

    if (gp4::thiscall_<0x0044f0a0, int>(*(void**)(owner + 4), self->VertexCount << 6, 8, 0, 0,
                                        &self->VertexBuffer, GP4_ARRAY(const char, 0x00664148)) != 0)
        return (int32_t)0x80004005;
    if (gp4::thiscall_<0x0044f220, int>(*(void**)(owner + 4), self->TriangleCount * 6, 8, 101, 0,
                                        &self->IndexBuffer, GP4_ARRAY(const char, 0x00664148)) != 0)
        return (int32_t)0x80004005;

    uint8_t* indexData;
    if (self->IndexBuffer->Lock(0, self->TriangleCount * 6, &indexData, 0) != 0)
        return (int32_t)0x80004005;
    memcpy(indexData, self->Indices, self->TriangleCount * 6);
    self->IndexBuffer->Unlock();

    uint8_t* vertexData;
    if (self->VertexBuffer->Lock(0, self->VertexCount << 6, &vertexData, 0) != 0)
        return (int32_t)0x80004005;
    memcpy(vertexData, self->ShaderVertices, self->VertexCount << 6);
    self->VertexBuffer->Unlock();
    return 0;
}
GP4_IMPL(0x004e94b0, FUN_004e94b0, "thiscall(ptr[0x70]:{0:u32{=4,4,4,0},4:i32[0..2], 8:i32[0..4], 0xc:ptr[0x10]:{0:i32[0..2],4:i32[0..2]}, 0x18:ptr[0x40]:bytes, 0x1c:ptr[0x10]:{0:ptr[0x10]:{0:i32[0..3],4:i32[0..3]},4:ptr[0x10]:{0:i32[0..3],4:i32[0..3]}}, 0x20:ptr[0x10]:{0:ptr[0x10]:{0:f32{=0.0,1.0,2.0},4:f32{=0.0,1.0,2.0}},4:ptr[0x10]:{0:f32{=0.0,1.0,2.0},4:f32{=0.0,1.0,2.0}}}, 0x34:ptr[0x80]:bytes, 0x3c:ptr[0x10]:{0:ptr[0x10]:{0:i32[0..3],4:u32[0..1000],8:i32[0..3],12:u32[0..1000]},4:ptr[0x10]:{0:i32[0..3],4:u32[0..1000],8:i32[0..3],12:u32[0..1000]}}}, ptr[8]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb80:u32{=2}, 0xb90:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:i32{=-1,0,1},0xb84:u32{=2}, 0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb9c:i32{=-1,0,1}}}) -> i32")
