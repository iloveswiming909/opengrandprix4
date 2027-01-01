#include <gp4/gp4.h>

const uint32_t kMaxFlashAreas = 0x200;
const uint32_t kMaxObjectTextures = 100;
const uint32_t kMaxFrames = 15;
const int32_t kCrowdFrames = 8;
const uint32_t kShareByName = 2;           // GetTextureIndex: reuse a loaded texture of the same name
const uint32_t kUseDefault = 0x7fffffff;

#pragma pack(push, 1)
struct Vec3_0046cb30 {
    float X, Y, Z;
};
struct TextureSlot_0046cb30 {              // 0x4c bytes
    uint32_t RefCount00;
    char* Name04;
    uint8_t Unknown08[0x44];
};
struct TextureManager_0046cb30 {
    uint8_t Unknown00[0x24];
    TextureSlot_0046cb30* Slots24;
};
struct RenderEngine_0046cb30 {
    uint8_t Unknown00[4];
    TextureManager_0046cb30* Manager04;
};
struct ObjectBounds_0046cb30 {             // 0x3c bytes
    uint8_t Unknown00[0x14];
    Vec3_0046cb30 Box14;
    Vec3_0046cb30 Box20;
    uint8_t Unknown2c[0x10];
};
struct ObjectName_0046cb30 {
    char Text[0x88];
};
struct ObjectTable_0046cb30 {
    uint8_t Unknown00[4];
    ObjectBounds_0046cb30* Bounds04;
    uint8_t Unknown08[0x10];
    ObjectName_0046cb30* Names18;
};
struct MeshObject_0046cb30 {               // 0x34 bytes
    uint8_t Unknown00[8];
    ObjectTable_0046cb30* Table08;
    int32_t Index0c;
    uint8_t Unknown10[4];
    int32_t HasBounds14;
    uint8_t Unknown18[0x1c];
};
struct Mesh_0046cb30 {
    uint8_t Unknown00[0x1ac];
    RenderEngine_0046cb30* Engine1ac;
    uint32_t ObjectCount1b0;
    MeshObject_0046cb30* Objects1b4;
    uint8_t Unknown1b8[0x54];
    int32_t* MaterialTextures20c;
};
struct AnimFrame_0046cb30 {
    int32_t Texture00;
    char Name04[0x20];
};
struct AnimState_0046cb30 {
    float Unknown00[3];
    uint32_t Step0c;
    float Unknown10;
};
struct CAnim_0046cb30 {
    uint32_t FrameCount00;
    int32_t SequenceLength04;
    AnimFrame_0046cb30 Frames08[15];
    Mesh_0046cb30* Mesh224;
    AnimState_0046cb30 States228[15];
    uint8_t Active354;
    uint8_t Mode355;
    uint8_t Unknown356[2];
    int32_t Sequence358[15];
};
struct ObjectTexture_0046cb30 {
    int32_t Material00;                    // index in the mesh's material textures
    uint32_t Anim04;
    uint32_t Frame08;
};
struct FlashArea_0046cb30 {                // where the crowd's camera flashes appear
    Vec3_0046cb30 Centre00;
    Vec3_0046cb30 Box0c;
    Vec3_0046cb30 Box18;
    Vec3_0046cb30 Extent24;
    float Radius30;
    uint8_t FromMesh34;
    uint8_t Unknown35[3];
};
struct CrowdManager_0046cb30 {
    void* Flashes00;
    CAnim_0046cb30* Anims04[20];
    uint8_t AnimMode54;
    uint8_t LowDetail55;
    uint8_t Ready56;
    uint8_t Unknown57;
    uint32_t AnimCount58;
    uint8_t Unknown5c[4];
    uint32_t ObjectTextureCount60;
    ObjectTexture_0046cb30 ObjectTextures64[100];
    Mesh_0046cb30* Mesh514;
    uint8_t Unknown518[8];
    uint32_t FlashAreaCount520;
    FlashArea_0046cb30 FlashAreas524[0x200];
    uint32_t Unknown7524;
};
struct TrackName_0046cb30 {
    char Text[0x18];
};
#pragma pack(pop)
static_assert(sizeof(TextureSlot_0046cb30) == 0x4c, "texture slot stride");
static_assert(sizeof(ObjectBounds_0046cb30) == 0x3c, "bounds stride");
static_assert(sizeof(MeshObject_0046cb30) == 0x34, "object stride");
static_assert(sizeof(CAnim_0046cb30) == 0x394, "CAnim size");
static_assert(sizeof(FlashArea_0046cb30) == 0x38, "flash area stride");
static_assert(sizeof(CrowdManager_0046cb30) == 0x7528, "manager size");

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef void (__stdcall* OutputDebugStringA_t)(const char*);

