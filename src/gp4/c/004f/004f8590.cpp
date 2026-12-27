#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct Matrix_004f8590 { float m[16]; };

struct Vertex_004f8590 {                 // FVF 0x112: position, normal, one texture coordinate
    uint32_t position[3];
    uint32_t normal[3];
    uint32_t uv[2];
};

struct Mesh_004f8590 {                   // one level of detail of the figure
    int32_t vertexCount;                 // 0x00
    int32_t boneCount;                   // 0x04
    int32_t primitiveCount;              // 0x08
    uint8_t Unknown0c[0x24 - 0x0c];
    Vertex_004f8590* sourceVertices;     // 0x24 only the texture coordinates are read here
    uint8_t Unknown28[0x68 - 0x28];
    IDirect3DIndexBuffer8* indices;      // 0x68
    uint8_t Unknown6c[0x74 - 0x6c];
};

struct DynamicVB_004f8590 {              // built by 0x004f2c20
    void* owner;                         // 0x00
    IDirect3DVertexBuffer8* buffer;      // 0x04
    uint8_t Unknown08[0x14 - 0x08];
    uint32_t capacity;                   // 0x14 in vertices
    uint32_t stride;                     // 0x18
    uint32_t cursor;                     // 0x1c first free vertex
    uint32_t lockStart;                  // 0x20 first vertex of the last lock
    int32_t lockCount;                   // 0x24
};

struct BonePose_004f8590 {
    float rotation[4];                   // quaternion
    float translation[3];
};

struct Figure_004f8590 {
    uint8_t Unknown00[0x24];
    int32_t animKind;                    // 0x24
    int32_t animStep;                    // 0x28
    uint8_t Unknown2c[0x3c - 0x2c];
    int32_t targetIndex;                 // 0x3c
    uint8_t Unknown40[0x78 - 0x40];
    float height;                        // 0x78
    uint8_t Unknown7c[0x90 - 0x7c];
    BonePose_004f8590* pose;             // 0x90
    uint8_t Unknown94[0xa0 - 0x94];
};

struct AnimStep_004f8590 {
    int32_t kind;                        // 0x00
    uint8_t Unknown04[0x1c - 0x04];
    int32_t* targets;                    // 0x1c
    uint8_t Unknown20[0x50 - 0x20];
};

struct AnimScript_004f8590 {
    uint32_t Unknown00;
    AnimStep_004f8590* steps;            // 0x04
};

struct AnimState_004f8590 {
    uint8_t Unknown00[0x1c];
    AnimScript_004f8590* script;         // 0x1c
};

