#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#pragma pack(push, 1)
struct Matrix_004f7450 { float m[4][4]; };

struct Vertex_004f7450 {
    float position[3];
    uint32_t attributes[5];             // normal and texture coordinates, copied unchanged
};

struct SkinMesh_004f7450 {
    uint32_t vertexCount;               // 0x00
    int boneCount;                      // 0x04
    uint32_t primCount;                 // 0x08
    uint8_t Unknown0c[0x18];
    Vertex_004f7450* sourceVertices;    // 0x24
    uint8_t Unknown28[0x40];
    IDirect3DIndexBuffer8* indices;     // 0x68
    uint8_t Unknown6c[8];
};

struct BonePose_004f7450 {
    float rotation[4];                  // 0x00, quaternion
    float position[3];                  // 0x10
};

struct Figure_004f7450 {                // one animated figure
    uint8_t Unknown00[0x24];
    int animKind;                       // 0x24
    int animStep;                       // 0x28
    uint8_t Unknown2c[0x10];
    int targetIndex;                    // 0x3c
    uint8_t Unknown40[0x38];
    float height;                       // 0x78
    uint8_t Unknown7c[0x14];
    BonePose_004f7450* bonePoses;       // 0x90
    uint8_t Unknown94[0xc];
};

struct AnimStep_004f7450 {              // passed to the equipment animators by value
    int kind;                           // 0x00
    uint8_t Unknown04[0x18];
    int* targets;                       // 0x1c
    uint8_t Unknown20[0x30];
};

struct AnimScript_004f7450 {
    uint8_t Unknown00[4];
    AnimStep_004f7450* steps;           // 0x04
};

struct FigureState_004f7450 {
    uint8_t Unknown00[0x1c];
    AnimScript_004f7450* script;        // 0x1c
};

struct DynamicVB_004f7450 {             // vertex ring; counts are in vertices
    uint8_t Unknown00[4];
    IDirect3DVertexBuffer8* buffer;     // 0x04
    uint8_t Unknown08[0xc];
    uint32_t capacity;                  // 0x14
    uint32_t vertexSize;                // 0x18
    uint32_t cursor;                    // 0x1c
    uint32_t lockStart;                 // 0x20
    int lockCount;                      // 0x24
};

