#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/CGP4AdvancedCarShader.h>
#include <gp4/types/CGP4CarShader.h>
#include <gp4/types/CGP4Shader.h>
#include <gp4/types/Class_005f04b8.h>
#include <string.h>

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)      // 1.0
#define DAT_005f042c GP4_GLOBAL(float, 0x005f042c)
#define DAT_005f0570 GP4_GLOBAL(float, 0x005f0570)
#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)
#define DAT_005f084c GP4_GLOBAL(float, 0x005f084c)
#define DAT_005f0948 GP4_GLOBAL(float, 0x005f0948)
#define DAT_005f094c GP4_GLOBAL(float, 0x005f094c)
#define DAT_005f0950 GP4_GLOBAL(float, 0x005f0950)
#define DAT_0063e190 GP4_GLOBAL(uint32_t, 0x0063e190)   // parameters of shader 0x12
#define DAT_0063e194 GP4_GLOBAL(uint32_t, 0x0063e194)
#define DAT_0063e198 GP4_GLOBAL(float, 0x0063e198)
#define DAT_0063e1f0 GP4_GLOBAL(uint32_t, 0x0063e1f0)   // parameters of shader 0xd
#define DAT_0063e1f4 GP4_GLOBAL(uint32_t, 0x0063e1f4)
#define DAT_0063e1fc GP4_GLOBAL(float, 0x0063e1fc)
#define DAT_0064427c GP4_GLOBAL(int32_t, 0x0064427c)
#define DAT_00a4c938 GP4_ARRAY(float, 0x00a4c938)       // reflection texture matrix
#define DAT_00a4ca10 GP4_ARRAY(float, 0x00a4ca10)       // wheel texture matrix, turned back
#define DAT_00a4ca50 GP4_ARRAY(float, 0x00a4ca50)       // wheel scale and shift matrix
#define DAT_00a4cadb GP4_GLOBAL(uint8_t, 0x00a4cadb)    // initialised bits of the four static matrices
#define DAT_00a4d5a0 GP4_ARRAY(float, 0x00a4d5a0)       // wheel texture matrix
#define DAT_00a4d5e8 GP4_GLOBAL(uint8_t, 0x00a4d5e8)    // set when the advanced car shader is in use
#define ptrCockpitWheels GP4_GLOBAL(MeshTable_00487860*, 0x00a4d684)
#define cockpitPointer GP4_GLOBAL(void*, 0x00a4fcc8)
#define g_fSunDirectStrength GP4_GLOBAL(float, 0x00a502cc)
#define DAT_00a53294 GP4_GLOBAL(float, 0x00a53294)
#define DAT_00a5329c GP4_GLOBAL(float, 0x00a5329c)
#define DAT_00a53aa0 GP4_GLOBAL(uint8_t*, 0x00a53aa0)
#define DAT_00a6634c GP4_GLOBAL(uint8_t, 0x00a6634c)
#define DAT_00a66488 GP4_GLOBAL(uint32_t, 0x00a66488)

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct Material_00487860 {          // 0x24 bytes
    CGP4Shader* Shader;             // +0x00
    uint32_t Color04;
    uint32_t Value08;
    uint32_t Value0c;
    float    Value10;
    float    Value14;
    float    Value18;
    uint8_t  Unknown1c[8];
};
struct MeshBlock_00487860 {
    uint8_t  Unknown00[0x14];
    Material_00487860* Materials;   // +0x14
};
struct MeshEntry_00487860 {         // 0x34 bytes
    uint8_t  Unknown00[8];
    MeshBlock_00487860* Block;      // +0x08
    int32_t  Index;                 // +0x0c
    uint8_t  Unknown10[0x24];
};
struct Mesh_00487860 {
    uint8_t  Unknown000[0x1b0];
    uint32_t Count;                 // +0x1b0
    MeshEntry_00487860* Entries;    // +0x1b4
};
struct MeshTable_00487860 {         // the meshes of one part, one per level of detail
    uint8_t  Unknown00[4];
    Mesh_00487860* Lods[5];         // +0x04
    uint8_t  Unknown18[0x14];
    int32_t  EnvironmentSlot[5];    // +0x2c
    int32_t  ReflectionSlot[5];     // +0x40
    struct { int32_t First, Second, Third; } TextureSlots[5];   // +0x54
    uint8_t  Unknown90[0x2c];
    uint8_t  DetailLevel[5];        // +0xbc
};
struct SceneNode_00487860 {         // 0x2a0 bytes, the first one at +0x168 of the car model
    uint8_t  Unknown000[0x0c];
    uint8_t  Enabled00c;            // car model +0x174
    uint8_t  Unknown00d[3];
    MeshTable_00487860* Meshes;     // +0x178
    uint8_t  Unknown014[0x158];
    uint8_t  Attached16c;           // +0x2d4
    uint8_t  Hidden16d;             // +0x2d5
    uint8_t  Unknown16e[2];
    float    Local[16];             // +0x2d8
    uint8_t  Unknown1b0[0x1c];
    float    Placement[16];         // +0x334
    float    World[16];             // +0x374
    uint8_t  Unknown24c[0x40];
    float    Speed28c;              // +0x3f4
    float    Angle290;              // +0x3f8
    float    Camber294;             // +0x3fc
    float    Angle298;              // +0x400
    uint8_t  Unknown29c[4];
};
struct SurfaceLight_00487860 {
    int32_t  Texture64;             // +0x00
    int32_t  Unknown04;
    int32_t  Texture08;             // +0x08
};
struct CarModel_00487860 {
    uint8_t  Unknown0000[0x18];
    Class_005f04b8* Engine;         // +0x18
    uint8_t  Unknown001c[0x78];
    uint32_t WheelColor94;
    uint8_t  Unknown0098[4];
    uint32_t Color9c;
    uint32_t ValueA0;
    uint8_t  Unknown00a4[4];
    int32_t  TextureA8;
    int32_t  TextureAc;
    int32_t  TextureB0;
    int32_t  WheelTexturesB4[3];    // by turning speed
    int32_t  WheelTexturesC0[3];
    int32_t  EnvironmentTextureCc;
    int32_t  ReflectionTextureD0;
    uint8_t  Unknown00d4[0x10];
    uint8_t  NodeLod[0x1c];         // +0xe4
    int32_t  NodeBlend[0x19];       // +0x100, floats passed on as bits
    uint8_t  Unknown0164[4];
    SceneNode_00487860 Nodes[0x19]; // +0x168
    uint8_t  Unknown4308[0x6a0];
    int32_t  Part49a8;
    int32_t  WheelParts49ac[4];
    int32_t  Part49bc;
    int32_t  Part49c0;
    int32_t  Part49c4;
    int32_t  Part49c8;
    uint8_t  Show49cc;
    uint8_t  Show49cd;
    uint8_t  Show49ce;
    uint8_t  Unknown49cf;
    uint8_t  Show49d0;
    uint8_t  Unknown49d1[3];
    float    WheelValues49d4[4];
    uint8_t  Unknown49e4[0x3c];
    uint32_t Value4a20;
    uint8_t  Unknown4a24[0x0c];
    SurfaceLight_00487860* Light4a30;
    uint8_t  LightIndex4a34;
    uint8_t  Unknown4a35[0x23];
    uint32_t LightKey4a58;
    uint8_t  Unknown4a5c[0x100];
    uint32_t Reflective4b5c;
};
struct WheelShader_00487860 : CGP4Shader {      // CGP4WheelShader, 0xc4 bytes
    uint8_t  Unknown60[4];
    float    Matrix64[16];
    uint8_t  UnknownA4[4];
    int32_t  ReflectionTextureA8;
    float*   ReflectionMatrixAc;
    uint8_t  UnknownB0[4];
    uint8_t  HasMatricesB4;
    uint8_t  UnknownB5[3];
    float*   MatrixB8;
    float*   MatrixBc;
    float*   MatrixC0;
};
#pragma pack(pop)

