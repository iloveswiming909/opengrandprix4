#include <gp4/gp4.h>
#include <gp4/types/Class_005f0548.h>

const uint32_t kNotFound = 0xffffffffu;

enum CarMeshKind : uint8_t {
    kKindFrontWheel = 0,
    kKindRearWheel = 1,
    kKindDriver = 2,
    kKindCockpit = 3,
    kKindBody = 4,
};

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct MeshObjectState { uint32_t Flags00; uint8_t Unknown04[0x10]; };
struct MeshObjectMatrix {
    uint8_t Unknown00[0x4c];
    float World4c[16];
    float* RootWorld8c;
    uint8_t Unknown90[4];
};
struct MeshObjectShading {
    uint32_t Shader00;
    uint32_t Colour04;
    uint32_t Strength08;
    uint32_t Colour0c;
    float Power10;
    uint32_t Texture14;
    uint32_t Value18;
    uint8_t Unknown1c[8];
};
struct MeshObjectName { char Name00[0x88]; };
struct MeshObjectTables {
    MeshObjectState* States00;
    uint8_t Unknown04[4];
    MeshObjectMatrix* Matrices08;
    uint8_t Unknown0c[8];
    MeshObjectShading* Shading14;
    MeshObjectName* Names18;
};
struct MeshObject {
    uint8_t Unknown00[8];
    MeshObjectTables* Tables08;
    uint32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct TextureManager {
    uint8_t Unknown000[0x18];
    uint32_t SizeFlags018;           // 0, 8, 0x10, 0x20: full to smallest textures
    uint8_t Unknown01c[0x10];
    Class_005f0548** Meshes02c;
    uint8_t Unknown030[0x427];
    char NamePrefix457[0x80];
    char NameSuffix4d7[0x10];
};
struct TextureOwner { uint8_t Unknown00[4]; TextureManager* Manager04; };
// One kind of model (body, wheel, ...) with a mesh per detail level.
struct CarMeshSet {
    uint8_t Kind00;
    uint8_t Unknown01[3];
    Class_005f0548* Meshes04[5];
    int32_t MeshIndex18[5];
    int32_t LightMapA2c[5];
    int32_t LightMapB40[5];
    int32_t Textures54[5][3];
};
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
static_assert(sizeof(Material) == 0x54, "material record");
static_assert(sizeof(CarMeshSet) == 0x90, "mesh set");

#define g_visorTexture GP4_GLOBAL(uint32_t, 0x00644274)
#define g_visorObject GP4_GLOBAL(uint32_t, 0x0064427c)
#define g_leftMirrorObject GP4_GLOBAL(uint32_t, 0x00644280)
#define g_rightMirrorObject GP4_GLOBAL(uint32_t, 0x00644284)
#define g_mirrorTexture GP4_GLOBAL(int32_t, 0x00644288)
#define g_specularShader GP4_GLOBAL(uint8_t, 0x00a4d5e8)
#define g_cockpitMesh GP4_GLOBAL(Class_005f0548*, 0x00a4d5ec)
#define g_highResTextures GP4_GLOBAL(uint32_t, 0x00a66318)

static void CopyText(char* out, const char* text) {
    char c;
    do {
        c = *text++;
        *out++ = c;
    } while (c != 0);
}

static MeshObject* ObjectAt(const Class_005f0548* mesh, uint32_t index) {
    return index < mesh->group_1b0 ? static_cast<MeshObject*>(mesh->object_1b4) + index : nullptr;
}

static MeshObjectShading* ShadingOf(const MeshObject* object) {
    return &object->Tables08->Shading14[object->Index0c];
}

static uint32_t FindObject(Class_005f0548* mesh, const char* name) {       // GetObjectIndexByName
    return gp4::thiscall_<0x00457200, uint32_t>(mesh, name);
}

static int32_t FindTexture(Class_005f0548* mesh, const char* name) {
    return gp4::thiscall_<0x00459330, int32_t>(mesh, name);
}

static void ApplyShader(Class_005f0548* mesh, int32_t shader, uint32_t object) {
    const uint32_t handle = gp4::cdecl_<0x0045ee70, uint32_t>(shader);     // GetShader
    gp4::thiscall_<0x00457260, int32_t>(mesh, handle, object, 1);          // ApplyShaderToObject
}

static int32_t BodyShader() { return g_specularShader != 0 ? 0x12 : 0xd; }

// Loads the mesh with the texture names prefixed (one size larger, or "HI_" at full size) for detailed bodies.
static void LoadMeshFile(Class_005f0548* mesh, TextureOwner* owner, const char* path, bool detailed) {
    TextureManager* manager = owner->Manager04;
    char prefix[16] = {};
    prefix[0] = GP4_GLOBAL(char, 0x009fb2d4);
    char suffix[4];
    *reinterpret_cast<uint32_t*>(suffix) = GP4_GLOBAL(uint32_t, 0x00644d70);   // "TEX"
    const uint32_t savedSize = manager->SizeFlags018;
    if (detailed) {
        uint32_t size = savedSize;
        if (g_highResTextures != 0) {
            switch (savedSize) {
            case 0: CopyText(prefix, GP4_ARRAY(const char, 0x00644d6c)); break;    // "HI_"
            case 8: size = 0; break;
            case 0x10: size = 8; break;
            case 0x20: size = 0x10; break;
            }
        }
        manager->SizeFlags018 = size & 0x38;
    }
    gp4::thiscall_<0x0044f450, void>(owner->Manager04);                    // push the current prefix and suffix
    CopyText(owner->Manager04->NamePrefix457, prefix);
    CopyText(owner->Manager04->NameSuffix4d7, suffix);
    if ((gp4::thiscall_<0x004569d0, int32_t>(mesh, path, 0) & 0xff) == 0) {    // LoadGP4MeshFile
        const OutputDebugStringA_t outputDebugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
        outputDebugString(GP4_ARRAY(const char, 0x00644d44));              // ERROR :: Failed to load car mesh :: [
        outputDebugString(path);
        outputDebugString(GP4_ARRAY(const char, 0x00644d40));
    }
    gp4::thiscall_<0x0044f4a0, void>(owner->Manager04);                    // pop them
    owner->Manager04->SizeFlags018 = savedSize & 0x38;
}

static void ReplaceBlanksInNames(const Class_005f0548* mesh) {
    for (uint32_t i = mesh->group_1b0; i != 0;) {
        i--;
        const MeshObject* object = ObjectAt(mesh, i);
        if (object == nullptr) continue;
        char* blank;
        while ((blank = gp4::cdecl_<0x005db7d0, char*>(object->Tables08->Names18[object->Index0c].Name00, ' ')) != nullptr)
            *blank = '_';                                                   // strchr
    }
}

static void ResetShading(const Class_005f0548* mesh) {
    for (int32_t i = 0; i < static_cast<int32_t>(mesh->group_1b0); i++) {
        if (g_specularShader != 0) {
            MeshObjectShading* shading = ShadingOf(ObjectAt(mesh, i));
            shading->Colour0c = 0xffffffff;
            shading->Strength08 = 0xffffffff;
            shading->Colour04 = 0xffffffff;
        } else {
            ShadingOf(ObjectAt(mesh, i))->Strength08 = 0xffffffff;
        }
    }
}

// Gives all objects the matrix of the root object.
static void AttachToRoot(Class_005f0548* mesh) {
    mesh->field_1f8 = 1;
    if (mesh->object_1b4 == nullptr) return;
    const MeshObject* objects = static_cast<const MeshObject*>(mesh->object_1b4);
    for (uint32_t i = 0; i < mesh->group_1b0; i++) {
        const MeshObject* root = &objects[mesh->field_1fc];
        objects[i].Tables08->Matrices08[objects[i].Index0c].RootWorld8c =
            root->Tables08->Matrices08[root->Index0c].World4c;
    }
    const MeshObject* root = &objects[mesh->field_1fc];
    root->Tables08->States00[root->Index0c].Flags00 |= 1;
}

// Hides a mirror glass and gives it the mirror material and shader. Returns the object, -1 without one.
static uint32_t SetUpMirror(Class_005f0548* mesh, uint32_t object, int32_t material) {
    if (object != kNotFound) {
        gp4::thiscall_<0x00457660, void>(mesh, 0, object);                 // SetObjectVisible
        gp4::thiscall_<0x00459600, void>(mesh, object, material);
        ApplyShader(mesh, 0x10, object);
    }
    return object;
}

static void SetUpCockpit(Class_005f0548* mesh, TextureOwner* owner, const int32_t* glassTexture) {
    const int32_t slot = gp4::thiscall_<0x00454550, int32_t>(mesh, 1);
    // The padding goes into the material table too: the original leaves it unwritten (stackfill=0).
    Material material = {};
    material.Key00 = 1;
    for (int k = 0; k < 8; k++) material.Colours04[k] = 1.0f;
    for (int k = 0; k < 4; k++) material.Colour34[k] = 1.0f;
    material.Flag48 = 1;
    const int32_t index = gp4::thiscall_<0x00450b20, int32_t>(owner->Manager04, &material, 0);
    gp4::thiscall_<0x004595b0, void>(mesh, slot, index, 0);

    g_leftMirrorObject = FindObject(mesh, GP4_ARRAY(const char, 0x00644c64));
    SetUpMirror(mesh, g_leftMirrorObject, slot);
    g_rightMirrorObject = FindObject(mesh, GP4_ARRAY(const char, 0x00644c50));
    SetUpMirror(mesh, g_rightMirrorObject, slot);
    g_cockpitMesh = mesh;
    g_mirrorTexture = *glassTexture;
    gp4::cdecl_<0x00485080, void>();                                       // SetCockpitMirrorShaderParameters
}

// Loads one detail level of one kind of car model and sets up its shaders: tyres and tread, driver and visor, cockpit
// and mirrors, or body. `detailed` picks the mesh mode; bodies also take larger textures when 0x00a66318 is set.
// The spec's cockpit meshes always have both mirrors: the original faults without them (0x00485080).
// FUNCTION: GP4 0x004851d0
void __fastcall FUN_004851d0(CarMeshSet* self, void* /*edx*/, TextureOwner* owner, const char* path, uint32_t kindArg,
                             int32_t level, uint8_t detailed) {
    const uint8_t kind = static_cast<uint8_t>(kindArg);
    self->Kind00 = kind;
    const int32_t index = gp4::thiscall_<0x00450cb0, int32_t>(owner->Manager04, 0, detailed != 0 ? 1 : 0);  // AllocateMesh
    self->MeshIndex18[level] = index;
    Class_005f0548* mesh = index == -1 ? nullptr : owner->Manager04->Meshes02c[index];
    self->Meshes04[level] = mesh;
    mesh->values_22c[0] = 1;
    mesh->values_22c[1] = 1;
    mesh->values_22c[2] = 1;
    mesh->values_22c[3] = 0;
    mesh->scale_224 = 4.0f;
    mesh->field_220 = 0;
    mesh->field_228 = 0;

    const bool isBody = kind > kKindCockpit;
    // The callback that picks the vertex format and shader of a part.
    mesh->field_1a8 = kind == kKindFrontWheel || kind == kKindRearWheel ? 0x004851a0 : 0x00485160;
    LoadMeshFile(mesh, owner, path, isBody);
    ReplaceBlanksInNames(mesh);
    gp4::thiscall_<0x00457810, uint32_t>(mesh, 1, -1);                     // PrepareMesh

    if (isBody || kind == kKindCockpit || kind == kKindDriver) {
        ResetShading(mesh);
        if (kind == kKindDriver) {
            g_visorObject = FindObject(mesh, GP4_ARRAY(const char, 0x00644d38));   // "VISOR"
            if (g_visorObject != kNotFound) {
                MeshObjectShading* visor = ShadingOf(ObjectAt(mesh, g_visorObject));
                visor->Value18 = 0;
                visor->Colour04 = 0;
                visor->Strength08 = 0x3f266666;                            // 0.65f
                visor->Power10 = 0.75f;
                visor->Colour0c = 0xffe000;
                visor->Texture14 = g_visorTexture;
            }
        }
    }

    const char* lightMapA = GP4_ARRAY(const char, 0x00644d00);             // "CarLightMapCH2"
    const char* lightMapB = GP4_ARRAY(const char, 0x00644cf0);             // "CarLightMapCH3"
    if (isBody && g_highResTextures != 0) {
        lightMapA = GP4_ARRAY(const char, 0x00644d24);                     // "HI_CarLightMapCH2"
        lightMapB = GP4_ARRAY(const char, 0x00644d10);                     // "HI_CarLightMapCH3"
    }
    self->LightMapA2c[level] = FindTexture(mesh, lightMapA);
    self->LightMapB40[level] = FindTexture(mesh, lightMapB);

    int32_t* textures = self->Textures54[level];
    textures[0] = -1;
    textures[1] = -1;
    textures[2] = -1;
    switch (kind) {
    case kKindFrontWheel:
    case kKindRearWheel:
        textures[0] = FindTexture(mesh, GP4_ARRAY(const char, 0x00644cd8));    // "Wheel_Michelin_0.tga"
        textures[1] = FindTexture(mesh, GP4_ARRAY(const char, 0x00644cb8));    // "Michelin_tread_0_right_0.tga"
        ApplyShader(mesh, 0xe, kNotFound);
        break;
    case kKindDriver:
        textures[0] = FindTexture(mesh, GP4_ARRAY(const char, 0x00644ca8));    // "Driver1_1.tga"
        textures[1] = FindTexture(mesh, GP4_ARRAY(const char, 0x00644c98));    // "Driver1_2.tga"
        ApplyShader(mesh, BodyShader(), kNotFound);
        ApplyShader(mesh, 0x11, FindObject(mesh, GP4_ARRAY(const char, 0x00644d38)));
        AttachToRoot(mesh);
        break;
    case kKindCockpit:
        textures[0] = FindTexture(mesh, GP4_ARRAY(const char, 0x00644c84));    // "cpt_jor_art2.tga"
        textures[1] = FindTexture(mesh, GP4_ARRAY(const char, 0x00644c78));    // "glass.tga"
        ApplyShader(mesh, BodyShader(), kNotFound);
        SetUpCockpit(mesh, owner, &textures[1]);
        AttachToRoot(mesh);
        break;
    case kKindBody:
        textures[0] = FindTexture(mesh, GP4_ARRAY(const char, 0x00644c44));    // "mclaren.bmp"
        ApplyShader(mesh, BodyShader(), kNotFound);
        AttachToRoot(mesh);
        break;
    default:
        ApplyShader(mesh, BodyShader(), kNotFound);
        break;
    }
}
// The file a.gp4 holds a whole mesh with one part; b.gp4 has no parts and a wrong material section, so its load fails
// after the objects. The version 4 keyword (0x32 of the loader's table 0x0063ef90) is set to "MSH4" in both.
GP4_IMPL(0x004851d0, FUN_004851d0,
         "thiscall(ptr[0xc4]:bytes, "
         "ptr[8]:{4:ptr[0x900]:{4:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, "
         "0x38:u32{=0xffffffff}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x14b*4/1:u8{=0x41,0x42}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}, "
         "8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x18:u32{=0,8,0x10,0x20,0x28,0x47}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x2c:ptr[0x80]:{0*32/4:u32{=0}}@heap, "
         "0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, 0x38:u32{=0xffffffff,0}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x44:u32{=32}, 0x14b*4/1:u8{=0x41,0x42}, "
         "0x457*2/1:u8{=0,0x50}, 0x4d7*2/1:u8{=0,0x51}, 0x8e8:u32[0..2], 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}}, "
         "ptr[0x10]:{0:u8{=0x61,0x61,0x61,0x62}, 1:u32{=0x3470672e}}, u32{=0,1,2,3,3,4,4,5}, i32[0..4], u32{=0,1,0x100}) -> void; "
         "gfields={0x00a4d5e8:u8{=0,1}, 0x00a66318:u32{=0,1}, 0x00644274:u32, 0x00a4fcc8:ptr[0xd90]:{0xd7c*2/4:f32[-4..4]}, "
         "0x009fb3f8*20/4:ptr[0x20]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 4:u8{=1,2}, 5:u8{=1,2}, 0xc:u32{=0x112,0x212}}, "
         "0x0063f058:ptr[8]:{0:u32{=0x3448534d}}, 0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}}; "
         "files={a.gp4!:buf[0x444]:{"
         "0:u32{=0x4d345047}, 4:u32{=0x42485345}, 8:u16{=0x4e49}, 0xa:u32{=0x3448534d}, 0xe:u16{=0x4122}, 0x10:u8{=0x22}, 0x11:u32{=1}, 0x15:u32{=0x13}, 0x19:u32{=0x17}, 0x1d:u32{=0x11}, 0x21:u32{=4}, "
         // the objects n a (with a blank), VISOR, left_mirror_glass and right_mirror_glass
         "0x25:u32{=0x18}, 0x29:u32{=0x61206e22}, 0x2d:u8{=0x22}, "
         "0x4a*32/4:f32[-4..4], 0x2e:u32{=0x23}, 0x32*3/8:u32{=0xffffffff}, 0x36:u32{=0x24}, 0x3e:u32{=0x25}, 0x46:u32{=0x19}, 0x56:u32{=0x1a}, 0x66:u32{=0x1b}, 0x76:u32{=0x1c}, "
         "0x86:u32{=0x1f}, 0x96:u32{=0x20}, 0x9e:u32{=0x31}, 0xba:u32{=0x30}, 0xbe*2/4:u32{=0xffffffff}, 0xca:u32{=0x2c}, 0xce:u32[0..127], "
         "0xd2:u32{=0x18}, 0xd6:u32{=0x53495622}, 0xda:u16{=0x524f}, 0xdc:u8{=0x22}, 0xd7:u8{=0x56,0x56,0x78}, "
         "0xf9*32/4:f32[-4..4], 0xdd:u32{=0x23}, 0xe1*3/8:u32{=0xffffffff}, 0xe5:u32{=0x24}, 0xed:u32{=0x25}, 0xf5:u32{=0x19}, 0x105:u32{=0x1a}, 0x115:u32{=0x1b}, 0x125:u32{=0x1c}, "
         "0x135:u32{=0x1f}, 0x145:u32{=0x20}, 0x14d:u32{=0x31}, 0x169:u32{=0x30}, 0x16d*2/4:u32{=0xffffffff}, 0x179:u32{=0x2c}, 0x17d:u32[0..127], "
         "0x181:u32{=0x18}, 0x185:u32{=0x66656c22}, 0x189:u32{=0x696d5f74}, 0x18d:u32{=0x726f7272}, 0x191:u32{=0x616c675f}, 0x195:u16{=0x7373}, 0x197:u8{=0x22}, "
         "0x1b4*32/4:f32[-4..4], 0x198:u32{=0x23}, 0x19c*3/8:u32{=0xffffffff}, 0x1a0:u32{=0x24}, 0x1a8:u32{=0x25}, 0x1b0:u32{=0x19}, 0x1c0:u32{=0x1a}, 0x1d0:u32{=0x1b}, 0x1e0:u32{=0x1c}, "
         "0x1f0:u32{=0x1f}, 0x200:u32{=0x20}, 0x208:u32{=0x31}, 0x224:u32{=0x30}, 0x228*2/4:u32{=0xffffffff}, 0x234:u32{=0x2c}, 0x238:u32[0..127], "
         "0x23c:u32{=0x18}, 0x240:u32{=0x67697222}, 0x244:u32{=0x6d5f7468}, 0x248:u32{=0x6f727269}, 0x24c:u32{=0x6c675f72}, 0x250:u32{=0x22737361}, "
         "0x270*32/4:f32[-4..4], 0x254:u32{=0x23}, 0x258*3/8:u32{=0xffffffff}, 0x25c:u32{=0x24}, 0x264:u32{=0x25}, 0x26c:u32{=0x19}, 0x27c:u32{=0x1a}, 0x28c:u32{=0x1b}, 0x29c:u32{=0x1c}, "
         "0x2ac:u32{=0x1f}, 0x2bc:u32{=0x20}, 0x2c4:u32{=0x31}, 0x2e0:u32{=0x30}, 0x2e4*2/4:u32{=0xffffffff}, 0x2f0:u32{=0x2c}, 0x2f4:u32[0..127], 0x2f8:u32{=0x22}, "
         // the textures glass.tga, Driver1_2.tga, Wheel_Michelin_0.tga, CarLightMapCH2.tga or CH3 and mclaren.bmp, no materials
         "0x2fc:u32{=1}, 0x300:u32{=0x11}, 0x304:u32{=5}, 0x308:u32{=0x616c6722}, 0x30c:u32{=0x742e7373}, 0x310:u16{=0x6167}, 0x312:u8{=0x22}, "
         "0x313:u32{=0x69724422}, 0x317:u32{=0x31726576}, 0x31b:u32{=0x742e325f}, 0x31f:u16{=0x6167}, 0x321:u8{=0x22}, "
         "0x322:u32{=0x65685722}, 0x326:u32{=0x4d5f6c65}, 0x32a:u32{=0x65686369}, 0x32e:u32{=0x5f6e696c}, 0x332:u32{=0x67742e30}, 0x336:u16{=0x2261}, "
         "0x338:u32{=0x72614322}, 0x33c:u32{=0x6867694c}, 0x340:u32{=0x70614d74}, 0x344:u32{=0x2e334843,0x2e324843}, 0x348:u32{=0x22616774}, "
         "0x34c:u32{=0x6c636d22}, 0x350:u32{=0x6e657261}, 0x354:u32{=0x706d622e}, 0x358:u8{=0x22}, 0x359:u32{=0x22}, "
         "0x35d:u32{=2}, 0x361:u32{=0x11}, 0x365:u32{=0}, 0x369:u32{=0x22}, "
         // one part without vertices; every object owns one of its five subsets
         "0x36d:u32{=0x28}, 0x371:u32[0..400], 0x375:u32{=0}, 0x379:u32{=0,1,2,3}, 0x37d:u32{=0}, 0x381:u32{=1}, 0x385:u32{=0x16}, 0x389:u32{=0x11}, 0x38d:u32{=5}, "
         "0x391*5/0x14:u32[0..50], 0x395*5/0x14:u32[0..80], 0x399*5/0x14:u32[0..14], 0x39d*5/0x14:u32{=0,0xffffffff}, 0x3a1*5/0x14:u32{=0,1}, 0x3f5:u32{=0x22}, "
         "0x3f9:u32{=0x21}, 0x3fd:u32{=0x11}, 0x401:u32{=4}, 0x409*4/12:u32{=1}, 0x411*2/8:u32{=1}, 0x41d*2/8:u32{=2}, 0x429*2/8:u32{=3}, 0x435:u32{=0x22}, 0x439*2/4:u32{=0xffffffff}}, "
         // only the two mirrors, no part, and a wrong section after the textures
         "b.gp4!:buf[0x1b8]:{"
         "0:u32{=0x4d345047}, 4:u32{=0x42485345}, 8:u16{=0x4e49}, 0xa:u32{=0x3448534d}, 0xe:u16{=0x4122}, 0x10:u8{=0x22}, 0x15:u32{=0x13}, 0x19:u32{=0x17}, 0x1d:u32{=0x11}, 0x21:u32{=2}, "
         "0x25:u32{=0x18}, 0x29:u32{=0x66656c22}, 0x2d:u32{=0x696d5f74}, 0x31:u32{=0x726f7272}, 0x35:u32{=0x616c675f}, 0x39:u16{=0x7373}, 0x3b:u8{=0x22}, "
         "0x58*32/4:f32[-4..4], 0x3c:u32{=0x23}, 0x40*3/8:u32{=0xffffffff}, 0x44:u32{=0x24}, 0x4c:u32{=0x25}, 0x54:u32{=0x19}, 0x64:u32{=0x1a}, 0x74:u32{=0x1b}, 0x84:u32{=0x1c}, "
         "0x94:u32{=0x1f}, 0xa4:u32{=0x20}, 0xac:u32{=0x31}, 0xc8:u32{=0x30}, 0xcc*2/4:u32{=0xffffffff}, 0xd8:u32{=0x2c}, 0xdc:u32[0..127], "
         "0xe0:u32{=0x18}, 0xe4:u32{=0x67697222}, 0xe8:u32{=0x6d5f7468}, 0xec:u32{=0x6f727269}, 0xf0:u32{=0x6c675f72}, 0xf4:u32{=0x22737361}, "
         "0x114*32/4:f32[-4..4], 0xf8:u32{=0x23}, 0xfc*3/8:u32{=0xffffffff}, 0x100:u32{=0x24}, 0x108:u32{=0x25}, 0x110:u32{=0x19}, 0x120:u32{=0x1a}, 0x130:u32{=0x1b}, 0x140:u32{=0x1c}, "
         "0x150:u32{=0x1f}, 0x160:u32{=0x20}, 0x168:u32{=0x31}, 0x184:u32{=0x30}, 0x188*2/4:u32{=0xffffffff}, 0x194:u32{=0x2c}, 0x198:u32[0..127], 0x19c:u32{=0x22}, "
         "0x1a0:u32{=1}, 0x1a4:u32{=0x11}, 0x1ac:u32{=0x22}, 0x1b0:u32{=1}}, *!:empty}; "
         "stackfill=0; comfail=off; maxinsn=8000000; wall=3600")
