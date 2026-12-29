#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);

#pragma pack(push, 1)
struct SkinVertex_004e9060 {            // 0x20 bytes
    float Unknown00[4];
    float Value10;
    float Value14;
    float Unknown18[2];
};
struct BoneWeight_004e9060 {            // one vertex a bone moves
    int32_t Vertex;
    float Weight;
};
struct BoneLinks_004e9060 {             // 0x10 bytes
    uint32_t Value00;
    int32_t Count;
    uint32_t* Links;
    uint32_t Value0c;
};
struct SkinnedModel_004e9060 {
    int32_t VertexCount;
    int32_t BoneCount;
    int32_t TriangleCount;
    int32_t* WeightCounts;              // per bone
    uint8_t Unknown10[8];
    uint16_t* Indices;                  // 3 per triangle
    int32_t** BoneVertices;             // per bone: the vertex numbers of BoneWeights
    float** BoneVertexWeights;          // per bone: the weights of BoneWeights
    uint8_t Unknown24[4];
    BoneLinks_004e9060* Links;          // per bone
    float (*Vectors)[3];                // per bone
    float (*Quads)[4];                  // per bone
    SkinVertex_004e9060* Vertices;
    float (*Matrices)[16];              // per bone
    BoneWeight_004e9060** BoneWeights;  // per bone
};
#pragma pack(pop)

static void ReadFromFile(void* out, int size, int count, int file) {
    gp4::cdecl_<0x005dc726, int>(out, size, count, file);
}