static_assert(sizeof(SceneNode_00487860) == 0x2a0, "SceneNode_00487860");
static_assert(sizeof(CarModel_00487860) == 0x4b60, "CarModel_00487860");
static_assert(sizeof(WheelShader_00487860) == 0xc4, "WheelShader_00487860");

static __forceinline void Multiply(float* out, const float* a, const float* b) {
    gp4::stdcall_<0x0055c3ee, void*>(out, a, b);            // D3DXMatrixMultiply
}

static __forceinline void Translate(float* out, float x, float y, float z) {
    gp4::stdcall_<0x0055cd4b, void*>(out, x, y, z);         // D3DXMatrixTranslation
}

static __forceinline void SetIdentity(float* m) {
    m[14] = 0.0f; m[13] = 0.0f; m[12] = 0.0f; m[11] = 0.0f;
    m[9] = 0.0f;  m[8] = 0.0f;  m[7] = 0.0f;  m[6] = 0.0f;
    m[4] = 0.0f;  m[3] = 0.0f;  m[2] = 0.0f;  m[1] = 0.0f;
    m[15] = 1.0f; m[10] = 1.0f; m[5] = 1.0f;  m[0] = 1.0f;
}

// Function-local static matrices: registers the empty destructor with atexit on first use.
static __forceinline void InitStatic(uint8_t bit, uint32_t destructor) {
    if ((DAT_00a4cadb & bit) == 0) {
        DAT_00a4cadb |= bit;
        gp4::cdecl_<0x005daa79, int>(destructor);
    }
}