struct CrewRenderer_004f8590 {
    uint8_t Unknown000[0x14];
    int32_t* figuresPerCrew;             // 0x014
    uint8_t Unknown018[0x20 - 0x18];
    int32_t* crewModel;                  // 0x020 0..2
    uint8_t Unknown024[0x28 - 0x24];
    uint8_t* matrixIsWorld;              // 0x028 per figure: figureMatrices already in world space
    uint8_t Unknown02c[0x30 - 0x2c];
    int32_t crewCount;                   // 0x030
    uint8_t Unknown034[0xe8 - 0x34];
    Class_005f04b8* renderer;            // 0x0e8
    uint8_t Unknown0ec[0x188 - 0xec];
    Mesh_004f8590* meshes;               // 0x188
    uint8_t Unknown18c[0x198 - 0x18c];
    void* equipment;                     // 0x198
    D3DMATERIAL8 material;               // 0x19c
    uint8_t Unknown1e0[0x1e8 - 0x1e0];
    IDirect3DBaseTexture8** textures;    // 0x1e8
    Matrix_004f8590* boneMatrices;       // 0x1ec
    uint8_t Unknown1f0[0x1fc - 0x1f0];
    uint8_t* crewActive;                 // 0x1fc
    uint8_t* crewVisible;                // 0x200
    uint8_t* crewNear;                   // 0x204 selects the detailed mesh
    uint8_t Unknown208[0x20c - 0x208];
    uint8_t* figureActive;               // 0x20c
    Matrix_004f8590* figureMatrices;     // 0x210
    uint8_t* figureVisible;              // 0x214
    Figure_004f8590* figures;            // 0x218
    int32_t currentStep;                 // 0x21c
    uint8_t Unknown220[0x62c - 0x220];
    DynamicVB_004f8590* dynamicVB;       // 0x62c
    uint8_t Unknown630[0x650 - 0x630];
    AnimState_004f8590* animStates;      // 0x650
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_00a9f560 GP4_ARRAY(uint32_t, 0x00a9f560)    // skinned positions
#define DAT_00a9f564 GP4_ARRAY(uint32_t, 0x00a9f564)
#define DAT_00a9f568 GP4_ARRAY(uint32_t, 0x00a9f568)
#define DAT_00aa0828 GP4_ARRAY(uint32_t, 0x00aa0828)    // skinned normals
#define DAT_00aa082c GP4_ARRAY(uint32_t, 0x00aa082c)
#define DAT_00aa0830 GP4_ARRAY(uint32_t, 0x00aa0830)
#define DAT_00aa0820 GP4_GLOBAL(float*, 0x00aa0820)             // crew positions, three floats each
#define DAT_00aa1ae8 GP4_GLOBAL(Matrix_004f8590*, 0x00aa1ae8)   // crew matrices
#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;

static inline void RenderState(CrewRenderer_004f8590* self, int state, uint32_t value) {
    gp4::thiscall_<0x0044d290, int>(self->renderer, state, value);
}

static inline void StageState(CrewRenderer_004f8590* self, int stage, int type, int value) {
    gp4::thiscall_<0x0044d310, int>(self->renderer, stage, type, value);
}

static inline void SetTexture(Class_005f04b8* renderer, int stage, IDirect3DBaseTexture8* texture) {
    if (renderer->textureFlags_1f9c[stage] < 0 || renderer->stageTexture_1f7c[stage] != texture) {
        renderer->stageTexture_1f7c[stage] = texture;
        renderer->textureFlags_1f9c[stage] = 1;
        renderer->texturesDirty_1fa4 = 1;
    }
}

// a0*b0 + a1*b1 + a2*b2, kept at extended precision
static inline Ext Dot(float a0, float b0, float a1, float b1, float a2, float b2) {
    return ext_f32(a0) * ext_f32(b0) + ext_f32(a1) * ext_f32(b1) + ext_f32(a2) * ext_f32(b2);
}

// Reserves room for `count` vertices in the ring and returns the locked memory (null on failure).
static inline Vertex_004f8590* LockVertices(DynamicVB_004f8590* vb, uint32_t count) {
    uint8_t* locked = 0;
    if (vb->cursor + count > vb->capacity) {
        if (vb->buffer->Lock(0, vb->stride * count, &locked, 0x2800) != 0)
            locked = 0;
        vb->lockStart = 0;
        vb->cursor = count;
    } else {
        if (vb->buffer->Lock(vb->stride * vb->cursor, count * vb->stride, &locked, 0x1800) != 0)
            locked = 0;
        vb->lockStart = vb->cursor;
        vb->cursor = count + vb->cursor;
    }
    vb->lockCount++;
    return reinterpret_cast<Vertex_004f8590*>(locked);
}

// figure * crew (rotation part and translation), then the crew position in x and z; the height is the figure's.
static void ComputeWorld(Matrix_004f8590* world, const float* a, const float* b, const float* crewPosition,
                         float height) {
    float* w = world->m;
    w[0] = narrow_f32(Dot(b[8], a[2], a[1], b[4], a[0], b[0]));
    w[4] = narrow_f32(Dot(b[0], a[4], a[6], b[8], a[5], b[4]));
    w[8] = narrow_f32(Dot(b[8], a[10], a[9], b[4], a[8], b[0]));
    const Ext x = Dot(b[0], a[12], a[13], b[4], b[8], a[14]) + ext_f32(b[12]);
    w[1] = narrow_f32(Dot(b[9], a[2], a[0], b[1], a[1], b[5]));
    w[5] = narrow_f32(Dot(a[6], b[9], b[5], a[5], a[4], b[1]));
    w[9] = narrow_f32(Dot(b[9], a[10], b[5], a[9], a[8], b[1]));
    w[3] = 0.0f;
    w[7] = 0.0f;
    w[11] = 0.0f;
    w[15] = 1.0f;
    w[2] = narrow_f32(Dot(a[0], b[2], b[10], a[2], a[1], b[6]));
    w[6] = narrow_f32(Dot(a[4], b[2], a[6], b[10], a[5], b[6]));
    w[10] = narrow_f32(Dot(b[10], a[10], a[8], b[2], a[9], b[6]));
    const Ext z = Dot(a[13], b[6], b[2], a[12], b[10], a[14]) + ext_f32(b[14]);
    w[12] = narrow_f32(x + ext_f32(crewPosition[0]));
    w[13] = height;
    w[14] = narrow_f32(z + ext_f32(crewPosition[2]));
}

// The bone's local matrix: the pose rotation with every element blended with the two others of its row
// (scale 0x005f0420), plus the pose translation. The original spills some products to float slots and
// keeps others on the x87 stack.
static void ComputeBone(float* bone, const BonePose_004f8590* pose) {
    float t[3];
    float m[16];
    t[0] = pose->translation[0];
    t[1] = pose->translation[1];
    t[2] = pose->translation[2];
    gp4::stdcall_<0x0055d0b3, int>(m, pose);    // D3DXMatrixRotationQuaternion
    const Ext scale = ext_f32(DAT_005f0420);

    const Ext m2 = ext_f32(m[2]) * scale;
    const Ext m1 = ext_f32(m[1]) * scale;
    bone[0] = narrow_f32(ext_f32(m[0]) + m1 + m2);
    const Ext m6 = ext_f32(m[6]) * scale;
    const Ext m5 = ext_f32(narrow_f32(ext_f32(m[5]) * scale));
    bone[4] = narrow_f32(ext_f32(m[4]) + m5 + m6);
    const Ext m10 = ext_f32(m[10]) * scale;
    const Ext m9 = ext_f32(narrow_f32(ext_f32(m[9]) * scale));
    bone[8] = narrow_f32(ext_f32(m[8]) + m9 + m10);
    const Ext m14 = ext_f32(narrow_f32(ext_f32(m[14]) * scale));
    const Ext m13 = ext_f32(narrow_f32(ext_f32(m[13]) * scale));
    bone[12] = narrow_f32(ext_f32(m[12]) + ext_f32(t[0]) + m13 + m14);

    const Ext m0 = ext_f32(narrow_f32(ext_f32(m[0]) * scale));
    bone[1] = narrow_f32(ext_f32(m[1]) + m0 + m2);
    const Ext m4 = ext_f32(narrow_f32(ext_f32(m[4]) * scale));
    bone[5] = narrow_f32(ext_f32(m[5]) + m4 + m6);
    const Ext m8 = ext_f32(narrow_f32(ext_f32(m[8]) * scale));
    bone[9] = narrow_f32(ext_f32(m[9]) + m8 + m10);
    const Ext m12 = ext_f32(narrow_f32(ext_f32(m[12]) * scale));
    bone[13] = narrow_f32(ext_f32(m[13]) + ext_f32(t[1]) + m12 + m14);

    bone[2] = narrow_f32(ext_f32(m[2]) + m0 + m1);
    bone[6] = narrow_f32(ext_f32(m[6]) + m4 + m5);
    bone[10] = narrow_f32(ext_f32(m[10]) + m8 + m9);
    bone[14] = narrow_f32(ext_f32(m[14]) + ext_f32(t[2]) + m12 + m13);
}

// bone * world, written to the skinning matrix.
static void TransformBone(float* out, const float* b, const float* w) {
    out[0] = narrow_f32(Dot(w[4], b[1], w[8], b[2], w[0], b[0]));
    out[4] = narrow_f32(Dot(w[8], b[6], w[4], b[5], b[4], w[0]));
    out[8] = narrow_f32(Dot(w[8], b[10], b[8], w[0], w[4], b[9]));
    out[12] = narrow_f32(Dot(b[12], w[0], w[4], b[13], w[8], b[14]) + ext_f32(w[12]));
    out[1] = narrow_f32(Dot(w[5], b[1], w[9], b[2], w[1], b[0]));
    out[5] = narrow_f32(Dot(w[9], b[6], w[5], b[5], w[1], b[4]));
    out[9] = narrow_f32(Dot(w[9], b[10], w[1], b[8], w[5], b[9]));
    out[13] = narrow_f32(Dot(w[1], b[12], w[5], b[13], w[9], b[14]) + ext_f32(w[13]));
    out[2] = narrow_f32(Dot(w[6], b[1], w[10], b[2], w[2], b[0]));
    out[6] = narrow_f32(Dot(w[10], b[6], w[6], b[5], w[2], b[4]));
    out[10] = narrow_f32(Dot(w[10], b[10], w[2], b[8], w[6], b[9]));
    out[11] = 0.0f;
    out[7] = 0.0f;
    out[3] = 0.0f;
    out[15] = 1.0f;
    out[14] = narrow_f32(Dot(w[2], b[12], w[6], b[13], w[10], b[14]) + ext_f32(w[14]));
}

// Draws every visible crew figure from the dynamic vertex buffer: skins the figure's mesh on the CPU,
// copies the vertices into the locked ring, draws them, and places the equipment the figure's current
// animation step carries; the equipment itself is drawn at the end.
// FUNCTION: GP4 0x004f8590
int __fastcall FUN_004f8590(CrewRenderer_004f8590* self) {
    int detail = 0;
    uint32_t savedAmbient;

    gp4::thiscall_<0x0044d3b0, int>(self->renderer, 0x8b, &savedAmbient);
    RenderState(self, 0x8b, 0xffaaaaaa);
    RenderState(self, 0x89, 1);
    Class_005f04b8* renderer = self->renderer;
    if (renderer->device_008->LightEnable(0, 1) >= 0)
        renderer->lightEnabled_534[0] = 1;
    RenderState(self, 0x1b, 0);
    RenderState(self, 0x0e, 1);
    RenderState(self, 0x07, 1);
    RenderState(self, 0x17, 4);
    RenderState(self, 0x2f, 0);
    RenderState(self, 0x1d, 0);
    RenderState(self, 0x80, 0);
    RenderState(self, 0x2f, 0);
    StageState(self, 0, 0x0b, 0);
    RenderState(self, 0x8d, 0);
    StageState(self, 0, 2, 0);
    StageState(self, 0, 1, 4);
    StageState(self, 0, 3, 2);
    StageState(self, 0, 5, 0);
    StageState(self, 0, 4, 3);
    StageState(self, 0, 6, 2);
    SetTexture(self->renderer, 1, 0);
    StageState(self, 1, 0x0b, 1);
    StageState(self, 1, 1, 1);
    StageState(self, 1, 4, 1);
    RenderState(self, 0x30, 1);
    RenderState(self, 0x1c, 1);
    RenderState(self, 0x17, 4);
    StageState(self, 0, 0x18, 0);
    StageState(self, 0, 0x0b, 0);
    StageState(self, 0, 0x0d, 1);
    StageState(self, 0, 0x0e, 1);
    self->renderer->field_24a0 = 0;
    self->renderer->device_008->SetVertexShader(0x112);

    renderer = self->renderer;
    if (renderer->materialDirty_1fac < 0 || renderer->material_1fa8 != &self->material) {
        renderer->material_1fa8 = &self->material;
        renderer->materialDirty_1fac = 1;
    }

    IDirect3DVertexBuffer8* stream = self->dynamicVB->buffer;
    renderer = self->renderer;
    if (reinterpret_cast<uint32_t>(stream) != renderer->field_1fb0[0] || renderer->field_1fc0[0] != 0x20) {
        renderer->field_1fb0[0] = reinterpret_cast<uint32_t>(stream);
        renderer->field_1fc0[0] = 0x20;
        renderer->device_008->SetStreamSource(0, stream, 0x20);
    }

    renderer = self->renderer;
    Matrix_004f8590 identity = {{1.0f, 0, 0, 0, 0, 1.0f, 0, 0, 0, 0, 1.0f, 0, 0, 0, 0, 1.0f}};
    *reinterpret_cast<Matrix_004f8590*>(&renderer->pad_1fd8[0x2018 - 0x1fd8]) = identity;   // cached world matrix
    renderer->device_008->SetTransform(0x100, reinterpret_cast<const D3DMATRIX*>(&identity));

    int figure = 0;
    for (int crew = 0; crew < self->crewCount; crew++) {
        if (self->crewActive[crew] == 0) {
            figure += self->figuresPerCrew[crew];
            continue;
        }

        if (self->crewVisible[crew] != 0) {
            switch (self->crewModel[crew]) {
            case 0:
                SetTexture(self->renderer, 0,
                           g_bCrewSys_TeamPitCrewMode != 0 ? self->textures[crew] : self->textures[crew / 2]);
                detail = self->crewNear[crew] == 0;
                break;
            case 1:
                SetTexture(self->renderer, 0, self->textures[11]);
                detail = self->crewNear[crew] != 0 ? 2 : 3;
                break;
            case 2:
                SetTexture(self->renderer, 0, self->textures[12]);
                SetTexture(self->renderer, 0, self->textures[11]);
                detail = self->crewNear[crew] != 0 ? 2 : 3;
                break;
            default:
                detail = 3;
                GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x006666e8));
                break;
            }
        }

