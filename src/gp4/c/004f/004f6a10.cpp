#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct SkinMesh_004f6a10 {
    int vertexCount;           // 0x00
    int groupCount;            // 0x04
    uint8_t Unknown08[0x38];
    int rigidCount;            // 0x40
    int* rigidBone;            // 0x44
    float* rigidPos;           // 0x48
    float* rigidNormal;        // 0x4c
    float** blendPos;          // 0x50
    float** blendNormal;       // 0x54
    float** blendWeight;       // 0x58
    int** blendIndex;          // 0x5c
    int* blendCount;           // 0x60
    uint8_t Unknown64[0x10];
};

struct SkinModel_004f6a10 {
    uint8_t Unknown000[0x188];
    SkinMesh_004f6a10* meshes; // 0x188
    uint8_t Unknown18c[0x60];
    float* boneMatrices;       // 0x1ec, 16 floats each
};
#pragma pack(pop)

// Skins one mesh of a model into the two output buffers (positions and normals): the first
// rigidCount vertices follow one bone each, the rest are weighted sums over the bone groups.
// FUNCTION: GP4 0x004f6a10
int __fastcall FUN_004f6a10(SkinModel_004f6a10* self, void* /*edx*/, float* outPos, float* outNormal,
                            int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10,
                            int a11, int a12, int a13, int a14, int a15, int a16, int a17,
                            int meshIndex, int a19)
{
    using namespace gp4::x87;
    SkinMesh_004f6a10* mesh = &self->meshes[meshIndex];
    int i;

    for (i = 0; i < mesh->rigidCount; i++) {
        const float* m = self->boneMatrices + mesh->rigidBone[i] * 16;
        const float* p = mesh->rigidPos + i * 3;
        outPos[i * 3 + 0] = ((m[8] * p[2] + m[4] * p[1]) + p[0] * m[0]) + m[12];
        outPos[i * 3 + 1] = ((m[1] * p[0] + m[9] * p[2]) + m[5] * p[1]) + m[13];
        outPos[i * 3 + 2] = ((m[2] * p[0] + m[10] * p[2]) + m[6] * p[1]) + m[14];

        m = self->boneMatrices + mesh->rigidBone[i] * 16;
        p = mesh->rigidNormal + i * 3;
        outNormal[i * 3 + 0] = (m[8] * p[2] + m[4] * p[1]) + p[0] * m[0];
        outNormal[i * 3 + 1] = (m[9] * p[2] + m[5] * p[1]) + m[1] * p[0];
        outNormal[i * 3 + 2] = (m[10] * p[2] + m[6] * p[1]) + m[2] * p[0];
    }

    for (i = mesh->rigidCount; i < mesh->vertexCount; i++) {
        outPos[i * 3 + 0] = 0.0f;
        outPos[i * 3 + 1] = 0.0f;
        outPos[i * 3 + 2] = 0.0f;
        outNormal[i * 3 + 0] = 0.0f;
        outNormal[i * 3 + 1] = 0.0f;
        outNormal[i * 3 + 2] = 0.0f;
    }

    for (int g = 0; g < mesh->groupCount; g++) {
        for (int j = 0; j < mesh->blendCount[g]; j++) {
            const float* m = self->boneMatrices + g * 16;
            const float* p = mesh->blendPos[g] + j * 3;
            Ext x = ext_f32(m[8]) * ext_f32(p[2]) + ext_f32(m[4]) * ext_f32(p[1]) +
                    ext_f32(p[0]) * ext_f32(m[0]) + ext_f32(m[12]);
            Ext y = ext_f32(m[9]) * ext_f32(p[2]) + ext_f32(m[5]) * ext_f32(p[1]) +
                    ext_f32(m[1]) * ext_f32(p[0]) + ext_f32(m[13]);
            float z = narrow_f32(ext_f32(m[10]) * ext_f32(p[2]) + ext_f32(m[6]) * ext_f32(p[1]) +
                                 ext_f32(m[2]) * ext_f32(p[0]) + ext_f32(m[14]));
            const float* w = mesh->blendWeight[g] + j;
            float wx = narrow_f32(x * ext_f32(*w));
            Ext wy = y * ext_f32(*w);
            Ext wz = ext_f32(z) * ext_f32(*w);
            float* out = &outPos[mesh->blendIndex[g][j] * 3];
            out[0] = narrow_f32(ext_f32(wx) + ext_f32(out[0]));
            out = &outPos[mesh->blendIndex[g][j] * 3 + 1];
            *out = narrow_f32(wy + ext_f32(*out));
            out = &outPos[mesh->blendIndex[g][j] * 3 + 2];
            *out = narrow_f32(wz + ext_f32(*out));

            m = self->boneMatrices + g * 16;
            p = mesh->blendNormal[g] + j * 3;
            x = ext_f32(m[4]) * ext_f32(p[1]) + ext_f32(m[8]) * ext_f32(p[2]) +
                ext_f32(p[0]) * ext_f32(m[0]);
            y = ext_f32(m[5]) * ext_f32(p[1]) + ext_f32(m[1]) * ext_f32(p[0]) +
                ext_f32(m[9]) * ext_f32(p[2]);
            z = narrow_f32(ext_f32(m[6]) * ext_f32(p[1]) + ext_f32(m[2]) * ext_f32(p[0]) +
                           ext_f32(m[10]) * ext_f32(p[2]));
            w = mesh->blendWeight[g] + j;
            wx = narrow_f32(x * ext_f32(*w));
            wy = y * ext_f32(*w);
            wz = ext_f32(z) * ext_f32(*w);
            out = &outNormal[mesh->blendIndex[g][j] * 3];
            out[0] = narrow_f32(ext_f32(wx) + ext_f32(out[0]));
            out = &outNormal[mesh->blendIndex[g][j] * 3 + 1];
            *out = narrow_f32(wy + ext_f32(*out));
            out = &outNormal[mesh->blendIndex[g][j] * 3 + 2];
            *out = narrow_f32(wz + ext_f32(*out));
        }
    }
    return mesh->vertexCount;
}
GP4_IMPL(0x004f6a10, FUN_004f6a10,
         "thiscall(ptr[0x200]:{0x188:ptr[0xe8]:{0x74:u32[0..6], 0x78:u32[0..3], 0xb4:u32[0..3], "
         "0xb8:ptr[0x20]:{0*4/4:u32[0..3]}, "
         "0xbc:ptr[0x40]:f32{=0.1,-3.7,1.0000001,1234.5678,0.333,7.77}, "
         "0xc0:ptr[0x40]:f32{=0.1,-3.7,1.0000001,1234.5678,0.333,7.77}, "
         "0xc4:ptr[0x10]:{0*4/4:ptr[0x40]:f32{=0.1,-3.7,1.0000001,1234.5678,0.333,7.77}}, "
         "0xc8:ptr[0x10]:{0*4/4:ptr[0x40]:f32{=0.1,-3.7,1.0000001,1234.5678,0.333,7.77}}, "
         "0xcc:ptr[0x10]:{0*4/4:ptr[0x10]:f32{=0.1,0.7,1.0000001,0.333}}, "
         "0xd0:ptr[0x10]:{0*4/4:ptr[0x10]:{0*4/4:u32[0..5]}}, "
         "0xd4:ptr[0x10]:{0*4/4:u32[0..3]}}, "
         "0x1ec:ptr[0x100]:f32{=0.1,-3.7,1.0000001,1234.5678,0.333,7.77,-0.009}}, "
         "ptr[0x60]:f32{=0.5,-2.25,100.1}, ptr[0x60]:f32{=0.5,-2.25,100.1}, "
         "i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32{=1}, i32) -> i32")