#define TrackIndex GP4_GLOBAL(int32_t, 0x007ad894)
#define TrackNames GP4_ARRAY(TrackName_0046cb30, 0x00645720)
#define MapsPrefix GP4_ARRAY(const char, 0x00a539c4)
#define g_dwCrowdUseDryTextures GP4_GLOBAL(uint32_t, 0x00a64798)

static void DebugPrint(const char* text) { GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text); }

static const char* FindText(const char* text, const char* part) {
    return gp4::cdecl_<0x005db400, const char*>(text, part);
}

static void CopyText(char* out, const char* text) {
    char ch;
    do {
        ch = *text++;
        *out++ = ch;
    } while (ch != 0);
}

static void SetVisible(Mesh_0046cb30* mesh, int32_t visible, uint32_t object) {
    gp4::thiscall_<0x00457660, void>(mesh, visible, object);
}

static MeshObject_0046cb30* GetObject(Mesh_0046cb30* mesh, uint32_t index) {
    return index < mesh->ObjectCount1b0 ? &mesh->Objects1b4[index] : nullptr;
}

static const char* GetObjectName(Mesh_0046cb30* mesh, uint32_t index) {
    const MeshObject_0046cb30* object = GetObject(mesh, index);
    return object->Table08->Names18[object->Index0c].Text;
}

static bool IsCrowd(const char* name) { return gp4::cdecl_<0x005eb150, int>(name, "CROWD", 5) == 0; }

// Reads the flash areas of maps\<track>\<track>.cfp. `boxA` and `boxB` are the read buffers: the caller goes on
// with what is left in them.
static bool LoadFlashAreas(CrowdManager_0046cb30* self, const char* path, Vec3_0046cb30* boxA, Vec3_0046cb30* boxB) {
    void* file = gp4::stdcall_<0x0046b1a0, void*>(path, GP4_ARRAY(const char, 0x0063ea60));   // "rb"
    if (file == nullptr) return false;
    bool failed = false;
    uint32_t count;
    if (gp4::stdcall_<0x0046b390, int>(&count, 4, 1, file) != 0) {
        do {
            if (gp4::stdcall_<0x0046b390, int>(boxA, sizeof(Vec3_0046cb30), 1, file) != 0 &&
                gp4::stdcall_<0x0046b390, int>(boxB, sizeof(Vec3_0046cb30), 1, file) != 0) {
                FlashArea_0046cb30* area = &self->FlashAreas524[self->FlashAreaCount520];
                area->Radius30 = 1.0f;
                area->Centre00 = *boxA;
                area->Extent24 = *boxB;
                area->FromMesh34 = 0;
                self->FlashAreaCount520++;
            } else {
                failed = true;
            }
        } while (self->FlashAreaCount520 < kMaxFlashAreas && self->FlashAreaCount520 < count && !failed);
    }
    gp4::stdcall_<0x0046b280, int>(file);
    return self->FlashAreaCount520 != 0;
}

// Adds the texture `name` as the next frame of the animation.
static void AddFrame(CAnim_0046cb30* anim, const char* name) {
    if (anim->FrameCount00 >= kMaxFrames) {
        DebugPrint(GP4_ARRAY(const char, 0x00640938));     // "Maximum frames per animation exceeded. \n"
        anim->FrameCount00 = kMaxFrames;
        return;
    }
    const int32_t texture = gp4::thiscall_<0x00450710, int32_t>(anim->Mesh224->Engine1ac->Manager04, name,
                                                                kShareByName, kUseDefault, kUseDefault, 0, 0, 0);
    anim->Frames08[anim->FrameCount00].Texture00 = texture;
    CopyText(anim->Frames08[anim->FrameCount00].Name04, name);
    anim->FrameCount00++;
}