template <class T> static __forceinline T* ShaderAt(int index) {
    return reinterpret_cast<T*>(gp4::cdecl_<0x0045ee70, uint32_t>(index));  // GetShader
}

static __forceinline void SetVisible(Mesh_00487860* mesh, int on, int32_t entry) {
    gp4::thiscall_<0x00457660, void>(mesh, on, entry);      // SetObjectVisible
}

static __forceinline void SetTexture(Mesh_00487860* mesh, int32_t slot, int32_t texture) {
    gp4::thiscall_<0x00459290, void>(mesh, slot, texture, 0);   // Mesh_SetMaterialTexture
}

static Material_00487860* MaterialOf(Mesh_00487860* mesh, int32_t index) {
    MeshEntry_00487860* entry = static_cast<uint32_t>(index) < mesh->Count ? mesh->Entries + index : 0;
    return entry->Block->Materials + entry->Index;
}

static int IsNodeShown(const CarModel_00487860* self, int node) {
    const SceneNode_00487860& n = self->Nodes[node];
    return n.Enabled00c != 0 && n.Attached16c != 0 && n.Hidden16d == 0;
}

// Body part, detail levels 0..3: shows or hides the sub-parts and sets their material values.
static void SetupBody(CarModel_00487860* self, MeshTable_00487860* table, uint32_t lod, uint8_t plain) {
    SetVisible(table->Lods[lod], self->Show49d0 != 0 && IsNodeShown(self, 7), self->Part49a8);
    for (int i = 0; i < 4; ++i) {
        if (self->WheelParts49ac[i] == -1)
            continue;
        SetVisible(table->Lods[lod], IsNodeShown(self, 0x11 + 2 * i), self->WheelParts49ac[i]);
        Material_00487860* material = MaterialOf(table->Lods[lod], self->WheelParts49ac[i]);
        const float value = narrow_f32(ext_f32(DAT_005f0428) - ext_f32(self->WheelValues49d4[i]));
        if (DAT_00a4d5e8 != 0)
            material->Value10 = value;
        else
            material->Value14 = value;
    }
    if (lod != 0)
        return;

    if (self->Part49bc != -1)
        SetVisible(table->Lods[0], self->Show49cc != 0 && plain == 0, self->Part49bc);
    if (self->Part49c0 != -1) {
        const bool on = self->Show49cd != 0 && plain == 0;
        SetVisible(table->Lods[0], on, self->Part49c0);
        if (on) {
            Material_00487860* material = MaterialOf(table->Lods[0], self->Part49c0);
            const float* up = &self->Nodes[0].Placement[8];
            const Ext own = gp4::x87::fpatan(ext_f32(up[0]), ext_f32(up[2])) + ext_f32(DAT_005f042c);
            const Ext sun = gp4::x87::fpatan(ext_f32(DAT_00a53294), ext_f32(DAT_00a5329c)) + ext_f32(DAT_005f042c);
            material->Value10 = 1.0f;
            material->Value08 = 0x3e99999a;     // 0.3f
            material->Color04 = 0x00808080;
            material->Value18 = narrow_f32((own + sun) * ext_f32(DAT_005f0424) * ext_f32(DAT_005f0950));
        }
    }
    if (self->Part49c4 != -1)
        SetVisible(table->Lods[0], self->Show49ce != 0 && plain == 0, self->Part49c4);
    if (self->Part49c8 != -1)
        SetVisible(table->Lods[0], self->Show49ce != 0 && plain == 0, self->Part49c8);
}