// Loads a skinned model file: counts, vertices, indices, then per-bone matrices, vertex weights, placements and
// link lists. Afterwards turns every triangle round and rotates the vertex pair at +0x10 by (a, b) -> (b, -a).
// Name: provisional, from what it reads; its caller hands the object to the "Processing model for Vertex Shader
// usage" step.
// FUNCTION: GP4 0x004e9060
int __fastcall SkinnedModel_LoadFile(SkinnedModel_004e9060* self, void* /*edx*/, int /*owner*/, const char* path) {
    int file = gp4::stdcall_<0x0046b1a0, int>(gp4::stdcall_<0x0046b070, int>(path),
                                              GP4_ARRAY(const char, 0x0063ea60));
    if (file == 0) {
        return (int)0x80004005;         // E_FAIL
    }
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);

    ReadFromFile(&self->VertexCount, 4, 1, file);
    ReadFromFile(&self->TriangleCount, 4, 1, file);
    ReadFromFile(&self->BoneCount, 4, 1, file);

    self->Vertices = (SkinVertex_004e9060*)heapAlloc(getProcessHeap(), 0, self->VertexCount * 0x20);
    ReadFromFile(self->Vertices, 0x20, self->VertexCount, file);
    self->Indices = (uint16_t*)heapAlloc(getProcessHeap(), 0, self->TriangleCount * 6);
    ReadFromFile(self->Indices, 2, self->TriangleCount * 3, file);
    self->Matrices = (float (*)[16])heapAlloc(getProcessHeap(), 0, self->BoneCount * 0x40);
    ReadFromFile(self->Matrices, 0x40, self->BoneCount, file);

    self->WeightCounts = (int32_t*)heapAlloc(getProcessHeap(), 0, self->BoneCount * 4);
    self->BoneWeights = (BoneWeight_004e9060**)heapAlloc(getProcessHeap(), 0, self->BoneCount * 4);
    for (int bone = 0; bone < self->BoneCount; bone++) {
        ReadFromFile(&self->WeightCounts[bone], 4, 1, file);
        if (self->WeightCounts[bone] == 0) {
            self->BoneWeights[bone] = nullptr;
        } else {
            self->BoneWeights[bone] =
                (BoneWeight_004e9060*)heapAlloc(getProcessHeap(), 0, self->WeightCounts[bone] * 8);
            ReadFromFile(self->BoneWeights[bone], 8, self->WeightCounts[bone], file);
        }
    }

    self->BoneVertexWeights = (float**)heapAlloc(getProcessHeap(), 0, self->BoneCount * 4);
    self->BoneVertices = (int32_t**)heapAlloc(getProcessHeap(), 0, self->BoneCount * 4);
    for (int bone = 0; bone < self->BoneCount; bone++) {
        if (self->WeightCounts[bone] == 0) {
            self->BoneVertexWeights[bone] = nullptr;
            self->BoneVertices[bone] = nullptr;
        } else {
            self->BoneVertexWeights[bone] =
                (float*)heapAlloc(getProcessHeap(), 0, self->WeightCounts[bone] * 4);
            self->BoneVertices[bone] =
                (int32_t*)heapAlloc(getProcessHeap(), 0, self->WeightCounts[bone] * 4);
        }
        for (int i = 0; i < self->WeightCounts[bone]; i++) {
            // The weight is copied as raw bits.
            ((int32_t*)self->BoneVertexWeights[bone])[i] = *(const int32_t*)&self->BoneWeights[bone][i].Weight;
            self->BoneVertices[bone][i] = self->BoneWeights[bone][i].Vertex;
        }
    }

    self->Vectors = (float (*)[3])heapAlloc(getProcessHeap(), 0, self->BoneCount * 0xc);
    self->Quads = (float (*)[4])heapAlloc(getProcessHeap(), 0, self->BoneCount * 0x10);
    for (int bone = 0; bone < self->BoneCount; bone++) {
        ReadFromFile(&self->Vectors[bone], 1, 0xc, file);
        ReadFromFile(&self->Quads[bone], 1, 0x10, file);
    }

    self->Links = (BoneLinks_004e9060*)heapAlloc(getProcessHeap(), 0, self->BoneCount * 0x10);
    for (int bone = 0; bone < self->BoneCount; bone++) {
        ReadFromFile(&self->Links[bone].Value00, 1, 4, file);
        ReadFromFile(&self->Links[bone].Value0c, 1, 4, file);
        ReadFromFile(&self->Links[bone].Count, 1, 4, file);
        if (self->Links[bone].Count > 0) {
            self->Links[bone].Links =
                (uint32_t*)heapAlloc(getProcessHeap(), 0, self->Links[bone].Count * 4);
            for (int i = 0; i < self->Links[bone].Count; i++) {
                ReadFromFile(&self->Links[bone].Links[i], 1, 4, file);
            }
        } else {
            self->Links[bone].Links = nullptr;
        }
    }
    gp4::stdcall_<0x0046b280, int>(file);

    for (int i = 0; i < self->TriangleCount * 3; i += 3) {
        const uint16_t third = self->Indices[i + 2];
        self->Indices[i + 2] = self->Indices[i + 1];
        self->Indices[i + 1] = third;
    }
    for (int i = 0; i < self->VertexCount; i++) {
        SkinVertex_004e9060* vertex = &self->Vertices[i];
        const float first = vertex->Value10;
        *(int32_t*)&vertex->Value10 = *(const int32_t*)&vertex->Value14;
        vertex->Value14 = -first;
    }
    return 0;
}
// One file image per name: the counts and the offsets that follow from them are fixed, all other bytes are random.
// g has no `!`: it covers the failed open (its counts are 0, so a failed read leaves nothing uninitialised).
#define FILE_A "ax!:buf[0xc]:{0*3/4:i32{=0}}"
#define FILE_B "bx!:buf[0x9e]:{*bytes, 0:i32{=1}, 4:i32{=1}, 8:i32{=1}, 0xc*8/4:f32, 0x72:i32{=0}, 0x9a:i32{=0}}"
#define FILE_C "cx!:buf[0x16c]:{*bytes, 0:i32{=3}, 4:i32{=2}, 8:i32{=2}, 0xc*24/4:f32, 0xf8:i32{=2}, 0x10c:i32{=0}, " \
    "0x150:i32{=0}, 0x15c:i32{=3}}"
#define FILE_D "dx!:buf[0x1ce]:{*bytes, 0:i32{=2}, 4:i32{=3}, 8:i32{=3}, 0xc*16/4:f32, 0x11e:i32{=1}, 0x12a:i32{=0}, " \
    "0x12e:i32{=3}, 0x1a6:i32{=2}, 0x1ba:i32{=0,-1}, 0x1c6:i32{=1}}"
#define FILE_E "ex!:buf[0x130]:{*bytes, 0:i32{=4}, 4:i32{=0}, 8:i32{=1}, 0xc*32/4:f32, 0xcc:i32{=5}, 0x11c:i32{=4}}"
#define FILE_F "fx!:buf[0x24]:{*bytes, 0:i32{=0}, 4:i32{=4}, 8:i32{=0}}"
#define FILE_G "gx:buf[0xc]:{0*3/4:i32{=0}}"
GP4_IMPL(0x004e9060, SkinnedModel_LoadFile,
    "thiscall(ptr[0x40]:{*bytes, 0*3/4:i32{=0}}, i32, "
    "ptr[0x10]:{0:u32{=0x7861,0x7862,0x7863,0x7864,0x7865,0x7866,0x7867}}) -> i32; "
    "gfields={0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c38:u32{=0}}; "
    "files={" FILE_A ", " FILE_B ", " FILE_C ", " FILE_D ", " FILE_E ", " FILE_F ", " FILE_G "}")