// Creates the crowd animation of eight frames, atx_d_1..8.tex or (wet) atx_w_1..8.tex of the track's directory.
static void LoadCrowdAnimation(CrowdManager_0046cb30* self, TextureManager_0046cb30* manager, char* path) {
    self->AnimCount58 = 0;
    gp4::thiscall_<0x0044f5c0, void>(manager);
    gp4::cdecl_<0x005db088, int>(path, "maps\\%s%s\\", MapsPrefix, TrackNames[TrackIndex].Text);
    gp4::thiscall_<0x0044f4f0, void>(manager, path);

    CAnim_0046cb30* anim = static_cast<CAnim_0046cb30*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
        GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, sizeof(CAnim_0046cb30)));
    if (anim != nullptr) anim = gp4::thiscall_<0x0046c280, CAnim_0046cb30*>(anim, self->Mesh514, self->AnimMode54);
    self->Anims04[self->AnimCount58] = anim;

    for (int32_t i = 1; i <= kCrowdFrames; i++) {
        if (g_dwCrowdUseDryTextures == 1) {
            gp4::cdecl_<0x005db088, int>(path, "atx_d_%d.tex", i);
        } else {
            gp4::cdecl_<0x005db088, int>(path, "atx_w_%d.tex", i);
        }
        AddFrame(self->Anims04[self->AnimCount58], path);
    }
    gp4::cdecl_<0x0046c330, void>(self->Anims04[self->AnimCount58], 0, 1, 2, 3, 4, 5, 6, 7, -1);

    anim = self->Anims04[self->AnimCount58];
    for (uint32_t i = 0; i < anim->FrameCount00; i++) anim->States228[i].Step0c = i;
    anim->Active354 = 1;
    self->AnimCount58 = 1;
    gp4::thiscall_<0x0044f5e0, void>(manager);
}

// The part of the texture's name after the last backslash, or null when the slot has no name.
static const char* GetTextureFileName(const TextureSlot_0046cb30* slot) {
    if (slot->Name04 == nullptr) return nullptr;
    const char* slash = gp4::cdecl_<0x005db3d0, const char*>(slot->Name04, '\\');
    return slash == nullptr ? slot->Name04 : slash + 1;
}

// Finds the animation frame with the texture `fileName`; the letter for dry or wet does not count.
static void FindFrame(CrowdManager_0046cb30* self, const char* fileName) {
    self->ObjectTextures64[self->ObjectTextureCount60].Anim04 = 0;
    self->ObjectTextures64[self->ObjectTextureCount60].Frame08 = 0;
    for (uint32_t a = 0; a < self->AnimCount58; a++) {
        const uint32_t frameCount = self->Anims04[a]->FrameCount00;
        for (uint32_t f = 0; f < frameCount; f++) {
            char wanted[64];
            char frameName[64];
            CopyText(wanted, fileName);
            CopyText(frameName, self->Anims04[a]->Frames08[f].Name04);
            wanted[4] = 'x';
            frameName[4] = 'x';
            if (gp4::cdecl_<0x005dc930, int>(wanted, frameName) == 0) {
                self->ObjectTextures64[self->ObjectTextureCount60].Anim04 = a;
                self->ObjectTextures64[self->ObjectTextureCount60].Frame08 = f;
                return;
            }
        }
    }
}

// Records the mesh material `material` as animated when its texture is one of the crowd's (atx) and gives the
// texture it had back to the manager.
static void AddObjectTexture(CrowdManager_0046cb30* self, TextureManager_0046cb30* manager, int32_t material) {
    const int32_t texture = self->Mesh514->MaterialTextures20c[material];
    const char* fileName = GetTextureFileName(texture == -1 ? nullptr : &manager->Slots24[texture]);
    if (fileName == nullptr || FindText(fileName, "atx") == nullptr) return;
    for (uint32_t i = 0; i < self->ObjectTextureCount60; i++) {
        if (self->ObjectTextures64[i].Material00 == material) return;
    }
    FindFrame(self, fileName);
    gp4::thiscall_<0x00451220, void>(manager, texture);
    self->ObjectTextures64[self->ObjectTextureCount60].Material00 = material;
    self->ObjectTextureCount60++;
    if (self->ObjectTextureCount60 > kMaxObjectTextures) {
        DebugPrint(GP4_ARRAY(const char, 0x00640a78));     // "CFlagManager::CFlagManager() MAX_NUMBER_OF_..."
        self->ObjectTextureCount60 = kMaxObjectTextures;
    }
}

static int32_t GetAnimTexture(const CAnim_0046cb30* anim, uint32_t frame) {
    if (anim->Active354 == 0) return -1;
    if (frame >= kMaxFrames) {
        DebugPrint(GP4_ARRAY(const char, 0x00640964));     // "CAnim::GetTextureHandle Maximum frames ..."
        frame = 0;
    }
    return anim->Frames08[anim->Sequence358[anim->States228[frame].Step0c]].Texture00;
}

