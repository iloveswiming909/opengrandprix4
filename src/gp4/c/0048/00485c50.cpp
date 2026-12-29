#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f0548.h>

using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::narrow_f32;

const uint32_t kPartCount = 0x19;      // also "no part" in the link fields
const uint32_t kModelKinds = 5;
const uint32_t kNotFound = 0xffffffffu;
const uint32_t kUseDefault = 0x7fffffff;

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

#pragma pack(push, 1)
// The seven per-object arrays of a mesh (mesh + 0x1b8).
struct MeshObjectState { uint32_t Flags00; uint8_t Unknown04[0x10]; };
struct MeshObjectBounds { uint8_t Unknown00[0x14]; uint32_t Min14[3]; uint32_t Max20[3]; uint8_t Unknown2c[0x10]; };
struct MeshObjectShading {
    uint32_t Shader00;
    uint32_t Colour04;
    float Strength08;
    uint32_t Colour0c;
    float Power10;
    int32_t Texture14;
    uint32_t Value18;
    uint8_t Unknown1c[8];
};
struct MeshObjectTables {
    MeshObjectState* States00;
    MeshObjectBounds* Bounds04;
    uint8_t Unknown08[0xc];
    MeshObjectShading* Shading14;
};
struct MeshObject {
    uint8_t Unknown00[8];
    MeshObjectTables* Tables08;
    uint32_t Index0c;
    uint8_t Unknown10[4];
    uint32_t SubsetCount14;
    uint8_t Unknown18[0x1c];
};
// One kind of model (body, wheel, ...) with a mesh per detail level.
struct CarMeshSet {
    uint8_t Unknown00[4];
    Class_005f0548* Meshes04[5];
    int32_t MeshIndex18[5];
    uint8_t Unknown2c[0x2c];
    int32_t Texture58;
    uint8_t Unknown5c[0x68];
};
struct CarPart {
    uint32_t Index00;
    uint32_t Parent04;
    uint32_t FirstChild08;
    uint32_t NextSibling0c;
    uint8_t Unknown10[4];
    CarMeshSet* Model14;
    uint32_t AttachPart18;             // part whose mesh holds this part's object, 0x19: none
    uint32_t AttachObject1c;
    float Offset20[3];
    uint8_t Unknown2c[4];
    int32_t FaceLimits30[5][16];       // per detail level and sixteenth of detail
    uint8_t Unknown170[4];
    uint32_t Matrix174[16];
    uint32_t Radius1b4;
    uint32_t Min1b8[3];
    uint32_t Max1c4[3];
    uint32_t Local1d0[16];
    uint8_t Unknown210[0x90];
};
struct TextureOwner { uint8_t Unknown00[4]; void* Manager04; };
struct CarModel {
    uint32_t Vtable0000;
    CarMeshSet* Models0004[5];
    TextureOwner* Owner0018;
    int32_t Car001c;
    int32_t Team0020;
    int32_t Driver0024;
    char* TeamName0028;
    char* DriverName002c;
    float Unknown0030[25];
    uint32_t Colour0094;
    uint8_t Unknown0098[0xc];
    uint8_t Number00a4;
    uint8_t Unknown00a5[3];
    int32_t DriverTexture00a8;
    int32_t DriverTexture00ac;
    int32_t CockpitTexture00b0;
    int32_t Unknown00b4[3];
    int32_t Unknown00c0[3];
    int32_t Unknown00cc[2];
    float Unknown00d4[4];
    uint8_t Unknown00e4[25];
    uint8_t Unknown00fd[3];
    float Unknown0100[25];
    CarPart Parts0164[25];
    uint8_t Unknown4304[0x64];
    float Matrices4368[25][16];
    uint32_t RearLight49a8;
    uint32_t BrakeGlow49ac[4];
    uint32_t CockpitInsert49bc;
    uint32_t CockpitVisor49c0;
    uint32_t LeftMirror49c4;
    uint32_t RightMirror49c8;
    uint8_t Unknown49cc[4];
    uint8_t Unknown49d0[4];
    uint32_t Unknown49d4[4];
    uint32_t Unknown49e4[4];
    uint32_t Unknown49f4[4];
    uint8_t Unknown4a04;
    uint8_t Unknown4a05;
    uint8_t Unknown4a06;
    uint8_t MatricesDirty4a07;
    uint8_t Unknown4a08[0xc];
    uint32_t Unknown4a14[4];
    uint8_t Unknown4a24[0xc];
    uint32_t Unknown4a30;
    uint8_t Unknown4a34;
    uint8_t Unknown4a35[3];
    uint32_t Unknown4a38;
    uint8_t Unknown4a3c[0x10];
    uint8_t Unknown4a4c;
    uint8_t Unknown4a4d[7];
    uint8_t Unknown4a54;
    uint8_t Unknown4a55[0x107];
    uint32_t Unknown4b5c;
    uint8_t Unknown4b60;
    uint8_t Unknown4b61[0x53];
};
struct PartLink { uint32_t Parent, NextSibling, FirstChild; };
struct PartAttachment { uint32_t Part; char Object[0x20]; };
struct Material {
    uint32_t Key00;
    float Colours04[8];
    float Colour24[4];
    float Colour34[4];
    float Power44;
    uint8_t Flag48;
    uint8_t Unknown49[7];
    uint8_t Flag50;
    uint8_t Unknown51[3];
};
#pragma pack(pop)
static_assert(sizeof(CarPart) == 0x2a0, "part stride");
static_assert(offsetof(CarModel, Matrices4368) == 0x4368, "matrices");
static_assert(offsetof(CarModel, Unknown4a14) == 0x4a14, "tail");
static_assert(sizeof(CarModel) == 0x4bb4, "allocation size in CarModels_CreateAll22");
static_assert(sizeof(Material) == 0x54, "material record");
static_assert(offsetof(CarMeshSet, Texture58) == 0x58, "mesh set");