        for (int n = 0; n < self->figuresPerCrew[crew]; n++, figure++) {
            if (self->crewVisible[crew] != 0 && self->figureActive[figure] != 0 && self->figureVisible[figure] != 0) {
                Vertex_004f8590* vertices = LockVertices(self->dynamicVB, self->meshes[detail].vertexCount);

                Matrix_004f8590 world;
                if (self->matrixIsWorld[figure] == 0) {
                    ComputeWorld(&world, self->figureMatrices[figure].m, DAT_00aa1ae8[crew].m,
                                 DAT_00aa0820 + crew * 3, self->figures[figure].height);
                } else {
                    world = self->figureMatrices[figure];
                }

                for (int k = 0; k < self->meshes[detail].boneCount; k++) {
                    float bone[16];
                    ComputeBone(bone, &self->figures[figure].pose[k]);
                    TransformBone(self->boneMatrices[k].m, bone, world.m);
                }

                if (self->matrixIsWorld[figure] == 0) {
                    self->figureMatrices[figure] = world;
                    self->matrixIsWorld[figure] = 1;
                }

                gp4::thiscall_<0x004f6a10, int>(self, DAT_00a9f560, DAT_00aa0828, self->figureMatrices[figure],
                                                detail, figure);

                for (int v = 0; v < self->meshes[detail].vertexCount; v++) {
                    Vertex_004f8590* out = &vertices[v];
                    out->position[0] = DAT_00a9f560[v * 3];
                    out->position[1] = DAT_00a9f564[v * 3];
                    out->position[2] = DAT_00a9f568[v * 3];
                    out->normal[0] = DAT_00aa0828[v * 3];
                    out->normal[1] = DAT_00aa082c[v * 3];
                    out->normal[2] = DAT_00aa0830[v * 3];
                    out->uv[0] = self->meshes[detail].sourceVertices[v].uv[0];
                    out->uv[1] = self->meshes[detail].sourceVertices[v].uv[1];
                }

                DynamicVB_004f8590* vb = self->dynamicVB;
                vb->buffer->Unlock();
                vb->lockCount--;

                IDirect3DIndexBuffer8* indices = self->meshes[detail].indices;
                const uint32_t firstVertex = self->dynamicVB->lockStart;
                renderer = self->renderer;
                if (renderer->field_1fd0 != reinterpret_cast<uint32_t>(indices) || firstVertex != renderer->field_1fd4) {
                    renderer->field_1fd0 = reinterpret_cast<uint32_t>(indices);
                    renderer->field_1fd4 = firstVertex;
                    renderer->device_008->SetIndices(indices, firstVertex);
                }

                const Mesh_004f8590* mesh = &self->meshes[detail];
                const int primitiveCount = mesh->primitiveCount;
                const int vertexCount = mesh->vertexCount;
                renderer = self->renderer;
                gp4::thiscall_<0x0044d440, int>(renderer);
                // 4 = D3DPT_TRIANGLELIST
                if (renderer->device_008->DrawIndexedPrimitive(4, 0, vertexCount, 0, primitiveCount) != 0)
                    return static_cast<int>(0x80004005);
            }

            const AnimScript_004f8590* script = self->animStates[figure].script;
            if (script == 0)
                continue;
            const AnimStep_004f8590* steps = script->steps;
            if (steps->kind == 13)
                continue;
            const Figure_004f8590* actor = &self->figures[figure];
            const int step = actor->animStep;
            self->currentStep = step;
            switch (actor->animKind) {
            case 1:
                gp4::thiscall_<0x004ec990, void>(self->equipment, steps[step].targets[actor->targetIndex] + 1000,
                                                 figure, crew,
                                                 self->figureVisible[figure] & self->crewVisible[crew]);
                break;
            case 2:
                gp4::thiscall_<0x004ec4e0, void>(self->equipment, steps[step], figure, crew, 1,
                                                 self->figureVisible[figure] & self->crewVisible[crew]);
                break;
            case 3:
                gp4::thiscall_<0x004eb8a0, void>(self->equipment, steps[step], figure, crew, 1,
                                                 self->figureVisible[figure] & self->crewVisible[crew]);
                break;
            case 5:
                gp4::thiscall_<0x004ecca0, void>(self->equipment, steps[step], figure, crew,
                                                 self->figureVisible[figure] & self->crewVisible[crew]);
                break;
            case 6:
                gp4::thiscall_<0x004ec0e0, void>(self->equipment, steps[step], figure, crew, 1,
                                                 self->figureVisible[figure] & self->crewVisible[crew]);
                break;
            }
        }
    }

    RenderState(self, 0x8b, savedAmbient);
    gp4::thiscall_<0x005ae990, void>(self);
    gp4::thiscall_<0x004ed680, int>(self->equipment);
    gp4::thiscall_<0x004ef790, int>(self->equipment);
    gp4::thiscall_<0x004ee7b0, int>(self->equipment);
    return 0;
}
GP4_IMPL(0x004f8590, FUN_004f8590,
         "thiscall(ptr[0x660]:{"
         "0x14:ptr[0x10]:i32[0..2], "
         "0x20:ptr[0x10]:i32{=0,1,2,0,3}, "
         "0x28:ptr[0x10]:u8{=0,0,1}, "
         "0x30:i32[0..3], "
         "0xe8:ptr[0x2ba0]:layout=renderqueue_005f04b8, "
         "0x188:ptr[0x1d0]:{0*4/0x74:i32{=1,2,2,0}, 4*4/0x74:i32[0..3], 8*4/0x74:u32[0..100], "
         "0x24*4/0x74:ptr[0x40]:f32, 0x40*4/0x74:i32{=0,1}, 0x44*4/0x74:ptr[0x10]:i32[0..3], "
         "0x48*4/0x74:ptr[0x20]:f32, 0x4c*4/0x74:ptr[0x20]:f32, "
         "0x50*4/0x74:ptr[0x10]:{0*3/4:ptr[0x20]:f32}, 0x54*4/0x74:ptr[0x10]:{0*3/4:ptr[0x20]:f32}, "
         "0x58*4/0x74:ptr[0x10]:{0*3/4:ptr[0x10]:f32}, 0x5c*4/0x74:ptr[0x10]:{0*3/4:ptr[0x10]:i32[0..1]}, "
         "0x60*4/0x74:ptr[0x10]:i32[0..2], 0x68*4/0x74:nptr[16]:com=IDirect3DIndexBuffer8}, "
         "0x198:ptr[0x8a10]:{4:i32[2..12], 0xc:u32{=0,1}, "
         "0x18:ptr[0x40]:{0*16/4:u32{=0,1,2,3,0,1,2,3,0xffffffff}}, 0x1c:u32{=0,1}, "
         "0x20:ptr[0x2ba0]:{8:ptr[16]:com=IDirect3DDevice8, 0x574*256/1:u8{=0xff}, 0x1378*256/4:u32{=0xffffffff}, "
         "0x1f7c:u32{=0,5,6}, 0x1f80:u32{=0,1}, 0x1f9c:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, 0x1fac:u8{=0,0x80}, "
         "0x1fb0:u32{=0,7}, 0x1fc0:u32{=0,0x20}, 0x1fd0:u32{=0,9}, 0x1fd4:u32{=0,1}}, "
         "0x28:ptr[0x20]:u32{=0,5,6}, "
         "0x34:ptr[0x200]:{0x24*8/40:ptr[0x80]:f32{=0.0,1.0,-1.0,0.5,3.0}}, "
         "0x38:ptr[0x200]:{0x24*8/40:ptr[0x80]:f32{=0.0,1.0,-1.0,0.5,3.0}}, "
         "0x3c:ptr[0x180]:{4*4/96:u32{=0,1,6,10,11,12}, 8*4/96:u32{=8,9}, 0xc*4/96:ptr[0x80]:i32[1..200], "
         "0x10*4/96:ptr[0x200]:f32{=0.0,1.0,-1.0,0.5,0.3}, 0x14*16/4:f32{=0.0,1.0,-1.0,0.5}, "
         "0x74*16/4:f32{=0.0,1.0,-1.0,0.5}, 0xd4*16/4:f32{=0.0,1.0,-1.0,0.5}, 0x134*16/4:f32{=0.0,1.0,-1.0,0.5}}, "
         "0x40:ptr[0x10]:u8{=0,1,2,3,4}, "
         "0x44:ptr[0x500]:{8*8/160:f32{=0.0,0.25,0.5,1.0}, 0x14*8/160:i32[0..2], 0x1c*8/160:i32[1..3], "
         "0x58*8/160:f32, 0x5c*8/160:f32, 0x60*8/160:f32{=1.0,0.5,-0.7}, 0x64*8/160:f32{=1.0,0.5,-0.7}, "
         "0x68*8/160:f32{=1.0,-2.0,0.5}, 0x6c*8/160:f32{=1.0,3.0}, 0x70*8/160:f32{=-1.0,0.5,2.0}, 0x78*8/160:f32, "
         "0x80*8/160:f32{=0.0,1.0,0.5}, 0x84*8/160:f32{=0.0,1.0,0.5}, 0x88*8/160:f32{=0.0,1.0,-0.5}, "
         "0x8c*8/160:f32{=1.0,0.5}, 0x90*8/160:ptr[0x80]:f32}, "
         "0x26b1*350/72:u8{=0,0,0,1}, "
         "0x8968:ptr[0x40]:{0*13/4:u32[0..100], 0x18:u32[0..3], 0x2c:u32[4..8]}, "
         "0x896c:ptr[0x40]:u32[0..100], "
         "0x8970:ptr[0x40]:{0x18:u32{=0}, 0x2c:u32[0..4]}, "
         "0x89c8:ptr[0x40]:{0x18:ptr[0x100]:f32, 0x2c:ptr[0x200]:f32{=0.0,1.0,-1.0,0.5,3.0}}, "
         "0x89d0:ptr[0x40]:u32{=0,1}, 0x89d4:ptr[0x40]:u32[0..100], 0x89e0:u32{=0,7}, 0x89e4:u32{=0,9}, "
         "0x89e8:ptr[0x28]:{4:ptr[16]:com=IDirect3DVertexBuffer8, 0x14:u32{=0x10000}, 0x18:u32{=0}, "
         "0x1c:u32{=0,0x10000}, 0x24:u32}, "
         "0x89ec:nptr[16]:com=IDirect3DIndexBuffer8, "
         "0x89f0:ptr[0x28]:{4:ptr[16]:com=IDirect3DVertexBuffer8, 0x14:u32{=0x672}, 0x18:u32{=0}, "
         "0x1c:u32{=0,0x672}, 0x24:u32}, "
         "0x89f4:u32[0..3], 0x89f8:ptr[0x200]:i16[0..29]}, "
         "0x19c*17/4:f32, "
         "0x1e8:ptr[0x40]:{0*13/4:nptr[16]:com=IDirect3DTexture8}, "
         "0x1ec:ptr[0x100]:f32, "
         "0x1fc:ptr[8]:u8{=0,1,1,1}, 0x200:ptr[8]:u8{=0,1,1,3}, 0x204:ptr[8]:u8{=0,1}, "
         "0x20c:ptr[0x10]:u8{=0,1,1,1}, 0x210:ptr[0x200]:f32, 0x214:ptr[0x10]:u8{=0,1,1,2,3}, "
         "0x218:ptr[0x500]:{0x24*8/160:i32{=2,3,5,6,2,3,5,6,0,4,7}, 0x24*3/480:i32{=1,1,1,0,4,7}, "
         "0x28*8/160:i32{=0,1}, 0x3c*8/160:i32{=0,1}, 0x78*8/160:f32, 0x90*8/160:ptr[0x60]:f32}, "
         "0x62c:ptr[0x28]:{4:ptr[16]:com=IDirect3DVertexBuffer8, 0x14:u32{=2}, 0x18:u32{=0x10}, "
         "0x1c:u32{=0,0,1,3}, 0x20:u32, 0x24:i32[0..3]}, "
         "0x650:ptr[0x100]:{"
         "0x1c*8/0x20:nptr[8]:{4:ptr[0xa0]:{0:i32{=0xd,1,2,3,4}, 0x1c*2/0x50:ptr[8]:i32{=0,1,2,3,1000,1001}, "
         "0x20*2/0x50:f32, 0x24*2/0x50:f32, 0x30*2/0x50:f32{=0.0,1.0,-1.0,0.5}, 0x34*2/0x50:f32{=0.0,1.0,-1.0,0.25}, "
         "0x4c*2/0x50:ptr[0x20]:f32}}, "
         "0x1c*3/0x60:nptr[8]:{4:ptr[0xa0]:{0:i32{=0xd,1,2,3,4}, 0x1c*2/0x50:ptr[8]:i32{=0,1,2}}}}"
         "}) -> i32; gfields={"
         "0x00aa1ae8:ptr[0x100]:f32, 0x00aa0820:ptr[0x40]:f32, "
         "0x00aa1b54:u8{=0,1}, 0x00aa1b20:u32[0..4], 0x00aa1b28:u32{=1,2}, 0x00aa1b30:u32{=0x20}, "
         "0x00a539bc:ptr[0x218]:{0x18:ptr[0x20]:u32{=0}, 0x34:u32{=1,2,3}, 0x38:u32{=1,2}, "
         "0x20c:ptr[0x40]:u8{=0,1,1}, 0x214:ptr[0x40]:u8{=0,1,1}, 0x210:ptr[0xc40]:f32}, "
         "0x00a539c0:ptr[0x80]:{0x44:ptr[0x500]:{0x28*8/0x88:u32[0..21]}, 0x48:ptr[0x1000]:f32{=0.0,1.0,-1.0,0.5,3.0}}, "
         "0x00a96a88:i32[0..100], 0x00a9eb6c:f32{=0.0,0.25}, 0x00a9eb74:f32{=0.0,0.25}, 0x00a94f79*4/60:u8{=0,1,2,3}, "
         "0x00a97c30*4/0x54c:u8{=0,0,1}, 0x00a97c34*4/0x54c:u32{=0,1,2,3}, "
         "0x00a97c38*168/4:f32{=0.0,0.0,0.01,1.0,-2.5}, 0x00a98184*168/4:f32{=0.0,0.0,0.01,1.0,-2.5}, "
         "0x00a96b40*33/4:f32, 0x00a96bc4*11/1:u8{=0,1}, 0x00a96bd0*30/4:f32, 0x00a97bd0*11/1:u8{=0,1,2,3}, "
         "0x00a97bdc*11/1:u8{=0,0,1}, 0x00a97bf0*4/1:u8{=0,1}, 0x00a97bfc:u32[0..3], "
         "0x00a4dc28:ptr[0x2100]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "0x006644b4*4/4:u32{=0x19}, 0x006644c4:u32{=0x19}, 0x006644c8:u32{=0x19}, 0x00664480*17/1:u8{=1}, "
         "0x007ad894:u32[0..16], "
         "0x00a51fd8*22/4:ptr[0x5200]:{0xd4:u32{=0}, 0x168*25/0x2a0:u32{=0x19}, 0x16c*25/0x2a0:u32{=0x19}, "
         "0x170*25/0x2a0:u32{=0x19}, 0x4320:u32{=0xffffffff}}"
         "}; comfail=off:IDirect3DVertexBuffer8::Lock")