// Prepares the track mesh's crowd for a race. With LowDetail55 set only the CROWD objects that are neither "mid"
// nor "full" are shown. Otherwise the "full" ones are: the flash areas come from the track's .cfp file or, without
// one, from the bounds of the "_full" objects, the crowd animation is loaded and put on the materials that use its
// textures.
// The boxes keep their last value when an object has no bounds. The spec gives the first object some, because the
// original would copy uninitialised stack otherwise.
// Not exercised: a failed allocation of the animation (the original then writes through null), a material without
// texture (it reads through null too), and range checks that cannot fail here (object index, 15 frames).
// The spec has at most 100 animated materials: the original writes a 101st entry before it limits the count, over
// Mesh514, and faults at the next use of the mesh.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046cb30
void __fastcall CCrowdManager_SetupForRace(CrowdManager_0046cb30* self, void* /*edx*/, char wet) {
    if (self->LowDetail55 == 1) {
        for (uint32_t i = 0; i < self->Mesh514->ObjectCount1b0; i++) {
            const char* name = GetObjectName(self->Mesh514, i);
            if (!IsCrowd(name)) continue;
            SetVisible(self->Mesh514, 0, i);
            if (FindText(name, "mid") == nullptr && FindText(name, "full") == nullptr) SetVisible(self->Mesh514, 1, i);
        }
        return;
    }

    char midTag[64];
    char fullTag[64];
    char shownTag[64];
    char path[256];
    Vec3_0046cb30 boxA;
    Vec3_0046cb30 boxB;
    gp4::cdecl_<0x005db088, int>(midTag, "mid");
    gp4::cdecl_<0x005db088, int>(fullTag, "full");
    gp4::cdecl_<0x005db088, int>(shownTag, "full");
    g_dwCrowdUseDryTextures = wet == 0;

    self->FlashAreaCount520 = 0;
    const char* trackName = TrackNames[TrackIndex].Text;
    gp4::cdecl_<0x005db088, int>(path, "maps\\%s%s\\%s.cfp", MapsPrefix, trackName, trackName);
    const bool haveFlashAreas = LoadFlashAreas(self, path, &boxA, &boxB);

    TextureManager_0046cb30* manager = self->Mesh514->Engine1ac->Manager04;
    LoadCrowdAnimation(self, manager, path);

    self->Ready56 = 1;
    self->ObjectTextureCount60 = 0;
    for (uint32_t i = 0; i < kMaxObjectTextures; i++) self->ObjectTextures64[i].Material00 = -1;

    for (uint32_t i = 0; i < self->Mesh514->ObjectCount1b0; i++) {
        const char* name = GetObjectName(self->Mesh514, i);
        if (!IsCrowd(name)) continue;
        SetVisible(self->Mesh514, 0, i);
        if (FindText(name, shownTag) == nullptr) continue;

        int32_t material = gp4::thiscall_<0x00459400, int32_t>(self->Mesh514, i, 0);
        do {
            AddObjectTexture(self, manager, material);
            material = gp4::thiscall_<0x00459430, int32_t>(self->Mesh514);
        } while (material != -1);
        SetVisible(self->Mesh514, 1, i);

        if (self->FlashAreaCount520 >= kMaxFlashAreas || haveFlashAreas) continue;
        if (FindText(name, "_full") == nullptr || FindText(name, "flag") != nullptr) continue;
        Vec3_0046cb30 centre;
        float radius;
        gp4::thiscall_<0x00457b80, int>(self->Mesh514, &centre, &radius, i);
        FlashArea_0046cb30* area = &self->FlashAreas524[self->FlashAreaCount520];
        area->Radius30 = radius;
        area->Centre00 = centre;
        const MeshObject_0046cb30* object = GetObject(self->Mesh514, i);
        if (object->HasBounds14 != 0) {
            const ObjectBounds_0046cb30* bounds = &object->Table08->Bounds04[object->Index0c];
            boxB = bounds->Box14;
            boxA = bounds->Box20;
        }
        area->Box18 = boxB;
        area->Box0c = boxA;
        area->FromMesh34 = 1;
        self->FlashAreaCount520++;
    }

    for (uint32_t i = 0; i < self->ObjectTextureCount60; i++) {
        const ObjectTexture_0046cb30* entry = &self->ObjectTextures64[i];
        const int32_t texture = GetAnimTexture(self->Anims04[entry->Anim04], entry->Frame08);
        if (texture != -1) gp4::thiscall_<0x00459290, void>(self->Mesh514, entry->Material00, texture, 0);
    }
}
// Object names: CROWD or not, with "mid", "full", "_full" and "flag" in some; object 0 is always "CROWD_full" with
// bounds. Texture names: "atx_[dw]_[1389].tex" with or without a directory, "abc_...", or none.
#define CROWD_NAMES \
    "ptr[0x220]:{0*4/0x88:u32{=0x574f5243,0x574f5243,0x574f5243,0x574f5243,0x574f5258}, 4*4/0x88:u8{=0x44,0x44,0x44,0x58}, " \
    "5*4/0x88:u32{=0x6c75665f,0x6c75665f,0x64696d5f,0x6c756678}, 9*4/0x88:u8{=0x6c,0x6c,0x5f}, 0xa*4/0x88:u32{=0,0x67616c66,0x64696d5f}}"