struct CrewRenderer_004f7450 {
    uint8_t Unknown000[0x14];
    int* figureCounts;                  // 0x14, per crew
    uint8_t Unknown018[8];
    int* modelKinds;                    // 0x20, per crew
    uint8_t Unknown024[4];
    uint8_t* matrixReady;               // 0x28, per figure
    uint8_t Unknown02c[4];
    int crewCount;                      // 0x30
    uint8_t Unknown034[0x28];
    D3DLIGHT8 light;                    // 0x5c
    uint8_t Unknown0c4[0x24];
    Class_005f04b8* renderer;           // 0xe8
    uint8_t Unknown0ec[0x9c];
    SkinMesh_004f7450* meshes;          // 0x188
    uint8_t Unknown18c[0xc];
    void* equipment;                    // 0x198
    D3DMATERIAL8 material;              // 0x19c
    uint8_t Unknown1e0[8];
    IDirect3DBaseTexture8** textures;   // 0x1e8
    Matrix_004f7450* boneMatrices;      // 0x1ec
    uint8_t Unknown1f0[0xc];
    uint8_t* crewActive;                // 0x1fc, per crew
    uint8_t* crewVisible;               // 0x200, per crew
    uint8_t* crewNear;                  // 0x204, per crew
    uint8_t Unknown208[4];
    uint8_t* figureVisible;             // 0x20c, per figure
    Matrix_004f7450* figureMatrices;    // 0x210
    uint8_t* figureEnabled;             // 0x214, per figure
    Figure_004f7450* figures;           // 0x218
    int currentStep;                    // 0x21c
    uint8_t Unknown220[0x40c];
    DynamicVB_004f7450* dynamicVB;      // 0x62c
    uint8_t Unknown630[0x20];
    FigureState_004f7450* figureStates; // 0x650
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_00aa0820 GP4_GLOBAL(uint8_t*, 0x00aa0820)
#define DAT_00aa1ae8 GP4_GLOBAL(Matrix_004f7450*, 0x00aa1ae8)
#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)

typedef CrewRenderer_004f7450 Self;

static inline void RenderState(Self* self, int state, uint32_t value) {
    gp4::thiscall_<0x0044d290, int>(self->renderer, state, value);
}

static inline void StageState(Self* self, int stage, int type, int value) {
    gp4::thiscall_<0x0044d310, int>(self->renderer, stage, type, value);
}

static inline void SetTexture(Class_005f04b8* cache, int stage, IDirect3DBaseTexture8* texture) {
    if (cache->textureFlags_1f9c[stage] < 0 || cache->stageTexture_1f7c[stage] != texture) {
        cache->stageTexture_1f7c[stage] = texture;
        cache->textureFlags_1f9c[stage] = 1;
        cache->texturesDirty_1fa4 = 1;
    }
}

static inline void SetLight0(Class_005f04b8* cache, const D3DLIGHT8* light) {
    if (cache->device_008->SetLight(0, light) >= 0) {
        cache->lightCached_20d8 = 1;
        cache->light0_20e0 = *light;
    }
}

#define E(v) gp4::x87::ext_f32(v)

// Reserves `count` vertices of the ring, wrapping (and discarding) when they do not fit.
static inline Vertex_004f7450* LockVertices(DynamicVB_004f7450* vb, uint32_t count) {
    void* data = 0;
    if (vb->cursor + count > vb->capacity) {
        if (vb->buffer->Lock(0, vb->vertexSize * count, (uint8_t**)&data, 0x2800) != 0)
            data = 0;
        vb->lockStart = 0;
        vb->cursor = count;
    } else {
        if (vb->buffer->Lock(vb->cursor * vb->vertexSize, count * vb->vertexSize, (uint8_t**)&data, 0x1800) != 0)
            data = 0;
        vb->lockStart = vb->cursor;
        vb->cursor += count;
    }
    vb->lockCount++;
    return (Vertex_004f7450*)data;
}

// The figure's matrix times its crew's, moved by the crew's offset; the height is the figure's own.
static void BuildFigureMatrix(Matrix_004f7450* out, const Matrix_004f7450* figure, const Matrix_004f7450* crew,
                              const float* offset, float height) {
    using namespace gp4::x87;
    const float(*a)[4] = figure->m;
    const float(*b)[4] = crew->m;
    out->m[0][0] = narrow_f32((E(a[0][0]) * E(b[0][0]) + E(a[0][2]) * E(b[2][0])) + E(b[1][0]) * E(a[0][1]));
    out->m[1][0] = narrow_f32((E(a[1][1]) * E(b[1][0]) + E(a[1][0]) * E(b[0][0])) + E(a[1][2]) * E(b[2][0]));
    out->m[2][0] = narrow_f32((E(a[2][2]) * E(b[2][0]) + E(b[0][0]) * E(a[2][0])) + E(a[2][1]) * E(b[1][0]));
    Ext x = ((E(a[3][0]) * E(b[0][0]) + E(a[3][2]) * E(b[2][0])) + E(a[3][1]) * E(b[1][0])) + E(b[3][0]);
    out->m[0][1] = narrow_f32((E(b[2][1]) * E(a[0][2]) + E(b[0][1]) * E(a[0][0])) + E(a[0][1]) * E(b[1][1]));
    out->m[1][1] = narrow_f32((E(b[2][1]) * E(a[1][2]) + E(a[1][0]) * E(b[0][1])) + E(a[1][1]) * E(b[1][1]));
    out->m[2][1] = narrow_f32((E(a[2][1]) * E(b[1][1]) + E(b[0][1]) * E(a[2][0])) + E(b[2][1]) * E(a[2][2]));
    out->m[0][2] = narrow_f32((E(b[0][2]) * E(a[0][0]) + E(a[0][2]) * E(b[2][2])) + E(b[1][2]) * E(a[0][1]));
    out->m[1][2] = narrow_f32((E(a[1][1]) * E(b[1][2]) + E(a[1][0]) * E(b[0][2])) + E(a[1][2]) * E(b[2][2]));
    out->m[2][2] = narrow_f32((E(b[0][2]) * E(a[2][0]) + E(a[2][2]) * E(b[2][2])) + E(a[2][1]) * E(b[1][2]));
    Ext z = ((E(a[3][2]) * E(b[2][2]) + E(a[3][1]) * E(b[1][2])) + E(b[0][2]) * E(a[3][0])) + E(b[3][2]);
    out->m[3][0] = narrow_f32(x + E(offset[0]));
    out->m[3][1] = height;
    out->m[3][2] = narrow_f32(z + E(offset[2]));
    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
    out->m[3][3] = 1.0f;
}

// A bone's pose (rotation and position) in the model's own scale and axes.
static void BuildBonePose(Matrix_004f7450* out, const BonePose_004f7450* pose) {
    using namespace gp4::x87;
    float t[3];
    float r[4][4];
    t[0] = pose->position[0];
    t[1] = pose->position[1];
    t[2] = pose->position[2];
    gp4::stdcall_<0x0055d0b3, int>(&r[0][0], pose);

    Ext scale = E(DAT_005f0420);
    Ext z0 = E(r[0][2]) * scale;
    Ext y0 = E(r[0][1]) * scale;
    out->m[0][0] = narrow_f32((E(r[0][0]) + y0) + z0);
    Ext z1 = E(r[1][2]) * scale;
    float y1 = narrow_f32(E(r[1][1]) * scale);
    out->m[1][0] = narrow_f32((E(r[1][0]) + E(y1)) + z1);
    Ext z2 = E(r[2][2]) * scale;
    float y2 = narrow_f32(E(r[2][1]) * scale);
    out->m[2][0] = narrow_f32((E(r[2][0]) + E(y2)) + z2);
    float z3 = narrow_f32(E(r[3][2]) * scale);
    float y3 = narrow_f32(E(r[3][1]) * scale);
    out->m[3][0] = narrow_f32(((E(r[3][0]) + E(t[0])) + E(y3)) + E(z3));
    float x0 = narrow_f32(E(r[0][0]) * scale);
    out->m[0][1] = narrow_f32((E(r[0][1]) + E(x0)) + z0);
    float x1 = narrow_f32(E(r[1][0]) * scale);
    out->m[1][1] = narrow_f32((E(r[1][1]) + E(x1)) + z1);
    float x2 = narrow_f32(E(r[2][0]) * scale);
    out->m[2][1] = narrow_f32((E(r[2][1]) + E(x2)) + z2);
    float x3 = narrow_f32(E(r[3][0]) * scale);
    out->m[3][1] = narrow_f32(((E(r[3][1]) + E(t[1])) + E(x3)) + E(z3));
    out->m[0][2] = narrow_f32((E(r[0][2]) + E(x0)) + y0);
    out->m[1][2] = narrow_f32((E(r[1][2]) + E(x1)) + E(y1));
    out->m[2][2] = narrow_f32((E(r[2][2]) + E(x2)) + E(y2));
    out->m[3][2] = narrow_f32(((E(r[3][2]) + E(t[2])) + E(x3)) + E(y3));
    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
    out->m[3][3] = 1.0f;
}

// out = bone * world for affine matrices.
static void BuildBoneMatrix(Matrix_004f7450* out, const Matrix_004f7450* bone, const Matrix_004f7450* world) {
    using namespace gp4::x87;
    const float(*b)[4] = bone->m;
    const float(*w)[4] = world->m;
    out->m[0][0] = narrow_f32((E(w[1][0]) * E(b[0][1]) + E(w[2][0]) * E(b[0][2])) + E(w[0][0]) * E(b[0][0]));
    out->m[1][0] = narrow_f32((E(w[1][0]) * E(b[1][1]) + E(b[1][0]) * E(w[0][0])) + E(w[2][0]) * E(b[1][2]));
    out->m[2][0] = narrow_f32((E(w[2][0]) * E(b[2][2]) + E(b[2][0]) * E(w[0][0])) + E(w[1][0]) * E(b[2][1]));
    out->m[3][0] = narrow_f32(((E(b[3][0]) * E(w[0][0]) + E(w[1][0]) * E(b[3][1])) + E(w[2][0]) * E(b[3][2])) + E(w[3][0]));
    out->m[0][1] = narrow_f32((E(w[0][1]) * E(b[0][0]) + E(w[1][1]) * E(b[0][1])) + E(w[2][1]) * E(b[0][2]));
    out->m[1][1] = narrow_f32((E(w[1][1]) * E(b[1][1]) + E(w[2][1]) * E(b[1][2])) + E(w[0][1]) * E(b[1][0]));
    out->m[2][1] = narrow_f32((E(w[2][1]) * E(b[2][2]) + E(w[1][1]) * E(b[2][1])) + E(w[0][1]) * E(b[2][0]));
    out->m[3][1] = narrow_f32(((E(w[1][1]) * E(b[3][1]) + E(w[2][1]) * E(b[3][2])) + E(w[0][1]) * E(b[3][0])) + E(w[3][1]));
    out->m[0][2] = narrow_f32((E(w[0][2]) * E(b[0][0]) + E(w[1][2]) * E(b[0][1])) + E(w[2][2]) * E(b[0][2]));
    out->m[1][2] = narrow_f32((E(w[1][2]) * E(b[1][1]) + E(w[0][2]) * E(b[1][0])) + E(w[2][2]) * E(b[1][2]));
    out->m[2][2] = narrow_f32((E(w[2][2]) * E(b[2][2]) + E(w[0][2]) * E(b[2][0])) + E(w[1][2]) * E(b[2][1]));
    out->m[3][2] = narrow_f32(((E(w[0][2]) * E(b[3][0]) + E(w[1][2]) * E(b[3][1])) + E(w[2][2]) * E(b[3][2])) + E(w[3][2]));
    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
    out->m[3][3] = 1.0f;
}

// Draws the pit crews' figures: poses each visible figure's bones, skins its mesh on the CPU into
// the dynamic vertex buffer and draws it, starts the equipment animation its current step asks for,
// then draws the equipment. The ambient colour and light 0 are replaced meanwhile and put back.
// FUNCTION: GP4 0x004f7450
int __fastcall FUN_004f7450(CrewRenderer_004f7450* self, void* /*edx*/)
{
    int meshIndex = 0;
    uint32_t savedAmbient;
    D3DLIGHT8 savedLight;

    gp4::thiscall_<0x0044d3b0, int>(self->renderer, 0x8b, &savedAmbient);
    RenderState(self, 0x8b, 0xffaaaaaa);
    if (self->renderer->lightCached_20d8 != 0)
        savedLight = self->renderer->light0_20e0;
    SetLight0(self->renderer, &self->light);
    RenderState(self, 0x89, 1);
    Class_005f04b8* cache = self->renderer;
    if (cache->device_008->LightEnable(0, 1) >= 0)
        cache->lightEnabled_534[0] = 1;
    RenderState(self, 0x1b, 0);
    RenderState(self, 0xe, 1);
    RenderState(self, 7, 1);
    RenderState(self, 0x17, 4);
    RenderState(self, 0x2f, 0);
    RenderState(self, 0x1d, 0);
    RenderState(self, 0x80, 0);
    StageState(self, 0, 0xb, 0);
    RenderState(self, 0x8d, 0);
    StageState(self, 0, 2, 0);
    StageState(self, 0, 1, 4);
    StageState(self, 0, 3, 2);
    StageState(self, 0, 5, 0);
    StageState(self, 0, 4, 3);
    StageState(self, 0, 6, 2);
    SetTexture(self->renderer, 1, 0);
    StageState(self, 1, 0xb, 1);
    StageState(self, 1, 1, 1);
    StageState(self, 1, 4, 1);
    RenderState(self, 0x30, 1);
    RenderState(self, 0x1c, 1);
    RenderState(self, 0x17, 4);
    StageState(self, 0, 0x18, 0);
    StageState(self, 0, 0xb, 0);
    StageState(self, 0, 0xd, 1);
    StageState(self, 0, 0xe, 1);
    self->renderer->field_24a0 = 0;
    self->renderer->device_008->SetVertexShader(0x112);

    cache = self->renderer;
    if (cache->materialDirty_1fac < 0 || cache->material_1fa8 != &self->material) {
        cache->material_1fa8 = &self->material;
        cache->materialDirty_1fac = 1;
    }

    D3DMATRIX identity = {};
    identity.m[0][0] = 1.0f;
    identity.m[1][1] = 1.0f;
    identity.m[2][2] = 1.0f;
    identity.m[3][3] = 1.0f;
    cache = self->renderer;
    *reinterpret_cast<D3DMATRIX*>(cache->pad_1fd8 + 0x40) = identity;
    cache->device_008->SetTransform(0x100, &identity);

    IDirect3DVertexBuffer8* buffer = self->dynamicVB->buffer;
    cache = self->renderer;
    if (reinterpret_cast<uint32_t>(buffer) != cache->field_1fb0[0] || cache->field_1fc0[0] != 0x20) {
        cache->field_1fb0[0] = reinterpret_cast<uint32_t>(buffer);
        cache->field_1fc0[0] = 0x20;
        cache->device_008->SetStreamSource(0, buffer, 0x20);
    }

    int figure = 0;
    for (int crew = 0; crew < self->crewCount; crew++) {
        if (self->crewActive[crew] == 0) {
            figure += self->figureCounts[crew];
            continue;
        }
        if (self->crewVisible[crew] != 0) {
            switch (self->modelKinds[crew]) {
            case 0:
                SetTexture(self->renderer, 0,
                           g_bCrewSys_TeamPitCrewMode ? self->textures[crew] : self->textures[crew / 2]);
                meshIndex = self->crewNear[crew] == 0;
                break;
            case 1:
                SetTexture(self->renderer, 0, self->textures[11]);
                meshIndex = self->crewNear[crew] != 0 ? 2 : 3;
                break;
            case 2:
                SetTexture(self->renderer, 0, self->textures[12]);
                meshIndex = self->crewNear[crew] != 0 ? 2 : 3;
                break;
            default:
                meshIndex = 3;
                GP4_IAT(OutputDebugStringA_t, 0x005f0290)("Invalid model index in RenderDynamicVB().\n");
                break;
            }
        }

        for (int n = 0; n < self->figureCounts[crew]; n++, figure++) {
            if (self->crewVisible[crew] != 0 && self->figureVisible[figure] != 0 && self->figureEnabled[figure] != 0) {
                Vertex_004f7450* vertices = LockVertices(self->dynamicVB, self->meshes[meshIndex].vertexCount);

                Matrix_004f7450 world;
                if (self->matrixReady[figure] == 0) {
                    BuildFigureMatrix(&world, &self->figureMatrices[figure], &DAT_00aa1ae8[crew],
                                      reinterpret_cast<const float*>(DAT_00aa0820 + crew * 12),
                                      self->figures[figure].height);
                } else {
                    world = self->figureMatrices[figure];
                }

                for (int bone = 0; bone < self->meshes[meshIndex].boneCount; bone++) {
                    Matrix_004f7450 pose;
                    BuildBonePose(&pose, &self->figures[figure].bonePoses[bone]);
                    BuildBoneMatrix(&self->boneMatrices[bone], &pose, &world);
                }

                if (self->matrixReady[figure] == 0) {
                    self->figureMatrices[figure] = world;
                    self->matrixReady[figure] = 1;
                }

                float* positions = GP4_ARRAY(float, 0x00a9f560);
                gp4::thiscall_<0x004f6810, int>(self, positions, self->figureMatrices[figure], meshIndex, figure);
                for (int v = 0; v < (int)self->meshes[meshIndex].vertexCount; v++) {
                    vertices[v].position[0] = positions[v * 3];
                    vertices[v].position[1] = positions[v * 3 + 1];
                    vertices[v].position[2] = positions[v * 3 + 2];
                    for (int k = 0; k < 5; k++)
                        vertices[v].attributes[k] = self->meshes[meshIndex].sourceVertices[v].attributes[k];
                }

                DynamicVB_004f7450* vb = self->dynamicVB;
                vb->buffer->Unlock();
                vb->lockCount--;

                IDirect3DIndexBuffer8* indices = self->meshes[meshIndex].indices;
                uint32_t baseVertex = self->dynamicVB->lockStart;
                cache = self->renderer;
                if (cache->field_1fd0 != reinterpret_cast<uint32_t>(indices) || baseVertex != cache->field_1fd4) {
                    cache->field_1fd0 = reinterpret_cast<uint32_t>(indices);
                    cache->field_1fd4 = baseVertex;
                    cache->device_008->SetIndices(indices, baseVertex);
                }

                cache = self->renderer;
                uint32_t primCount = self->meshes[meshIndex].primCount;
                uint32_t vertexCount = self->meshes[meshIndex].vertexCount;
                gp4::thiscall_<0x0044d440, int>(cache);
                // 4 = D3DPT_TRIANGLELIST
                if (cache->device_008->DrawIndexedPrimitive(4, 0, vertexCount, 0, primCount) != 0)
                    return static_cast<int>(0x80004005);
            }

            AnimScript_004f7450* script = self->figureStates[figure].script;
            if (script == 0)
                continue;
            AnimStep_004f7450* steps = script->steps;
            if (steps[0].kind == 13)
                continue;
            const Figure_004f7450* actor = &self->figures[figure];
            int step = actor->animStep;
            self->currentStep = step;
            int kind = actor->animKind;
            if (kind < 1 || kind > 6 || kind == 4)
                continue;
            int visible = (uint8_t)(self->figureEnabled[figure] & self->crewVisible[crew]);
            switch (kind) {
            case 1:
                gp4::thiscall_<0x004ec990, void>(self->equipment, steps[step].targets[actor->targetIndex] + 1000,
                                                 figure, crew, visible);
                break;
            case 2:
                gp4::thiscall_<0x004ec4e0, void>(self->equipment, steps[step], figure, crew, 1, visible);
                break;
            case 3:
                gp4::thiscall_<0x004eb8a0, void>(self->equipment, steps[step], figure, crew, 1, visible);
                break;
            case 5:
                gp4::thiscall_<0x004ecca0, void>(self->equipment, steps[step], figure, crew, visible);
                break;
            case 6:
                gp4::thiscall_<0x004ec0e0, void>(self->equipment, steps[step], figure, crew, 1, visible);
                break;
            }
        }
    }

    RenderState(self, 0x8b, savedAmbient);
    SetLight0(self->renderer, &savedLight);
    gp4::thiscall_<0x005ae990, void>(self);
    gp4::thiscall_<0x004ed680, int>(self->equipment);
    gp4::thiscall_<0x004ef790, int>(self->equipment);
    gp4::thiscall_<0x004ee7b0, int>(self->equipment);
    return 0;
}
GP4_IMPL(0x004f7450, FUN_004f7450, "thiscall(ptr[0x660]:{0x14:ptr[0x10]:i32{=1,2,0,2}, 0x20:ptr[0x10]:i32{=0,0,1,2,3}, 0x28:ptr[0x10]:u8{=0,0,1}, 0x30:i32{=2,3,1,0}, 0x5c*26/4:f32, 0xe8:ptr[0x2ba0]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1,2,4}, 0x434*256/1:u8{=0,0,0x80}, 0x574*256/1:u8{=0xff}, 0x674*256/8:u32{=0,1}, 0xe74:u8{=0,1,3}, 0xe78*256/4:u32{=0,1,2,4}, 0x1278*256/1:u8{=0,0,0x80}, 0x1378*256/4:u32{=0xffffffff}, 0x1778*256/8:u32{=0,1}, 0x1f78:u8{=0,1}, 0x1f7c:u32{=0,5,6}, 0x1f80:u32{=0,5}, 0x1f9c:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8{=0,1,0x80}, 0x1fb0:nptr[16]:com=IDirect3DVertexBuffer8, 0x1fc0:u32{=0,0x20}, 0x1fd0:nptr[16]:com=IDirect3DIndexBuffer8, 0x1fd4:u32{=0,1}, 0x20d8:u8{=1}, 0x20e0*26/4:f32, 0x24a0:u32}, 0x188:ptr[0x1d0]:{0*4/0x74:u32{=1,2,0,2}, 4*4/0x74:i32{=1,2,0}, 8*4/0x74:u32[0..100], 0x24*4/0x74:ptr[0x40]:bytes, 0x40*4/0x74:i32{=0,1}, 0x44*4/0x74:ptr[0x10]:i32[0..2], 0x48*4/0x74:ptr[0x20]:f32, 0x50*4/0x74:ptr[8]:{0*2/4:ptr[0x20]:f32}, 0x58*4/0x74:ptr[8]:{0*2/4:ptr[0x10]:f32}, 0x5c*4/0x74:ptr[8]:{0*2/4:ptr[0x10]:i32[0..1]}, 0x60*4/0x74:ptr[8]:i32[0..2], 0x68*4/0x74:nptr[16]:com=IDirect3DIndexBuffer8}, 0x198:ptr[0x8a10]:{4:i32[2..12], 0xc:u32{=0,1}, 0x18:ptr[0x40]:{0*16/4:u32{=0,1,2,3,0xffffffff}}, 0x1c:u32{=0,1}, 0x20:ptr[0x2ba0]:{8:ptr[16]:com=IDirect3DDevice8, 0x574*256/1:u8{=0xff}, 0x1378*256/4:u32{=0xffffffff}, 0x1f7c:u32{=0,5,6}, 0x1f80:u32{=0,1}, 0x1f9c:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, 0x1fac:u8{=0,0x80}, 0x1fb0:u32{=0,7}, 0x1fc0:u32{=0,0x20}, 0x1fd0:u32{=0,9}, 0x1fd4:u32{=0,1}}, 0x28:ptr[0x20]:u32{=0,5,6}, 0x34:ptr[0x200]:{0x24*8/40:ptr[0x40]:f32}, 0x38:ptr[0x200]:{0x24*8/40:ptr[0x40]:f32}, 0x3c:ptr[0x180]:{0*96/4:f32, 4*4/96:u32{=0,1,6,10,11,12}, 8*4/96:u32{=8,9}, 0xc*4/96:ptr[0x100]:i32[1..20], 0x10*4/96:ptr[0x200]:f32}, 0x40:ptr[0x10]:u8{=0,1,2,3,4,0xff}, 0x44:ptr[0x500]:{0*320/4:f32, 0x14*8/160:u32[0..2], 0x1c*8/160:u32[1..3], 0x90*8/160:ptr[0x80]:f32}, 0x26b1*350/72:u8{=0,1,1}, 0x26b8*180/4:f32, 0x8968:ptr[0x40]:{0*16/4:u32[0..100], 0x18:u32[0..3], 0x2c:u32[4..8]}, 0x8970:ptr[0x40]:{0x18:u32{=0}, 0x2c:u32[0..4]}, 0x89c8:ptr[0x40]:{0x18:ptr[0x100]:f32, 0x2c:ptr[0x200]:f32}, 0x89e8:ptr[0x28]:{4:ptr[16]:com=IDirect3DVertexBuffer8, 0x14:u32{=0x10000}, 0x18:u32{=0}, 0x1c:u32{=0,0x10000}, 0x24:u32}, 0x89ec:nptr[16]:com=IDirect3DIndexBuffer8, 0x89f0:ptr[0x28]:{4:ptr[16]:com=IDirect3DVertexBuffer8, 0x14:u32{=0x672}, 0x18:u32{=0}, 0x1c:u32{=0,0x672}, 0x24:u32}, 0x89f4:ptr[0x400]:f32, 0x89f8:ptr[0x200]:i16[0..29], 0x896c:ptr[0x40]:u32[0..100], 0x89d0:ptr[0x40]:u32{=0,1}, 0x89d4:ptr[0x40]:u32[0..100], 0x89e0:u32{=0,7}, 0x89e4:u32{=0,9}}, 0x19c*17/4:f32, 0x1e8:ptr[0x40]:u32{=0,5,6,7,8}, 0x1ec:ptr[0x100]:f32, 0x1fc:ptr[8]:u8{=0,1,1,1}, 0x200:ptr[8]:u8{=0,1,1,3}, 0x204:ptr[8]:u8{=0,1}, 0x20c:ptr[0x10]:u8{=0,1,1,1}, 0x210:ptr[0x200]:f32, 0x214:ptr[0x10]:u8{=0,1,1,3}, 0x218:ptr[0x500]:{0x24*8/160:u32{=1,2,3,5,6,0,4,7}, 0x28*8/160:u32{=0,1}, 0x3c*8/160:u32{=0,1}, 0x78*8/160:f32, 0x90*8/160:ptr[0x40]:f32}, 0x62c:ptr[0x28]:{4:ptr[16]:com=IDirect3DVertexBuffer8, 0x14:u32{=2,2,1}, 0x18:u32{=0x10,8}, 0x1c:u32{=0,1,2}, 0x24:i32[0..3]}, 0x650:ptr[0x100]:{0x1c*8/0x20:nptr[8]:{4:ptr[0xa0]:{0*40/4:f32, 0:u32{=0xd,1,2,3}, 0x1c*2/0x50:ptr[8]:u32{=0,1,2,1000,1001}, 0x4c*2/0x50:ptr[0x20]:f32}}}}) -> i32; gfields={0x00aa1ae8:ptr[0xc0]:f32, 0x00aa0820:ptr[0x40]:f32, 0x00aa1b54:u8{=0,1}, 0x00aa1b20:u32[0..4], 0x00aa1b28:u32{=1,2}, 0x00aa1b30:u32{=0x20}, 0x00a539bc:ptr[0x218]:{0x18:ptr[0x20]:u32{=0}, 0x34:u32{=1,2,3}, 0x38:u32{=1,2}, 0x20c:ptr[0x40]:u8{=0,1,1}, 0x214:ptr[0x40]:u8{=0,1,1}, 0x210:ptr[0xc40]:f32}, 0x00a539c0:ptr[0x80]:{0x44:ptr[0x400]:{0x28*4/0x88:u32[0..3]},0x48:ptr[0x1000]:f32}, 0x00a96a88:i32[0..100], 0x00a9eb6c:f32{=0.0,0.25}, 0x00a9eb74:f32{=0.0,0.25}, 0x00a94f79*4/60:u8{=0,1,2,3}, 0x00a97c30*21/0x54c:u8{=0,0,0,1}, 0x00a97c34*21/0x54c:u32{=0xffffffff,0,1,2,3}, 0x00a97c38*84/4:f32, 0x00a9810c*28/4:f32, 0x00a98184*84/4:f32, 0x00a96b40*33/4:f32, 0x00a96bc4*11/1:u8{=0,1}, 0x00a96bd0*30/4:f32, 0x00a96c58*990/4:f32, 0x00a97bd0*11/1:u8{=0,1,2,3}, 0x00a97bdc*11/1:u8{=0,0,1}, 0x00a97bf0*4/1:u8{=0,1}, 0x00a97bfc:u32[0..3], 0x00a4dc28:ptr[0x2ba0]:{8:ptr[16]:com=IDirect3DDevice8, 0x574*256/1:u8{=0xff}, 0x1378*256/4:u32{=0xffffffff}}, 0x006644b4*4/4:u32{=0x19}, 0x006644c4:u32{=0x19}, 0x006644c8:u32{=0x19}, 0x00664480*17/1:u8{=1}, 0x007ad894:u32[0..16], 0x00a51fd8*22/4:ptr[0x5200]:{0xd4:u32{=0}, 0x168*25/0x2a0:u32{=0x19}, 0x16c*25/0x2a0:u32{=0x19}, 0x170*25/0x2a0:u32{=0x19}, 0x4320:u32{=0xffffffff}}}; comfail=off:IDirect3DVertexBuffer8::Lock")