#define g_carModelCount GP4_GLOBAL(uint8_t, 0x00a4d688)
#define g_defaultCarUsed GP4_GLOBAL(uint8_t, 0x00a4d689)
#define g_sharedModels GP4_ARRAY(CarMeshSet*, 0x00a4d670)
#define g_cockpitWheels GP4_GLOBAL(CarMeshSet*, 0x00a4d684)
#define g_isSharedKind GP4_ARRAY(uint8_t, 0x0064428c)
#define g_detailLevels GP4_ARRAY(uint32_t, 0x00644294)
#define g_partKind GP4_ARRAY(uint32_t, 0x006444d0)
#define g_visorTexture GP4_GLOBAL(int32_t, 0x00644274)
#define g_pitShadowTexture GP4_GLOBAL(int32_t, 0x00644278)

static void* Allocate(uint32_t bytes) {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, bytes);
}

static char* CopyString(const char* text) {
    uint32_t size = 0;
    while (text[size++] != 0) {}
    char* copy = static_cast<char*>(Allocate(size));
    char* out = copy;
    char c;
    do {
        c = *text++;
        *out++ = c;
    } while (c != 0);
    return copy;
}

static int32_t LoadTexture(CarModel* self, const char* name) {      // GetTextureIndex
    return gp4::thiscall_<0x00450710, int32_t>(self->Owner0018->Manager04, name, 2, kUseDefault, kUseDefault, 0, 0, 0);
}

static uint32_t FindObject(Class_005f0548* mesh, const char* name) {  // GetObjectIndexByName
    return gp4::thiscall_<0x00457200, uint32_t>(mesh, name);
}

static MeshObject* ObjectAt(Class_005f0548* mesh, uint32_t index) {
    return index < mesh->group_1b0 ? static_cast<MeshObject*>(mesh->object_1b4) + index : nullptr;
}

static int32_t CockpitMirrorTexture() {
    const int32_t index = gp4::thiscall_<0x00470d70, int32_t>(GP4_GLOBAL(void*, 0x00a4fcc8));
    return gp4::thiscall_<0x0045e770, int32_t>(GP4_GLOBAL(void*, 0x00a51f9c), index);
}

static void SetTranslation(float* m, float x, float y, float z) {
    for (int k = 0; k < 16; k++) m[k] = (k % 5 == 0) ? 1.0f : 0.0f;
    m[12] = x;
    m[13] = y;
    m[14] = z;
}

// Loads what all cars share, on the first car only: textures, the cockpit view's wheels and the shared models.
static void LoadSharedModels(CarModel* self, TextureOwner* owner) {
    gp4::thiscall_<0x0044f5c0, void>(owner->Manager04);             // BackupTextureBasePath
    gp4::thiscall_<0x0044f4f0, void>(owner->Manager04, GP4_ARRAY(const char, 0x00644eb0));  // SetTextureBasePath
    g_visorTexture = gp4::thiscall_<0x00450710, int32_t>(owner->Manager04, GP4_ARRAY(const char, 0x00644e9c), 2,
                                                        kUseDefault, kUseDefault, 0, 0, 0);
    g_pitShadowTexture = gp4::thiscall_<0x00450710, int32_t>(owner->Manager04, GP4_ARRAY(const char, 0x00644e84), 2,
                                                            kUseDefault, kUseDefault, 0, 0, 0);
    gp4::thiscall_<0x0044f5e0, void>(owner->Manager04);             // RestoreTextureBasePath

    CarMeshSet* wheels = static_cast<CarMeshSet*>(Allocate(sizeof(CarMeshSet)));
    if (wheels != nullptr) {
        for (int i = 0; i < 5; i++) wheels->MeshIndex18[i] = -1;
    }
    g_cockpitWheels = wheels;
    gp4::thiscall_<0x004851d0, void>(wheels, owner, GP4_ARRAY(const char, 0x00644e60), 0, 0, 0);

    for (uint32_t kind = 0; kind < kModelKinds; kind++) {
        if (g_isSharedKind[kind] != 0)
            gp4::thiscall_<0x00486f60, void>(self, &g_sharedModels[kind], kind, -1, -1);     // LoadCarRelatedMesh
        else
            g_sharedModels[kind] = nullptr;
    }

    const int32_t cockpit = gp4::thiscall_<0x00470d70, int32_t>(GP4_GLOBAL(void*, 0x00a4fcc8));
    if (cockpit == -1) return;
    const int32_t texture = gp4::thiscall_<0x0045e770, int32_t>(GP4_GLOBAL(void*, 0x00a51f9c), cockpit);
    if (texture == -1) return;
    CarMeshSet* set = GP4_GLOBAL(CarMeshSet*, 0x00a4d67c);
    if (set->Texture58 != -1)
        gp4::thiscall_<0x00459290, void>(set->Meshes04[0], set->Texture58, texture, 1);      // Mesh_SetMaterialTexture
}