#define CROWD_BOUNDS \
    "ptr[0x100]:{0*64/4:f32,0x38*4/0x3c:u8{=0,1}}, 8:ptr[0x260]:{0x8c*4/0x94:ptr[0x48]:f32, 0x90*4/0x94:u8{=0,1}}"
#define CROWD_OBJECTS \
    "ptr[0x138]:{8*6/0x34:ptr[0x20]:{0:ptr[0x100]:bytes, 4:" CROWD_BOUNDS ", 0x18:" CROWD_NAMES "}, 0xc*6/0x34:i32[0..3], 0x14*6/0x34:u32{=0,1,0x100}, " \
    "8:ptr[0x20]:{0:ptr[0x100]:bytes, 4:" CROWD_BOUNDS ", 0x18:ptr[0x220]:{0*4/0x88:u32{=0x574f5243}, 4*4/0x88:u32{=0x75665f44}, 8*4/0x88:u32{=0x6c6c}}}, 0x14:u32{=1,0x100}}"
#define CROWD_MANAGER \
    "ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 8:u32{=8}, 0x18:u32{=0,8}, " \
    "0x24:ptr[0x1300]:{0*8/0x4c:u32{=0,1,2,1000,1000}, 4*8/0x4c:nptr[0x20]:{0:u32{=0x5c3a4120,0x5c3a4120,0x41414141}, 4:u32{=0x5f787461,0x5f787461,0x5f787461,0x5f636261}, " \
    "8:u32{=0x2e315f64,0x2e335f64,0x2e385f77,0x2e395f64}, 0xc:u32{=0x786574}}}@heap, " \
    "0x28:ptr[0x300]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, 0x3c:u32{=0x10,0x40}, 0x40:u32{=2,8}, " \
    "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0x41,0x42}, 0x8ec:u8{=0,1,2,3}, 0x8f0:u32{=0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, " \
    "0xb80:u32{=1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, 0xb98:u32{=0xffffffff}}"
#define CROWD_MATERIALS \
    "0x1ec:u32{=1,1,2}, 0x1f0:ptr[0x398]:{0x170:u32[6..12], 0x174:ptr[0x300]:{0*12/0x40:u32[0..15], 0x24*12/0x40:u32[0..5], " \
    "0x24:u32{=0}, 0x64:u32{=1}, 0xa4:u32{=2}, 0xe4:u32{=3}, 0x124:u32{=4}, 0x164:u32{=5}}, " \
    "0x33c:u32{=3,400,400}, 0x340:ptr[0x6400]:{0*400/0x40:u32[0..99], 0x24*400/0x40:u32{=0,0,0,0,1}}}, 0x20c:ptr[0x190]:u32[0..7]"
GP4_IMPL(0x0046cb30, CCrowdManager_SetupForRace,
    "thiscall(ptr[0x7528]:{*bytes, 0x54:u8{=0,1,2}, 0x55:u8{=0,0,0,0,1,2}, 0x514:ptr[0x2a0]:{0x1ac:ptr[0x10]:{4:" CROWD_MANAGER "}, "
    "0x1b0:u32{=0,1,2,4,6,6}, 0x1b4:" CROWD_OBJECTS ", " CROWD_MATERIALS ", 0x294:u8{=0}}}, i32{=0,1,0x100}) -> void; "
    "gfields={0x007ad894:u32[0..16], 0x00a539c4:u32{=0,0x5c41}, 0x00a64798:u32{=0,1}, 0x00a05c28:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}}; "
    "files={m*.cfp!:buf[0x60]:{0*24/4:f32[-900..900], 0:u32{=0,1,2,3,20}}, s*.cfp!:buf[0x3020]:{0*3080/4:f32[-900..900], 0:u32{=3,40,0x1000}}, "
    "i*.cfp!:empty, *.cfp:buf[0x14]:{0:u32{=5}, 4*4/4:f32[-9..9]}, *!:empty}; "
    "comfail=off; maxinsn=64000000; wall=3600")