// Kept out of line: next to a call of 0x0055cd4b the compiler derives this address from that one.
static __declspec(noinline) void RotateX(float* out, float angle) {
    gp4::stdcall_<0x0055cdc9, void*>(out, angle);           // D3DXMatrixRotationX
}

// The rotation of the 2D texture coordinates about their centre, as the 3x3 part of `out`.
static __declspec(noinline) void SetTextureTurn(float* out, float angle) {
    float turn[16], rotation[16], shift[16];
    Translate(shift, 0.0f, 0.5f, 0.5f);
    RotateX(rotation, angle);
    Translate(turn, 0.0f, -0.5f, -0.5f);
    Multiply(turn, turn, rotation);
    Multiply(turn, turn, shift);
    out[0] = turn[10];
    out[1] = turn[9];
    out[4] = turn[6];
    out[5] = turn[5];
    out[8] = turn[14];
    out[9] = turn[13];
}

// Wheel: picks the tyre and rim textures by turning speed, colours the materials, rebuilds the world matrix
// from steering, camber and spin, and fills in the wheel shader.
static void SetupWheel(CarModel_00487860* self, MeshTable_00487860* table, uint32_t lod, int node, int plain,
                       float* world) {
    using namespace gp4::x87;
    SceneNode_00487860* wheel = &self->Nodes[node];
    uint8_t speed = 0;
    if (static_cast<uint8_t>(plain) == 0) {
        gp4::Regs c = {};
        c.st_in = 1;
        set_in_st(c, 0, ext_f32(wheel->Speed28c) * ext_f32(DAT_005f0570));
        gp4::call_regs(0x005daabc, c);                      // __ftol
        speed = static_cast<uint8_t>(c.eax);
        if (speed > 2)
            speed = 2;
    }
    if (table->TextureSlots[lod].First != -1 && self->WheelTexturesB4[speed] != -1)
        SetTexture(table->Lods[lod], table->TextureSlots[lod].First, self->WheelTexturesB4[speed]);
    if (table->TextureSlots[lod].Second != -1 && self->WheelTexturesC0[speed] != -1)
        SetTexture(table->Lods[lod], table->TextureSlots[lod].Second, self->WheelTexturesC0[speed]);

    for (uint32_t i = 0; i < 4; ++i) {
        Mesh_00487860* mesh = table->Lods[lod];
        if (i < mesh->Count && mesh->Entries + i != 0) {
            MeshEntry_00487860* entry = mesh->Entries + i;
            entry->Block->Materials[entry->Index].Color04 = self->WheelColor94;
        }
    }

    WheelShader_00487860* shader = ShaderAt<WheelShader_00487860>(0xe);
    float local[16], scratch[16], position[16];
    if (static_cast<uint8_t>(plain) == 0 && DAT_00a6634c != 0) {
        Translate(position, wheel->Placement[12], wheel->Placement[13], wheel->Placement[14]);
        float angle = narrow_f32(fchs(ext_f32(wheel->Camber294)));
        if (node == 0x14 || node == 0x18)
            angle = narrow_f32(ext_f32(DAT_005f084c) - ext_f32(angle));
        if (node != 0x14 && node != 0x12) {
            gp4::stdcall_<0x0055d1c9, void*>(world, 0.0f, 0.0f, wheel->Angle298);   // D3DXMatrixRotationYawPitchRoll
        } else {
            gp4::stdcall_<0x0055d1c9, void*>(world, wheel->Angle290, 0.0f, 0.0f);
            gp4::stdcall_<0x0055cf02, void*>(local, wheel->Angle298);
            Multiply(world, world, local);
        }
        Multiply(world, wheel->Local, world);
        Multiply(world, world, position);
        Multiply(world, world, self->Nodes[0].Placement);

        InitStatic(1, 0x00488c40);
        InitStatic(2, 0x00488c30);
        InitStatic(4, 0x00488c20);
        SetIdentity(DAT_00a4d5a0);
        SetIdentity(DAT_00a4ca10);
        SetIdentity(DAT_00a4ca50);
        DAT_00a4ca50[9] = narrow_f32(ext_f32(angle) * ext_f32(DAT_005f094c) * ext_f32(DAT_005f0948));
        if (node == 0x12 || node == 0x16) {
            DAT_00a4ca50[9] = narrow_f32(fchs(ext_f32(DAT_00a4ca50[9])));
            DAT_00a4ca50[5] = -1.0f;
        }
        if (ptrCockpitWheels == table) {
            DAT_00a4ca50[0] = -1.0f;
            DAT_00a4ca50[5] = narrow_f32(ext_f32(DAT_00a4ca50[5]) * ext_f32(DAT_005f06b0));
        }
        SetTextureTurn(DAT_00a4d5a0, angle);
        SetTextureTurn(DAT_00a4ca10, narrow_f32(fchs(ext_f32(angle))));

        SetIdentity(local);
        memcpy(shader->Matrix64, local, sizeof local);
        shader->HasMatricesB4 = 1;
        shader->MatrixB8 = DAT_00a4d5a0;
        shader->MatrixBc = DAT_00a4ca10;
        shader->MatrixC0 = DAT_00a4ca50;
        gp4::thiscall_<0x0048ae60, void>(self, node, 1, world, scratch, 0);
    } else {
        shader->HasMatricesB4 = 0;
        gp4::thiscall_<0x0048ae60, void>(self, node, 0, world, scratch, plain);
    }
    memcpy(shader->Matrix64, scratch, sizeof scratch);

    if (self->Reflective4b5c != 0 && static_cast<uint8_t>(plain) == 0) {
        InitStatic(8, 0x00488c10);
        memcpy(scratch, &GP4_FIELD(float, self->Engine, 0x2420), sizeof scratch);   // inverse view
        gp4::stdcall_<0x0055c8fa, void*>(position, 0, self->Nodes[0].Placement);    // D3DXMatrixInverse
        memset(local, 0, sizeof local);
        local[0] = 0.5f;
        local[9] = -0.5f;
        local[10] = 1.0f;
        local[12] = 0.5f;
        local[13] = 0.5f;
        local[15] = 1.0f;
        memcpy(DAT_00a4c938, scratch, sizeof scratch);
        Multiply(DAT_00a4c938, DAT_00a4c938, position);
        Multiply(DAT_00a4c938, DAT_00a4c938, local);
        shader->ReflectionTextureA8 = self->ReflectionTextureD0;
        shader->ReflectionMatrixAc = DAT_00a4c938;
    } else {
        shader->ReflectionTextureA8 = -1;
        shader->ReflectionMatrixAc = 0;
    }
}