// Reads the part positions of the collision mesh file into the matrices; false when the file is missing.
static bool ReadPartPositions(CarModel* self) {
    void* file = gp4::stdcall_<0x0046b1a0, void*>(GP4_ARRAY(const char, 0x00644e44), GP4_ARRAY(const char, 0x0063ea60));
    if (file == nullptr) return false;
    // A failed read leaves the last value. The original starts from two stack slots that still hold the driver
    // and team numbers and from one slot it never writes (stackfill=0 in the spec).
    float x = *reinterpret_cast<const float*>(&self->Driver0024);
    float y = *reinterpret_cast<const float*>(&self->Team0020);
    float z = 0.0f;
    const int32_t* target = GP4_ARRAY(const int32_t, 0x00643fc8);
    for (int i = 0; i < 0x17; i++) {
        gp4::cdecl_<0x005dc726, int>(&x, 4, 1, file);               // fread
        gp4::cdecl_<0x005dc726, int>(&y, 4, 1, file);
        gp4::cdecl_<0x005dc726, int>(&z, 4, 1, file);
        self->Matrices4368[target[i]][12] = x;
        self->Matrices4368[target[i]][13] = y;
        self->Matrices4368[target[i]][14] = z;
    }
    gp4::stdcall_<0x0046b280, int>(file);                           // File_CloseWadOrDisk
    return true;
}

// Object `attach` of the parent part's mesh; blanks in the name also match underscores.
static uint32_t FindAttachObject(Class_005f0548* mesh, const char* name) {
    uint32_t object = FindObject(mesh, name);
    if (object == kNotFound) {
        char text[0x80];
        int n = 0;
        do {
            text[n] = name[n];
        } while (name[n++] != 0);
        char* blank = gp4::cdecl_<0x005db7d0, char*>(text, ' ');    // strchr
        while (blank != nullptr) {
            *blank = '_';
            blank = gp4::cdecl_<0x005db7d0, char*>(text, ' ');
        }
        object = FindObject(mesh, text);
    }
    return object;
}

static void InitPart(CarModel* self, uint32_t i, bool havePositions) {
    CarPart* part = &self->Parts0164[i];
    self->Unknown0030[i] = 1.0f;
    self->Unknown00e4[i] = 0;
    self->Unknown0100[i] = 1.0f;
    part->Index00 = i;
    part->Model14 = self->Models0004[g_partKind[i]];
    const uint32_t* matrix = GP4_ARRAY(const uint32_t, 0x00a4cc48) + i * 16;
    for (int k = 0; k < 16; k++) part->Matrix174[k] = matrix[k];
    const PartLink* link = &GP4_ARRAY(const PartLink, 0x006448c0)[i];
    part->Parent04 = link->Parent;
    part->NextSibling0c = link->NextSibling;
    part->FirstChild08 = link->FirstChild;

    const PartAttachment* attach = &GP4_ARRAY(const PartAttachment, 0x00644538)[i];
    part->AttachPart18 = attach->Part;
    if (attach->Part != kPartCount) {
        Class_005f0548* mesh = self->Parts0164[attach->Part].Model14->Meshes04[0];
        part->AttachObject1c = FindAttachObject(mesh, attach->Object);
        MeshObject* object = ObjectAt(mesh, part->AttachObject1c);
        uint32_t position[3];
        gp4::thiscall_<0x0045b260, int>(object, position, &part->Radius1b4);
        if (!havePositions) {
            uint32_t* row = reinterpret_cast<uint32_t*>(&self->Matrices4368[i][12]);
            row[0] = position[0];
            row[1] = position[1];
            row[2] = position[2];
        }
        if (object->SubsetCount14 != 0) {
            const MeshObjectBounds* bounds = &object->Tables08->Bounds04[object->Index0c];
            for (int k = 0; k < 3; k++) part->Min1b8[k] = bounds->Min14[k];
            for (int k = 0; k < 3; k++) part->Max1c4[k] = bounds->Max20[k];
        }
    } else {
        float centre[3];
        gp4::thiscall_<0x00457f60, void>(part->Model14->Meshes04[0], centre, &part->Radius1b4);  // Mesh_ComputeBoundingSphere
        gp4::thiscall_<0x00458110, void>(part->Model14->Meshes04[0], part->Min1b8, part->Max1c4);
    }
    const uint32_t* local = reinterpret_cast<const uint32_t*>(self->Matrices4368[i]);
    for (int k = 0; k < 16; k++) part->Local1d0[k] = local[k];
}

