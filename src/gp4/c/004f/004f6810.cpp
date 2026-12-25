#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct SkinMesh_004f6810 {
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

struct SkinModel_004f6810 {
    uint8_t Unknown000[0x188];
    SkinMesh_004f6810* meshes; // 0x188
    uint8_t Unknown18c[0x60];
    float* boneMatrices;       // 0x1ec, 16 floats each
};
#pragma pack(pop)

// Skins the positions of one mesh of a model: the first rigidCount vertices follow one bone each,
// the rest are weighted sums over the bone groups.
// FUNCTION: GP4 0x004f6810
int __fastcall FUN_004f6810(SkinModel_004f6810* self, void* /*edx*/, float* outPos,
                            int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                            int a10, int a11, int a12, int a13, int a14, int a15, int a16,
                            int meshIndex, int a18)
{
    using namespace gp4::x87;
    SkinMesh_004f6810* mesh = &self->meshes[meshIndex];
    int i;

    for (i = 0; i < mesh->rigidCount; i++) {
        const float* m = self->boneMatrices + mesh->rigidBone[i] * 16;
        const float* p = mesh->rigidPos + i * 3;
        outPos[i * 3 + 0] = ((m[8] * p[2] + m[4] * p[1]) + p[0] * m[0]) + m[12];
        outPos[i * 3 + 1] = ((m[1] * p[0] + m[9] * p[2]) + m[5] * p[1]) + m[13];
        outPos[i * 3 + 2] = ((m[2] * p[0] + m[10] * p[2]) + m[6] * p[1]) + m[14];
    }

    for (i = mesh->rigidCount; i < mesh->vertexCount; i++) {
        int* v = (int*)(outPos + i * 3);
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
    }

    for (int g = 0; g < mesh->groupCount; g++) {
        for (int j = 0; j < mesh->blendCount[g];) {
            const float* m = self->boneMatrices + g * 16;
            const float* p = mesh->blendPos[g] + j * 3;
            Ext x = ((ext_f32(m[8]) * ext_f32(p[2]) + ext_f32(m[4]) * ext_f32(p[1]))
                     + ext_f32(p[0]) * ext_f32(m[0])) + ext_f32(m[12]);
            Ext y = ((ext_f32(m[9]) * ext_f32(p[2]) + ext_f32(m[5]) * ext_f32(p[1]))
                     + ext_f32(m[1]) * ext_f32(p[0])) + ext_f32(m[13]);
            float z = narrow_f32(((ext_f32(m[10]) * ext_f32(p[2]) + ext_f32(m[6]) * ext_f32(p[1]))
                                  + ext_f32(m[2]) * ext_f32(p[0])) + ext_f32(m[14]));
            const float* w = mesh->blendWeight[g] + j;
            j++;
            float wx = narrow_f32(x * ext_f32(*w));
            Ext wy = y * ext_f32(*w);
            Ext wz = ext_f32(z) * ext_f32(*w);
            float* o = outPos + mesh->blendIndex[g][j - 1] * 3;
            o[0] = narrow_f32(ext_f32(wx) + ext_f32(o[0]));
            o = outPos + mesh->blendIndex[g][j - 1] * 3 + 1;
            *o = narrow_f32(wy + ext_f32(*o));
            o = outPos + mesh->blendIndex[g][j - 1] * 3 + 2;
            *o = narrow_f32(wz + ext_f32(*o));
        }
    }
    return mesh->vertexCount;
}
GP4_IMPL(0x004f6810, FUN_004f6810, "thiscall(ptr[0x1f4]:{0x188:ptr[0x74]:{0:i32[0..8], 4:i32[0..3], 0x40:i32[0..4], 0x44:ptr[0x10]:i32[0..3], 0x48:ptr[0x40]:f32, 0x50:ptr[0x10]:{0*4/4:ptr[0x40]:f32}, 0x58:ptr[0x10]:{0*4/4:ptr[0x20]:f32}, 0x5c:ptr[0x10]:{0*4/4:ptr[0x20]:i32[0..7]}, 0x60:ptr[0x10]:i32[0..4]}, 0x1ec:ptr[0x100]:f32}, ptr[0x68]:f32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32{=0}, i32) -> i32")