// Passes the light of the surface under the car to the car shader in use: its textures, the environment
// texture of the model and the sun strength.
static void SetupSurfaceLight(CarModel_00487860* self) {
    if (self->Light4a30 == 0) {
        gp4::cdecl_<0x004a2a20, uint8_t>(self->LightKey4a58, &self->Light4a30);
        self->LightIndex4a34 = 0xff;
    }
    const uint8_t index = self->LightIndex4a34;
    const SurfaceLight_00487860* light = self->Light4a30;
    if (DAT_00a4d5e8 != 0) {
        CGP4AdvancedCarShader* shader = ShaderAt<CGP4AdvancedCarShader>(0x12);
        shader->field_68 = index == 0xff ? light->Texture08 : gp4::cdecl_<0x004a2a80, int32_t>(index);
        shader->field_64 = light->Texture64;
    } else {
        CGP4CarShader* shader = ShaderAt<CGP4CarShader>(0xd);
        shader->field_64 = index == 0xff ? light->Texture08 : gp4::cdecl_<0x004a2a80, int32_t>(index);
    }
    if (self->Light4a30->Texture08 != -1)
        self->EnvironmentTextureCc = self->Light4a30->Texture08;

    float strength = 1.0f;
    if (self->LightIndex4a34 == 0xff)
        strength = narrow_f32((ext_f32(g_fSunDirectStrength) + ext_f32(DAT_005f0428)) * ext_f32(DAT_005f0424));
    if (DAT_00a4d5e8 != 0) {
        gp4::cdecl_<0x0045ee70, uint32_t>(0x12);
        DAT_0063e198 = strength;
    } else {
        gp4::cdecl_<0x0045ee70, uint32_t>(0xd);
        DAT_0063e1fc = strength;
    }
}