// Gives every detail level of the body one material of its own for the lights (and the mirrors of level 0).
static void AddLightMaterials(CarModel* self) {
    for (uint32_t level = 0; level < g_detailLevels[g_partKind[0]]; level++) {
        Class_005f0548* mesh = self->Parts0164[0].Model14->Meshes04[level];
        if (mesh == nullptr) continue;
        const int32_t slot = gp4::thiscall_<0x00454550, int32_t>(mesh, 1);
        // The padding goes into the material table too: the original leaves it unwritten (stackfill=0).
        Material material = {};
        for (int k = 0; k < 8; k++) material.Colours04[k] = 1.0f;
        for (int k = 0; k < 4; k++) material.Colour34[k] = 1.0f;
        material.Flag48 = 1;
        material.Flag50 = 1;
        const int32_t index = gp4::thiscall_<0x00450b20, int32_t>(self->Owner0018->Manager04, &material, 0);
        gp4::thiscall_<0x004595b0, void>(mesh, slot, index, 0);
        if (self->RearLight49a8 != kNotFound)
            gp4::thiscall_<0x00459600, void>(mesh, self->RearLight49a8, slot);
        for (int k = 0; k < 4; k++) {
            if (self->BrakeGlow49ac[k] != kNotFound)
                gp4::thiscall_<0x00459600, void>(mesh, self->BrakeGlow49ac[k], slot);
        }
        if (level == 0) {
            if (self->LeftMirror49c4 != kNotFound)
                gp4::thiscall_<0x00459600, void>(mesh, self->LeftMirror49c4, slot);
            if (self->RightMirror49c8 != kNotFound)
                gp4::thiscall_<0x00459600, void>(mesh, self->RightMirror49c8, slot);
        }
    }
}

static void SetUpVisor(CarModel* self) {
    if (self->CockpitVisor49c0 == kNotFound) return;
    const int32_t shader = gp4::cdecl_<0x0045ee70, int32_t>(0x11);  // GetShader
    gp4::thiscall_<0x00457260, void>(self->Parts0164[0].Model14->Meshes04[0], shader, self->CockpitVisor49c0, 1);  // ApplyShaderToObject
    MeshObject* visor = ObjectAt(self->Parts0164[0].Model14->Meshes04[0], self->CockpitVisor49c0);
    visor->Tables08->States00[visor->Index0c].Flags00 |= 4;
    visor = ObjectAt(self->Parts0164[0].Model14->Meshes04[0], self->CockpitVisor49c0);
    MeshObjectShading* shading = &visor->Tables08->Shading14[visor->Index0c];
    shading->Value18 = 0;
    shading->Power10 = 1.0f;
    shading->Strength08 = 0.3f;
    shading->Colour04 = 0x808080;
    shading->Colour0c = 0xffffff;
    shading->Texture14 = g_visorTexture;
}

// Face budgets of every part: 16 steps of detail per level.
static void FillFaceLimits(CarModel* self) {
    for (uint32_t i = 0; i < kPartCount; i++) {
        CarPart* part = &self->Parts0164[i];
        const int32_t levels = static_cast<int32_t>(g_detailLevels[g_partKind[i]]);
        for (int32_t level = 0; level < levels; level++) {
            for (int32_t step = 0; step < 16; step++) {
                if (step != 0 && GP4_ARRAY(uint8_t, 0x00a4d654)[g_partKind[i] * 5 + level] == 0) {
                    part->FaceLimits30[level][step] = part->FaceLimits30[level][0];
                } else {
                    const float scale = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0428)) -
                                                   ext_i32(step) * ext_f32(GP4_GLOBAL(float, 0x005f093c)));
                    const int32_t object = part->AttachPart18 == kPartCount
                                               ? -1 : static_cast<int32_t>(part->AttachObject1c);
                    part->FaceLimits30[level][step] =
                        gp4::thiscall_<0x00485ae0, int32_t>(part->Model14, level, scale, object);
                }
            }
        }
    }
}

