#include <gp4/gp4.h>

#pragma pack(push, 1)
struct SkinnedModel_004e8f70 {          // 0x74 bytes
    int32_t VertexCount;
    int32_t BoneCount;
    int32_t TriangleCount;
    int32_t* WeightCounts;              // per bone
    float** BonePositions;              // per bone: the vertices it moves, in its own space
    float** BoneNormals;
    uint16_t* Indices;                  // 3 per triangle
    int32_t** BoneVertices;
    float** BoneVertexWeights;
    void* BlendedVertices;              // 0x20 bytes each
    void* Links;                        // 0x10 bytes per bone
    float* Vectors;
    float* Quads;
    void* Vertices;                     // as read from the file, 0x20 bytes each
    float* Matrices;                    // per bone
    void** BoneWeights;
    int32_t RigidCount;                 // vertices moved by one bone only; not reset here
    int32_t* RigidBones;
    float* RigidPositions;
    float* RigidNormals;
    float** SoftPositions;              // per bone, like the four below
    float** SoftNormals;
    float** SoftWeights;
    int32_t** SoftVertices;
    int32_t* SoftCounts;
    void* VertexBuffer;
    void* IndexBuffer;
    void* ShaderVertices;               // 0x40 bytes each
    uint8_t UseVertexShader;
    uint8_t SplitVertices;              // rigid and soft vertices apart
    uint8_t BlendNormals;
    uint8_t Unknown73;
};
#pragma pack(pop)

static const int kFail = (int)0x80004005;   // E_FAIL

// Loads a skinned model: resets the object, reads the file, then prepares the vertices for a vertex shader or
// for blending on the processor (with or without normals). Returns 0, or E_FAIL when a step fails.
// Name: provisional, from its callees SkinnedModel_LoadFile and the "Processing model for Vertex Shader usage"
// step; its caller loads the models of a list with it. Field names follow what those callees do with them.
// FUNCTION: GP4 0x004e8f70
int __fastcall SkinnedModel_Load(SkinnedModel_004e8f70* self, void* /*edx*/, void* owner, const char* path,
                                 uint8_t useVertexShader, int splitVertices, uint8_t blendNormals) {
    self->UseVertexShader = useVertexShader;
    self->SplitVertices = (uint8_t)splitVertices;
    self->BlendNormals = blendNormals;
    self->WeightCounts = nullptr;
    self->BonePositions = nullptr;
    self->BoneNormals = nullptr;
    self->Indices = nullptr;
    self->BoneVertices = nullptr;
    self->BoneVertexWeights = nullptr;
    self->BlendedVertices = nullptr;
    self->Links = nullptr;
    self->Vectors = nullptr;
    self->Quads = nullptr;
    self->Vertices = nullptr;
    self->Matrices = nullptr;
    self->BoneWeights = nullptr;
    self->RigidBones = nullptr;
    self->RigidPositions = nullptr;
    self->RigidNormals = nullptr;
    self->SoftPositions = nullptr;
    self->SoftNormals = nullptr;
    self->SoftWeights = nullptr;
    self->SoftVertices = nullptr;
    self->SoftCounts = nullptr;
    self->ShaderVertices = nullptr;
    self->VertexBuffer = nullptr;
    self->IndexBuffer = nullptr;

    if (gp4::thiscall_<0x004e9060, int>(self, owner, path) != 0) {
        return kFail;
    }
    int result;
    if (useVertexShader != 0) {
        result = gp4::thiscall_<0x004e94b0, int>(self, owner);
    } else if (blendNormals != 0) {
        result = gp4::thiscall_<0x004ea160, int>(self, owner, splitVertices);
    } else {
        result = gp4::thiscall_<0x004e9870, int>(self, owner, splitVertices);
    }
    return result != 0 ? kFail : 0;
}
// One file image per name (see 0x004e9060). The callees need every vertex moved by at least one bone, by at most
// four, and with weight 1 at most once. A full stream table (0x00b48ea0 = 0) makes the open fail.
#define W "f32{=0.0,1.0,0.03,0.5}"
#define SOFT "f32{=0.0,0.03,0.5}"
#define FILE_A "ax!:buf[0xc]:{0*3/4:i32{=0}}"
#define FILE_B "bx!:buf[0xa6]:{*bytes, 0*3/4:i32{=1}, 0xc*8/4:f32, 0x2c*3/2:u16{=0}, 0x32*16/4:f32, 0x72:i32{=1}, " \
    "0x76:i32{=0}, 0x7a:" W ", 0xa2:i32{=0}}"
#define FILE_C "cx!:buf[0x17c]:{*bytes, 0:i32{=3}, 4:i32{=2}, 8:i32{=2}, 0xc*24/4:f32, 0x6c*6/2:u16[0..2], " \
    "0x78*32/4:f32, 0xf8:i32{=2}, 0xfc:i32{=0}, 0x100:" W ", 0x104:i32{=1}, 0x108:" W ", 0x10c:i32{=2}, " \
    "0x110:i32{=2}, 0x114:" W ", 0x118:i32[0..1], 0x11c:" SOFT ", 0x160:i32{=0}, 0x16c:i32{=3}}"
#define FILE_D "dx!:buf[0x1ce]:{*bytes, 0:i32{=2}, 4:i32{=3}, 8:i32{=3}, 0xc*16/4:f32, 0x4c*9/2:u16[0..1], " \
    "0x5e*48/4:f32, 0x11e:i32{=1}, 0x122:i32{=0}, 0x126:" W ", 0x12a:i32{=0}, 0x12e:i32{=3}, 0x132:i32{=1}, " \
    "0x136:" W ", 0x13a:i32{=0}, 0x13e:" SOFT ", 0x142:i32{=1}, 0x146:" SOFT ", 0x1a6:i32{=2}, 0x1ba:i32{=0,-1}, " \
    "0x1c6:i32{=1}}"
#define COUNTER "ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap"
GP4_IMPL(0x004e8f70, SkinnedModel_Load,
    "thiscall(ptr[0x74]:bytes, "
    "ptr[8]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb80:u32{=2}, 0xb84:u32{=2}, "
    "0xb90:" COUNTER ", 0xb94:" COUNTER ", 0xb98:i32{=-1,0,1}, 0xb9c:i32{=-1,0,1}}}, "
    "ptr[0x10]:{0:u32{=0x7861,0x7862,0x7862,0x7863,0x7864}}, "
    "u32{=0,0,1,0x100}, u32{=0,1,0x100}, u32{=0,1,0x100}) -> i32; "
    "gfields={0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c38:u32{=0}, "
    "0x00b48ea0:u32{=0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0}}; "
    "files={" FILE_A ", " FILE_B ", " FILE_C ", " FILE_D "}; cases=300")