// Prepares one part (scene node) of the car model for drawing; the caller draws the mesh afterwards. With no
// mesh table given, the node's own table, detail level and blend value are used. The world matrix is the
// node's (the cockpit camera's for node 1), combined with `before` and `after`. Node 0 is the body, 1 the
// cockpit, 2 a part with its own light material, 0x12/0x14/0x16/0x18 the wheels. `plain` turns off the
// wheel turning, the reflections and some of the body's sub-parts.
// FUNCTION: GP4 0x00487860
void __fastcall FUN_00487860(CarModel_00487860* self, void* /*edx*/, MeshTable_00487860* table, uint32_t lod,
                             int32_t blend, int32_t node, const float* after, const float* before, int32_t plain)
{
    if (table == 0) {
        blend = self->NodeBlend[node];
        table = self->Nodes[node].Meshes;
        lod = self->NodeLod[node];
    }
    gp4::thiscall_<0x004877e0, void>(self);                 // SceneGraph_UpdateDirtyMatrices

    float world[16], unused[16];
    if (node == 1)
        gp4::thiscall_<0x0046ff00, void>(cockpitPointer, unused, world);
    else
        memcpy(world, self->Nodes[node].World, sizeof world);
    if (before != 0)
        Multiply(world, before, world);
    if (after != 0)
        Multiply(world, world, after);

    gp4::thiscall_<0x00459670, void>(table->Lods[lod], blend);
    const uint32_t shader = gp4::thiscall_<0x00457510, uint32_t>(table->Lods[lod], -1);
    const uint32_t reflect = DAT_00a66488 != 0 && DAT_00a53aa0 != 0 && GP4_FIELD(uint32_t, DAT_00a53aa0, 0x48) != 0;
    if (shader == gp4::cdecl_<0x0045ee70, uint32_t>(0x12)) {
        DAT_0063e190 = reflect;
        DAT_0063e194 = self->Reflective4b5c & 0xff;
    } else if (shader == gp4::cdecl_<0x0045ee70, uint32_t>(0xd)) {
        DAT_0063e1f0 = reflect;
        DAT_0063e1f4 = self->Reflective4b5c & 0xff;
    }

    gp4::thiscall_<0x0044d290, int32_t>(self->Engine, 0x89, 1);     // DeviceQueueRenderState
    Class_005f04b8* engine = self->Engine;
    if (engine->device_008->LightEnable(0, 1) >= 0)
        engine->lightEnabled_534[0] = 1;

    bool setLight = true;
    switch (node) {
    case 0:
        if (table->DetailLevel[lod] < 4)
            SetupBody(self, table, lod, static_cast<uint8_t>(plain));
        break;
    case 1: {
        gp4::cdecl_<0x00485080, void>();                    // SetCockpitMirrorShaderParameters
        const int32_t slot = self->Nodes[1].Meshes->TextureSlots[lod].First;
        if (slot != -1 && self->TextureB0 != -1)
            SetTexture(table->Lods[lod], slot, self->TextureB0);
        break;
    }
    case 2: {
        Mesh_00487860* mesh = table->Lods[lod];
        if (table->TextureSlots[lod].First != -1 && self->TextureA8 != -1) {
            SetTexture(mesh, self->Nodes[2].Meshes->TextureSlots[lod].First, self->TextureA8);
            SetTexture(table->Lods[lod], self->Nodes[2].Meshes->TextureSlots[lod].Second, self->TextureAc);
        }
        SetupSurfaceLight(self);
        setLight = false;
        if (DAT_0064427c != -1) {
            Material_00487860* material = MaterialOf(mesh, DAT_0064427c);
            GP4_FIELD(uint32_t, material, 0x18) = self->Value4a20;
            material->Color04 = self->Color9c;
            material->Value08 = self->ValueA0;
            material->Value0c = 0x00ffffff;
            GP4_FIELD(uint32_t, material, 0x10) = self->ValueA0;
        }
        break;
    }
    case 0x12:
    case 0x14:
    case 0x16:
    case 0x18:
        SetupWheel(self, table, lod, node, plain, world);
        setLight = false;
        break;
    default:
        break;
    }
    if (setLight)
        SetupSurfaceLight(self);

    if (table->EnvironmentSlot[lod] != -1)
        SetTexture(table->Lods[lod], table->EnvironmentSlot[lod], self->EnvironmentTextureCc);
    if (table->ReflectionSlot[lod] != -1)
        SetTexture(table->Lods[lod], self->Nodes[node].Meshes->ReflectionSlot[lod], self->ReflectionTextureD0);
    gp4::thiscall_<0x0044d290, int32_t>(self->Engine, 0x8e, 0);
    gp4::thiscall_<0x004578c0, void>(table->Lods[lod], world, -1);  // MeshSetTransform
}

