#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_004e9870 {
    int32_t VertexCount;                // +0x00 32-byte vertex records
    int32_t RowCount;                   // +0x04
    int32_t TriangleCount;              // +0x08 Indices holds 3 per triangle
    int32_t* RowLengths;                // +0x0c
    float** RowPositions;               // +0x10 per-row arrays of x,y,z (allocated here)
    uint8_t Unknown14[4];
    int16_t* Indices;                   // +0x18
    uint8_t Unknown1c[8];
    float* Vertices;                    // +0x24 copy of SourceVertices with positions zeroed
    uint8_t Unknown28[0xc];
    float* SourceVertices;              // +0x34 8 floats per record
    float* RowMatrices;                 // +0x38 16 floats per row
    int32_t** RowRefs;                  // +0x3c per-row {vertex index, weight} pairs
    uint8_t Unknown40[0x24];
    void* VertexBuffer;                 // +0x64
    IDirect3DIndexBuffer8* IndexBuffer; // +0x68
};
#pragma pack(pop)

typedef void*(__stdcall* GetHeapFn)();
typedef void*(__stdcall* AllocFn)(void*, uint32_t, uint32_t);

// FUNCTION: GP4 0x004e9870
int32_t __fastcall FUN_004e9870(Unknown_004e9870* self, void* /*edx*/, uint8_t* owner, int32_t flag) {
    const GetHeapFn getHeap = GP4_IAT(GetHeapFn, 0x5f02a4);
    const AllocFn heapAlloc = GP4_IAT(AllocFn, 0x5f02a8);
    int32_t i;

    self->RowPositions = (float**)heapAlloc(getHeap(), 0, (uint32_t)self->RowCount << 2);
    for (i = 0; i < self->RowCount; i++)
        self->RowPositions[i] = (float*)heapAlloc(getHeap(), 0, (uint32_t)self->RowLengths[i] * 12);

    for (i = 0; i < self->RowCount; i++) {
        for (int32_t j = 0; j < self->RowLengths[i]; j++) {
            const float* m = self->RowMatrices + i * 16;
            const float* v = self->SourceVertices + self->RowRefs[i][j * 2] * 8;
            float* out = self->RowPositions[i] + j * 3;
            out[0] = m[8] * v[2] + m[4] * v[1] + v[0] * m[0] + m[12];
            out[1] = m[9] * v[2] + m[5] * v[1] + m[1] * v[0] + m[13];
            out[2] = m[10] * v[2] + m[6] * v[1] + m[2] * v[0] + m[14];
        }
    }

    if ((uint8_t)flag) {
        gp4::thiscall_<0x004e9ad0, int>(self, 0);
    } else {
        if (gp4::thiscall_<0x0044f0a0, int>(*(void**)(owner + 4), self->VertexCount << 5, 0, 0x112, 0,
                                            &self->VertexBuffer, GP4_ARRAY(const char, 0x00664148)))
            return 0x80004005;
    }

    if (gp4::thiscall_<0x0044f220, int>(*(void**)(owner + 4), self->TriangleCount * 6, 8, 0x65, 0,
                                        &self->IndexBuffer, GP4_ARRAY(const char, 0x00664148)))
        return 0x80004005;

    uint8_t* data;
    if (self->IndexBuffer->Lock(0, self->TriangleCount * 6, &data, 0))
        return 0x80004005;
    memcpy(data, self->Indices, self->TriangleCount * 6);
    self->IndexBuffer->Unlock();

    if (!self->Vertices) {
        self->Vertices = (float*)GP4_IAT(AllocFn, 0x5f02a8)(GP4_IAT(GetHeapFn, 0x5f02a4)(), 0,
                                                            (uint32_t)self->VertexCount << 5);
        for (i = 0; i < self->VertexCount; i++) {
            uint32_t* d = (uint32_t*)((uint8_t*)self->Vertices + i * 32);
            d[0] = 0;
            d[1] = 0;
            d[2] = 0;
            const uint32_t* s = (const uint32_t*)((uint8_t*)self->SourceVertices + i * 32 + 0xc);
            d = (uint32_t*)((uint8_t*)self->Vertices + i * 32 + 0xc);
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            *(uint32_t*)((uint8_t*)self->Vertices + i * 32 + 0x18) =
                *(uint32_t*)((uint8_t*)self->SourceVertices + i * 32 + 0x18);
            *(uint32_t*)((uint8_t*)self->Vertices + i * 32 + 0x1c) =
                *(uint32_t*)((uint8_t*)self->SourceVertices + i * 32 + 0x1c);
        }
    }
    return 0;
}
GP4_IMPL(0x004e9870, FUN_004e9870, "thiscall(ptr[0x100]:{0:i32{=4}, 4:i32{=1,2,3}, 8:i32[1..5], 0xc:ptr[0x40]:{0*4/4:i32{=4}}, 0x18:ptr[0x40]:i16[0..3], 0x24:nptr[0x80]:bytes, 0x34:ptr[0x80]:f32{=0.0,1.0,-2.5,0.3,100.7}, 0x38:ptr[0x100]:f32{=0.0,1.0,-1.5,0.1,3.3}, 0x3c:ptr[0x40]:{0*4/4:ptr[0x40]:{0:i32{=0}, 8:i32{=1}, 16:i32{=2}, 24:i32{=3}, 4:f32{=0.0,1.0,-1.0}, 12:f32{=0.0,1.0,-1.0}, 20:f32{=0.0,1.0,-1.0}, 28:f32{=0.0,1.0,-1.0}}}}, ptr[8]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb80:u32{=2}, 0xb90:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:i32{=-1,0,1}, 0xb84:u32{=2}, 0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb9c:i32{=-1,0,1}}}, i32{=0,1}) -> i32")