// Builds one of the 22 car models: loads its meshes (shared ones with the first car), links its 25 parts to the
// objects of their parents' meshes, looks up the lights, visor and mirrors and loads the driver's textures.
// The spec writes its own part names, kinds and detail counts over the game's tables and gives every .gp4 file one
// image (a GP4MESHBIN with 15 objects; the version 4 keyword, 0x32 of the loader's table 0x0063ef90, is set to
// "MSH4" in both), and always builds the first car (0x00a4d688 = 0).
// FUNCTION: GP4 0x00485c50
uint32_t __fastcall CarModel_Ctor(CarModel* self, void* /*edx*/, TextureOwner* owner, uint32_t number,
                                  const char* /*tyreMaker*/, const char* /*folder*/, uint32_t colour, int32_t car,
                                  int32_t team, int32_t driver) {
    self->Car001c = car;
    self->Team0020 = team;
    self->Driver0024 = driver;
    self->Colour0094 = colour;
    gp4::stdcall_<0x005dbb2e, void>(self->Parts0164, 0x2a0, kPartCount, 0x00485bc0, 0x005ae990);  // vector constructor
    self->Unknown00d4[0] = 0.0f;
    self->Unknown00d4[1] = 1.0f;
    self->Unknown00d4[2] = 0.0f;
    self->Unknown00d4[3] = 0.0f;
    self->Vtable0000 = 0x005f0940;
    self->Owner0018 = owner;
    self->Unknown4a38 = 0;
    self->Unknown4a4c = 0;
    for (int i = 0; i < 4; i++) self->Unknown4a14[i] = 0;
    self->Unknown4a30 = 0;
    self->Unknown4a34 = 0xff;
    for (int i = 0; i < 4; i++) {
        self->Unknown49e4[i] = 0;
        self->Unknown49f4[i] = 0;
    }

    if (g_carModelCount == 0) LoadSharedModels(self, owner);
    g_carModelCount++;

    const char* teamName = GP4_ARRAY(const char, 0x00643ba8) + team * 0x20;
    self->DriverName002c = CopyString(GP4_ARRAY(const char, 0x00643d08) + car * 0x20);
    self->TeamName0028 = CopyString(teamName);
    self->Number00a4 = static_cast<uint8_t>(number);
    g_defaultCarUsed = 0;
    for (uint32_t kind = 0; kind < kModelKinds; kind++) {
        if (g_isSharedKind[kind] == 0)
            gp4::thiscall_<0x00486f60, void>(self, &self->Models0004[kind], kind, team, driver);  // LoadCarRelatedMesh
        else
            self->Models0004[kind] = g_sharedModels[kind];
    }

    // Part 0 is the root, the others are its children in order.
    PartLink* links = GP4_ARRAY(PartLink, 0x006448c0);
    for (uint32_t i = 0; i < kPartCount; i++) {
        SetTranslation(self->Matrices4368[i], 0.0f, 0.0f, 0.0f);
        if (i == 0) {
            links[0].Parent = kPartCount;
            links[0].NextSibling = kPartCount;
            links[0].FirstChild = 1;
        } else {
            links[i].Parent = 0;
            links[i].NextSibling = i == kPartCount - 1 ? kPartCount : i + 1;
            links[i].FirstChild = kPartCount;
        }
    }

    const bool havePositions = ReadPartPositions(self);
    const float* offset = GP4_ARRAY(const float, 0x00644aa0) + self->Team0020 * 2;
    SetTranslation(self->Matrices4368[2], 0.0f, offset[0], offset[1]);
    if (!havePositions) {
        SetTranslation(self->Matrices4368[18], -0.7f, -0.23f, 1.144f);
        SetTranslation(self->Matrices4368[20], 0.7f, -0.23f, 1.144f);
        SetTranslation(self->Matrices4368[24], 0.73f, -0.23f, -1.816f);
        SetTranslation(self->Matrices4368[22], -0.73f, -0.23f, -1.816f);
    }

    for (uint32_t i = 0; i < kPartCount; i++) InitPart(self, i, havePositions);
    gp4::thiscall_<0x004877e0, void>(self);                         // SceneGraph_UpdateDirtyMatrices
    for (uint32_t i = 0; i < kPartCount; i++) {
        CarPart* part = &self->Parts0164[i];
        if (part->AttachPart18 != kPartCount) {
            for (int k = 0; k < 3; k++) part->Offset20[k] = -self->Matrices4368[i][12 + k];
        }
    }

    self->Unknown49d0[0] = 1;
    for (int i = 0; i < 4; i++) self->Unknown49d4[i] = 0;
    for (int i = 0; i < 4; i++) self->Unknown49cc[i] = 0;

    Class_005f0548* body = self->Parts0164[0].Model14->Meshes04[0];
    self->RearLight49a8 = FindObject(body, GP4_ARRAY(const char, 0x00644e34));
    self->BrakeGlow49ac[0] = FindObject(body, GP4_ARRAY(const char, 0x00644e24));
    self->BrakeGlow49ac[1] = FindObject(body, GP4_ARRAY(const char, 0x00644e14));
    self->BrakeGlow49ac[2] = FindObject(body, GP4_ARRAY(const char, 0x00644e04));
    self->BrakeGlow49ac[3] = FindObject(body, GP4_ARRAY(const char, 0x00644df4));
    self->CockpitInsert49bc = FindObject(body, GP4_ARRAY(const char, 0x00644de0));
    self->CockpitVisor49c0 = FindObject(body, GP4_ARRAY(const char, 0x00644dd0));
    self->LeftMirror49c4 = FindObject(body, GP4_ARRAY(const char, 0x00644db8));
    self->RightMirror49c8 = FindObject(body, GP4_ARRAY(const char, 0x00644da0));

    const int32_t mirrorTexture = CockpitMirrorTexture();
    if (mirrorTexture != -1) {
        const int32_t slot = gp4::thiscall_<0x004544c0, int32_t>(body, 1);
        gp4::thiscall_<0x00459290, void>(body, slot, mirrorTexture, 0);
        if (self->LeftMirror49c4 != kNotFound)
            gp4::thiscall_<0x00459530, void>(body, self->LeftMirror49c4, slot, 0);
        if (self->RightMirror49c8 != kNotFound)
            gp4::thiscall_<0x00459530, void>(body, self->RightMirror49c8, slot, 0);
    }

    AddLightMaterials(self);
    SetUpVisor(self);

    // The first detail level that is a single object marks where the body stops having parts.
    for (uint32_t level = 1; level < g_detailLevels[g_partKind[0]]; level++) {
        if (self->Parts0164[0].Model14->Meshes04[level]->group_1b0 == 1)
            GP4_ARRAY(uint8_t, 0x00644374)[g_partKind[0]] = static_cast<uint8_t>(level);
    }

    FillFaceLimits(self);

    gp4::thiscall_<0x0044f5c0, void>(self->Owner0018->Manager04);   // BackupTextureBasePath
    gp4::thiscall_<0x0044f4f0, void>(self->Owner0018->Manager04, GP4_ARRAY(const char, 0x00644eb0));  // SetTextureBasePath
    char name[0x200];
    gp4::cdecl_<0x005db088, int>(name, GP4_ARRAY(const char, 0x00644d94), teamName);
    self->CockpitTexture00b0 = LoadTexture(self, name);
    const int32_t helmet = g_defaultCarUsed != 0 ? 0x12 : static_cast<int32_t>(number & 0xff);
    gp4::cdecl_<0x005db088, int>(name, GP4_ARRAY(const char, 0x00644d84), helmet);
    self->DriverTexture00a8 = LoadTexture(self, name);
    gp4::cdecl_<0x005db088, int>(name, GP4_ARRAY(const char, 0x00644d74), helmet);
    self->DriverTexture00ac = LoadTexture(self, name);
    for (int i = 0; i < 3; i++) {
        self->Unknown00b4[i] = -1;
        self->Unknown00c0[i] = -1;
    }
    gp4::thiscall_<0x0044f5e0, void>(self->Owner0018->Manager04);   // RestoreTextureBasePath
    self->Unknown00cc[0] = -1;
    self->Unknown00cc[1] = -1;
    self->Unknown4b5c = 0;
    self->Unknown4a06 = 0;
    self->Unknown4a04 = 1;
    self->MatricesDirty4a07 = 1;
    self->Unknown4a54 = 1;
    self->Unknown4b60 = 0;
    return reinterpret_cast<uint32_t>(self);
}
GP4_IMPL(0x00485c50, CarModel_Ctor,
         "thiscall(ptr[0x4bb4]:bytes, "
         "ptr[8]:{4:ptr[0x900]:{4:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, "
         "0x38:u32{=0xffffffff}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x14b*4/1:u8{=0x41,0x42}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}, "
         "8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x18:u32{=0,8,0x10,0x20}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x2c:ptr[0x80]:{0*32/4:u32{=0}}@heap, "
         "0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, 0x38:u32{=0xffffffff,0}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x44:u32{=32}, 0x14b*4/1:u8{=0x41,0x42}, "
         "0x457:u8{=0,0x50}, 0x8e8:u32[0..2], 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}}, "
         "u32{=1,2,0x4803,0x90c}, i32, i32, u32, i32[0..21], i32[0..10], i32{=0,1}) -> u32; "
         "gfields={0x00a4d688:u8{=0}, 0x00644294*5/4:u32{=1,2}, 0x006444d0*25/4:u32[0..4], "
         "0x00644538*25/0x24:u32{=0x19,0}, 0x006445a4*22/0x24:u32{=0x19,0,1,2}, 0x00644538:u32{=0x19}, "
         "0x0064453c*25/0x24:u8{=0x6e}, 0x0064453d*25/0x24:u8{=0x20,0x5f}, 0x0064453e*25/0x24:u8{=0x61,0x62,0x63,0x64}, 0x0064453f*25/0x24:u8{=0}, "
         "0x00a4cc48*400/4:f32[-2..2], 0x00a4d5e8:u8{=0,1}, 0x00a4d654*25/1:u8{=0,1}, 0x00a66318:u32{=0,1}, "
         "0x00a4fcc8:ptr[0xd90]:{0xc9c:i32{=-1,0,1}, 0xd7c*2/4:f32[-4..4]}, 0x00a51f9c:ptr[0x10]:{0xc:ptr[0x60]+0x1c:{0x18*3/0x1c:i32{=-1,0,1}}}, "
         "0x009fb3f8*20/4:ptr[0x20]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 4:u8{=1,2}, 5:u8{=1,2}, 0xc:u32{=0x112,0x212}}, "
         "0x0063f058:ptr[8]:{0:u32{=0x3448534d}}, 0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}}; "
         "files={*.gp4!:buf[0xbd0]:{"
         "0:u32{=0x4d345047}, 4:u32{=0x42485345}, 8:u16{=0x4e49}, 0xa:u32{=0x3448534d}, 0xe:u16{=0x4122}, 0x10:u8{=0x22}, 0x11:u32{=1}, 0x15:u32{=0x13}, 0x19:u32{=0x17}, 0x1d:u32{=0x11}, 0x21:u32{=15}, "
         // n_a .. n_d
         "0x4a*32/4:f32[-4..4], 0xf7*32/4:f32[-4..4], 0x1a4*32/4:f32[-4..4], 0x251*32/4:f32[-4..4], "
         "0x25*4/0xad:u32{=0x18}, 0x29:u32{=0x615f6e22}, 0xd6:u32{=0x625f6e22}, 0x183:u32{=0x635f6e22}, 0x230:u32{=0x645f6e22}, 0x2d*4/0xad:u8{=0x22}, "
         "0x2e*4/0xad:u32{=0x23}, 0x32*4/0xad:u32{=0xffffffff}, 0x36*4/0xad:u32{=0x24}, 0x3a*4/0xad:u32{=0xffffffff}, 0x3e*4/0xad:u32{=0x25}, 0x42*4/0xad:u32{=0xffffffff}, "
         "0x46*4/0xad:u32{=0x19}, 0x56*4/0xad:u32{=0x1a}, 0x66*4/0xad:u32{=0x1b}, 0x76*4/0xad:u32{=0x1c}, 0x86*4/0xad:u32{=0x1f}, 0x96*4/0xad:u32{=0x20}, 0x9e*4/0xad:u32{=0x31}, "
         "0xba*4/0xad:u32{=0x30}, 0xbe*4/0xad:u32{=0xffffffff}, 0xc2*4/0xad:u32{=0xffffffff}, 0xca*4/0xad:u32{=0x2c}, 0xce*4/0xad:u32[0..127], "
         // rear_light_on, f_l_brakeglow, f_r_brakeglow, r_l_brakeglow, r_r_brakeglow
         "0x308*32/4:f32[-4..4], 0x3bf*32/4:f32[-4..4], 0x476*32/4:f32[-4..4], 0x52d*32/4:f32[-4..4], 0x5e4*32/4:f32[-4..4], "
         "0x2d9*5/0xb7:u32{=0x18}, 0x2dd:u32{=0x61657222}, 0x2e1:u32{=0x696c5f72}, 0x2e5:u32{=0x5f746867}, 0x2e9:u16{=0x6e6f}, 0x2eb*5/0xb7:u8{=0x22}, "
         "0x394:u32{=0x6c5f6622}, 0x44b:u32{=0x725f6622}, 0x502:u32{=0x6c5f7222}, 0x5b9:u32{=0x725f7222}, 0x398*4/0xb7:u32{=0x6172625f}, 0x39c*4/0xb7:u32{=0x6c67656b}, 0x3a0*4/0xb7:u16{=0x776f}, "
         "0x2e8*5/0xb7:u8{=0x5f,0x78}, 0x2e8:u8{=0x5f,0x5f,0x78}, 0x39f*4/0xb7:u8{=0x6c,0x6c,0x78}, "
         "0x2ec*5/0xb7:u32{=0x23}, 0x2f0*5/0xb7:u32{=0xffffffff}, 0x2f4*5/0xb7:u32{=0x24}, 0x2f8*5/0xb7:u32{=0xffffffff}, 0x2fc*5/0xb7:u32{=0x25}, 0x300*5/0xb7:u32{=0xffffffff}, "
         "0x304*5/0xb7:u32{=0x19}, 0x314*5/0xb7:u32{=0x1a}, 0x324*5/0xb7:u32{=0x1b}, 0x334*5/0xb7:u32{=0x1c}, 0x344*5/0xb7:u32{=0x1f}, 0x354*5/0xb7:u32{=0x20}, 0x35c*5/0xb7:u32{=0x31}, "
         "0x378*5/0xb7:u32{=0x30}, 0x37c*5/0xb7:u32{=0xffffffff}, 0x380*5/0xb7:u32{=0xffffffff}, 0x388*5/0xb7:u32{=0x2c}, 0x38c*5/0xb7:u32[0..127], "
         // z_cockpit_visor
         "0x66c:u32{=0x18}, 0x670:u32{=0x635f7a22}, 0x674:u32{=0x706b636f}, 0x678:u32{=0x765f7469}, 0x67c:u32{=0x726f7369}, 0x680:u8{=0x22}, 0x671:u8{=0x7a,0x7a,0x78}, "
         "0x69d*32/4:f32[-4..4], 0x681:u32{=0x23}, 0x685*3/8:u32{=0xffffffff}, 0x689:u32{=0x24}, 0x691:u32{=0x25}, 0x699:u32{=0x19}, 0x6a9:u32{=0x1a}, 0x6b9:u32{=0x1b}, 0x6c9:u32{=0x1c}, "
         "0x6d9:u32{=0x1f}, 0x6e9:u32{=0x20}, 0x6f1:u32{=0x31}, 0x70d:u32{=0x30}, 0x711*2/4:u32{=0xffffffff}, 0x71d:u32{=0x2c}, 0x721:u32[0..127], "
         // z_cockpit_insert
         "0x725:u32{=0x18}, 0x729:u32{=0x635f7a22}, 0x72d:u32{=0x706b636f}, 0x731:u32{=0x695f7469}, 0x735:u32{=0x7265736e}, 0x739:u16{=0x2274}, 0x72a:u8{=0x7a,0x78}, "
         "0x757*32/4:f32[-4..4], 0x73b:u32{=0x23}, 0x73f*3/8:u32{=0xffffffff}, 0x743:u32{=0x24}, 0x74b:u32{=0x25}, 0x753:u32{=0x19}, 0x763:u32{=0x1a}, 0x773:u32{=0x1b}, 0x783:u32{=0x1c}, "
         "0x793:u32{=0x1f}, 0x7a3:u32{=0x20}, 0x7ab:u32{=0x31}, 0x7c7:u32{=0x30}, 0x7cb*2/4:u32{=0xffffffff}, 0x7d7:u32{=0x2c}, 0x7db:u32[0..127], "
         // z_cockpit_left_mirror
         "0x7df:u32{=0x18}, 0x7e3:u32{=0x635f7a22}, 0x7e7:u32{=0x706b636f}, 0x7eb:u32{=0x6c5f7469}, 0x7ef:u32{=0x5f746665}, 0x7f3:u32{=0x7272696d}, 0x7f7:u16{=0x726f}, 0x7f9:u8{=0x22}, 0x7e4:u8{=0x7a,0x7a,0x78}, "
         "0x816*32/4:f32[-4..4], 0x7fa:u32{=0x23}, 0x7fe*3/8:u32{=0xffffffff}, 0x802:u32{=0x24}, 0x80a:u32{=0x25}, 0x812:u32{=0x19}, 0x822:u32{=0x1a}, 0x832:u32{=0x1b}, 0x842:u32{=0x1c}, "
         "0x852:u32{=0x1f}, 0x862:u32{=0x20}, 0x86a:u32{=0x31}, 0x886:u32{=0x30}, 0x88a*2/4:u32{=0xffffffff}, 0x896:u32{=0x2c}, 0x89a:u32[0..127], "
         // z_cockpit_right_mirror
         "0x89e:u32{=0x18}, 0x8a2:u32{=0x635f7a22}, 0x8a6:u32{=0x706b636f}, 0x8aa:u32{=0x725f7469}, 0x8ae:u32{=0x74686769}, 0x8b2:u32{=0x72696d5f}, 0x8b6:u32{=0x22726f72}, 0x8a3:u8{=0x7a,0x7a,0x78}, "
         "0x8d6*32/4:f32[-4..4], 0x8ba:u32{=0x23}, 0x8be*3/8:u32{=0xffffffff}, 0x8c2:u32{=0x24}, 0x8ca:u32{=0x25}, 0x8d2:u32{=0x19}, 0x8e2:u32{=0x1a}, 0x8f2:u32{=0x1b}, 0x902:u32{=0x1c}, "
         "0x912:u32{=0x1f}, 0x922:u32{=0x20}, 0x92a:u32{=0x31}, 0x946:u32{=0x30}, 0x94a*2/4:u32{=0xffffffff}, 0x956:u32{=0x2c}, 0x95a:u32[0..127], "
         // left_mirror_glass
         "0x95e:u32{=0x18}, 0x962:u32{=0x66656c22}, 0x966:u32{=0x696d5f74}, 0x96a:u32{=0x726f7272}, 0x96e:u32{=0x616c675f}, 0x972:u16{=0x7373}, 0x974:u8{=0x22}, "
         "0x991*32/4:f32[-4..4], 0x975:u32{=0x23}, 0x979*3/8:u32{=0xffffffff}, 0x97d:u32{=0x24}, 0x985:u32{=0x25}, 0x98d:u32{=0x19}, 0x99d:u32{=0x1a}, 0x9ad:u32{=0x1b}, 0x9bd:u32{=0x1c}, "
         "0x9cd:u32{=0x1f}, 0x9dd:u32{=0x20}, 0x9e5:u32{=0x31}, 0xa01:u32{=0x30}, 0xa05*2/4:u32{=0xffffffff}, 0xa11:u32{=0x2c}, 0xa15:u32[0..127], "
         // right_mirror_glass
         "0xa19:u32{=0x18}, 0xa1d:u32{=0x67697222}, 0xa21:u32{=0x6d5f7468}, 0xa25:u32{=0x6f727269}, 0xa29:u32{=0x6c675f72}, 0xa2d:u32{=0x22737361}, "
         "0xa4d*32/4:f32[-4..4], 0xa31:u32{=0x23}, 0xa35*3/8:u32{=0xffffffff}, 0xa39:u32{=0x24}, 0xa41:u32{=0x25}, 0xa49:u32{=0x19}, 0xa59:u32{=0x1a}, 0xa69:u32{=0x1b}, 0xa79:u32{=0x1c}, "
         "0xa89:u32{=0x1f}, 0xa99:u32{=0x20}, 0xaa1:u32{=0x31}, 0xabd:u32{=0x30}, 0xac1*2/4:u32{=0xffffffff}, 0xacd:u32{=0x2c}, 0xad1:u32[0..127], "
         // textures glass.tga and Driver1_2.tga, no materials
         "0xad5:u32{=0x22}, 0xad9:u32{=1}, 0xadd:u32{=0x11}, 0xae1:u32{=2}, 0xae5:u32{=0x616c6722}, 0xae9:u32{=0x742e7373}, 0xaed:u16{=0x6167}, 0xaef:u8{=0x22}, "
         "0xaf0:u32{=0x69724422}, 0xaf4:u32{=0x31726576}, 0xaf8:u32{=0x742e325f}, 0xafc:u16{=0x6167}, 0xafe:u8{=0x22}, 0xaff:u32{=0x22}, "
         "0xb03:u32{=2}, 0xb07:u32{=0x11}, 0xb0b:u32{=0}, 0xb0f:u32{=0x22}, "
         // one part: no vertices, so no Direct3D mesh; five subsets; the first two objects own one each
         "0xb13:u32{=0x28}, 0xb17:u32[0..400], 0xb1b:u32{=0}, 0xb1f:u32{=0,1,2,3}, 0xb23:u32{=0}, 0xb27:u32{=1}, "
         "0xb2b:u32{=0x16}, 0xb2f:u32{=0x11}, 0xb33:u32{=5}, 0xb37*5/0x14:u32[0..50], 0xb3b*5/0x14:u32[0..80], 0xb3f*5/0x14:u32[0..14], 0xb43*5/0x14:u32{=0,0xffffffff}, 0xb47*5/0x14:u32{=0,1}, 0xb9b:u32{=0x22}, "
         "0xb9f:u32{=0x21}, 0xba3:u32{=0x11}, 0xba7:u32{=2}, 0xbab:u32{=0}, 0xbaf:u32{=1}, 0xbb3:u32{=0}, 0xbb7:u32{=1}, 0xbbb:u32{=1}, 0xbbf:u32{=1}, 0xbc3:u32{=0x22}, 0xbc7*2/4:u32{=0xffffffff}}, "
         "*.ct:buf[0x114]:{0*69/4:f32[-4..4]}, *!:empty}; "
         "stackfill=0; comfail=off; maxinsn=8000000; wall=3600")