// Input: two mesh tables at 0x00ab4000 / 0x00ab4100 and the three shader objects at 0x00ab4400.. sit in unused
// game data, so that a table can equal ptrCockpitWheels and a material's shader can equal GetShader's result.
#define SPEC_MESH "ptr[0x2a0]:{0x1b0:i32{=2,3},0x1b4:ptr[0xa0]:{" \
    "0x8*3/0x34:ptr[0x20]:{0:ptr[0x40]:bytes,4:ptr[0x200]:bytes,8:ptr[0x260]:{0x8c*4/0x94:ptr[0x48]:f32,0x90*4/0x94:u8{=0,1}}," \
    "0x14:ptr[0x80]:{*bytes,0*3/0x24:u32{=0x00ab4400,0x00ab4500,0}},0x18:ptr[0x230]:bytes},0xc*3/0x34:i32[0..2]}," \
    "0x1bc:ptr[0x100]:bytes,0x1c0:ptr[0x130]:bytes,0x1c4:ptr[0x40]:{0*6/4:i32{=-1}},0x1ec:u32[0..3]," \
    "0x1f0:ptr[0x600]:{0x14c*3/0x1cc:u32{=0}},0x1f8:u8{=0,1},0x1fc:i32[0..1],0x20c:ptr[0x40]:bytes}"

GP4_IMPL(0x00487860, FUN_00487860,
    "thiscall(ptr[0x4b60]:{0*4096/4:f32[-2..2],0x4000*728/4:f32[-2..2],"
    "0x18:ptr[0x2ba0]:{8:ptr[16]:com=IDirect3DDevice8,0x34*256/4:i32{=0,1,2},0x434*256/1:u8,0x574*256/1:u8{0xff,0xff,0,1,2},0xe74:u8,0x2420*16/4:f32[-2..2]},"
    "0x94:u32,0x9c:u32,0xa0:u32,0xa8:i32{=-1,5,6},0xac:i32{=-1,7,8},0xb0:i32{=-1,9,10},0xb4*3/4:i32{=-1,11,12,13},0xc0*3/4:i32{=-1,14,15,16},"
    "0xcc:i32{=-1,17,18},0xd0:i32{=-1,19,20},0xe4*25/1:u8{=0,0,1,2,3,4},0x100*25/4:f32[-2..2],"
    "0x168*25/0x2a0:i32{=0},0x16c*25/0x2a0:i32{=25},0x170*25/0x2a0:i32{=25},"
    "0x168:i32{=25},0x16c:i32{=1},0x410:i32{=2},0x6b0:i32{=7},0x13cc:i32{=8},0x1668:i32{=7},0x13d0:i32{=0x12},0x30b0:i32{=0x14},0x35f0:i32{=0x16},0x3b30:i32{=0x18},0x948:i32{=25},"
    "0x174*25/0x2a0:u8{=0,1,1,1},0x2d4*25/0x2a0:u8{=0,1,1,1},0x2d5*25/0x2a0:u8{=0,0,0,1},"
    "0x178*25/0x2a0:u32{=0x00ab4000,0x00ab4100},0x3f4*25/0x2a0:f32[-1..4],"
    "0x49a8:i32{=-1,0,1},0x49ac*8/4:i32{=-1,0,1},0x49cc*3/1:u8{=0,1,1},0x49d0:u8{=0,1,1},"
    "0x4a07:u8{=0,1},0x4a30:nptr[0x40]:{0:u32,4:u32,8:i32{=-1,3,4}},0x4a34:u8{=0xff,0xff,0,1,2,3},0x4a58:u32[0..6],0x4b5c:u32{=0,1,2,0x100}},"
    " u32{=0,0,0,0x00ab4000,0x00ab4100}, i32[0..4], f32[-2..2], i32{=0,0,0,0,0,1,1,2,2,2,0x12,0x12,0x12,0x14,0x14,0x16,0x16,0x18,0x18,3,8},"
    " nptr[0x40]:f32[-2..2], nptr[0x40]:f32[-2..2], i32{=0,0,1,0x100}) -> void; gfields={"
    "0x00ab4000*0x80/4:i32{=-1,0,1,2,7},0x00ab4004*5/4:" SPEC_MESH ",0x00ab4104*5/4:" SPEC_MESH ","
    "0x00ab40bc*5/1:u8{=0,1,3,4,5},0x00ab41bc*5/1:u8{=0,1,3,4,5},0x00ab4400*0xc0/4:u32,"
    "0x009fb440:u32{=0x00ab4400},0x009fb42c:u32{=0x00ab4500},0x009fb430:u32{=0x00ab4600},"
    "0x00a4d684:u32{=0x00ab4000,0x00ab4100,0},0x00a4d5e8:u8{=0,1},0x00a6634c:u8{=0,1,1,1},0x00a4cadb:u8,"
    "0x00a4fcc8:ptr[0xd90]:f32[-100..100],0x00a4d5ec:ptr[0x200]:{0x1b0:u32{=2},0x1b4:ptr[0x70]:{0x8:ptr[0x20]:{0x14:ptr[0x100]:bytes},0xc:u32[0..3],0x3c:ptr[0x20]:{0x14:ptr[0x100]:bytes},0x40:u32[0..3]}},"
    "0x00644280:u32{=0,1},0x00644284:u32{=0,1},0x0064427c:i32{=-1,0,1},"
    "0x00a502cc:f32[-2..2],0x00a53294:f32[-2..2],0x00a5329c:f32[-2..2],0x00a66488:u32{=0,1,1},0x00a53aa0:nptr[0x50]:{0x48:u32{=0,1,2}},"
    "0x00a58b24:u32[0..4],0x00a58380*4/0xc:u32[0..4],0x00a58384*4/0xc:u32[2..6],0x00a58388*4/0xc:u32[0..3],"
    "0x00a57fc0*60/4:u32,0x00a57fc8*4/0x3c:i32{=-1,3,4},0x00a58ad4*15/4:u32,0x00a58adc:i32{=-1,5}}")
