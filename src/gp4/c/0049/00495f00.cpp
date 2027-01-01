#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>
#include <gp4/types/Class_005f0504.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::narrow;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct Vec3 { float x, y, z; };
struct ScreenRect { int32_t Left, Top, Right, Bottom; };

// The Direct3D resource manager statistics DeviceDiagnosticsDump leaves in memory.
struct DeviceInfo {
    uint8_t Unknown000[0xa8];
    int32_t Counter0a8, Counter0ac;
    uint8_t Unknown0b0[0x7c];
    int32_t Counter12c, Counter130;
    uint8_t Unknown134[0x434];
};
static_assert(sizeof(DeviceInfo) == 0x15a * 4 && offsetof(DeviceInfo, Counter12c) == 0x12c, "layout");

// One line of the on-screen performance graph.
struct GraphLine {
    uint32_t Color;
    float Range, Scale, Minimum;
    uint32_t Unknown10[4];
    uint32_t Enabled20;
    GraphLine* Next24;
};
static_assert(sizeof(GraphLine) == 0x28, "layout");

struct LightingParams {
    float Ambient[3];
    float Unknown0c, Unknown10, Unknown14;
    Vec3 SunDirection;
};
static_assert(sizeof(LightingParams) == 0x24, "layout");

struct MeshItem { uint32_t Flags; uint8_t Unknown04[0x10]; };
struct MeshPart {
    uint8_t Unknown00[0x4c];
    float Matrix4c[16];
    float* SharedMatrix8c;
    uint8_t Unknown90[4];
};
struct ObjectName { char Name[0x88]; };
struct MeshBlock {
    MeshItem* Items00;
    uint32_t Unknown04;
    MeshPart* Parts08;
    uint8_t Unknown0c[0xc];
    ObjectName* Names18;
};
struct MeshObject {
    uint8_t Unknown00[8];
    MeshBlock* Block08;
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct MeshLight { uint8_t Unknown00[0x28]; Vec3 Direction28; };
struct MeshMaterial { uint8_t Unknown00[0x1cc]; };
struct TextureRecord { uint8_t Unknown00[0x22]; uint8_t Flag22; uint8_t Unknown23[0x29]; };
static_assert(sizeof(MeshItem) == 0x14 && sizeof(MeshPart) == 0x94 && sizeof(MeshObject) == 0x34 &&
              offsetof(MeshBlock, Names18) == 0x18 && sizeof(TextureRecord) == 0x4c, "layout");

// The mesh object 0x005f0548 as the track, sky and reflection models use it.
struct TrackModel {
    uint8_t Unknown000[0x1a8];
    const void* DrawCallback1a8;
    uint32_t Unknown1ac;
    uint32_t ObjectCount1b0;
    MeshObject* Objects1b4;
    uint8_t Unknown1b8[0x1c];
    uint32_t LightCount1d4;
    MeshLight* Lights1d8;
    uint8_t Unknown1dc[0x10];
    uint32_t MaterialCount1ec;
    MeshMaterial* Materials1f0;
    uint32_t Unknown1f4;
    uint8_t SharesMatrix1f8;
    uint8_t Unknown1f9[3];
    uint32_t ReferenceObject1fc;
    uint8_t Unknown200[0x20];
    float Unknown220, Unknown224, Unknown228;
    uint8_t Unknown22c[0x10];
    uint8_t BumpMapped23c;
    uint8_t Unknown23d[3];
    uint32_t BumpColor240;
    Vec3 BumpLight244;
    uint32_t BumpColor250;
    uint8_t Unknown254[0xd8];
    uint8_t QuadTree32c[0x28];
};
static_assert(offsetof(TrackModel, LightCount1d4) == 0x1d4 && offsetof(TrackModel, MaterialCount1ec) == 0x1ec &&
              offsetof(TrackModel, ReferenceObject1fc) == 0x1fc && offsetof(TrackModel, Unknown220) == 0x220 &&
              offsetof(TrackModel, BumpColor250) == 0x250 && offsetof(TrackModel, QuadTree32c) == 0x32c, "layout");

struct QuadTree { uint8_t Unknown00[0x26]; uint8_t Flag26; };
struct Cockpit { uint8_t Unknown000[0xd8c]; TrackModel* WheelModeld8c; };
struct OverlaySprite { uint8_t Unknown00[0x27]; uint8_t Flag27; };
struct LodManager { uint8_t Unknown0000[0x3c34]; uint32_t Unknown3c34; };
struct TrackName { char Name[0x18]; };
struct HorizonName { char Text[sizeof("horizon_00")]; };
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef uint32_t (__stdcall* timeGetTime_t)();

// Constants
#define DAT_005f04e4 GP4_GLOBAL(float, 0x005f04e4)
#define DAT_005f051c GP4_GLOBAL(float, 0x005f051c)
#define DAT_005f0794 GP4_GLOBAL(float, 0x005f0794)
#define DAT_005f0880 GP4_GLOBAL(float, 0x005f0880)
#define DAT_005f0a34 GP4_GLOBAL(float, 0x005f0a34)
#define DAT_005f0a3c GP4_GLOBAL(float, 0x005f0a3c)
#define DAT_005f0a40 GP4_GLOBAL(float, 0x005f0a40)
#define DAT_005f0a44 GP4_GLOBAL(float, 0x005f0a44)
#define DAT_005f0a48 GP4_GLOBAL(float, 0x005f0a48)
#define TEXT(addr) GP4_ARRAY(const char, addr)
#define g_aTrackNames GP4_ARRAY(TrackName, 0x00645720)
// Session state
#define DAT_006458c8 GP4_GLOBAL(uint8_t, 0x006458c8)
#define DAT_0064590c GP4_GLOBAL(float, 0x0064590c)
#define g_nView_Count GP4_GLOBAL(int32_t, 0x0064594c)
#define DAT_0064b240 GP4_GLOBAL(Vec3, 0x0064b240)
#define trackIndex GP4_GLOBAL(uint32_t, 0x007ad894)
#define sessionType GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define g_szLanguage GP4_ARRAY(const char, 0x008339b4)
#define g_wLight_SunAzimuth GP4_GLOBAL(uint16_t, 0x008911f6)
#define g_wLight_SunElevation GP4_GLOBAL(uint16_t, 0x008911f8)
#define DAT_009fb2d4 GP4_ARRAY(const char, 0x009fb2d4)
// Renderer objects
#define DAT_00a4d5e8 GP4_GLOBAL(uint8_t, 0x00a4d5e8)
#define g_pD3DEngine GP4_GLOBAL(Class_005f04b8*, 0x00a4dc28)
#define lodManagerPointer GP4_GLOBAL(LodManager*, 0x00a4f55c)
#define g_pCrowdManager GP4_GLOBAL(void*, 0x00a4f558)
#define DAT_00a4f5a0 GP4_GLOBAL(void*, 0x00a4f5a0)
#define g_pFlagManager GP4_GLOBAL(void*, 0x00a4f5a8)
#define DAT_00a4f5c0 GP4_ARRAY(int16_t, 0x00a4f5c0)
#define DAT_00a4f7c0 GP4_ARRAY(int16_t, 0x00a4f7c0)
#define DAT_00a4f9c0 GP4_ARRAY(int16_t, 0x00a4f9c0)
#define g_anHorizonNodeIdx GP4_ARRAY(int32_t, 0x00a4fbc8)
#define cockpitPointer GP4_GLOBAL(Cockpit*, 0x00a4fcc8)
#define DAT_00a4fd58 GP4_GLOBAL(GraphLine*, 0x00a4fd58)
#define g_nSkyNodeIdx GP4_GLOBAL(int32_t, 0x00a4fd5c)
#define g_pSkyText GP4_GLOBAL(void*, 0x00a502c8)
#define g_pFontManager GP4_GLOBAL(void*, 0x00a502e4)
#define DAT_00a51108 GP4_GLOBAL(GraphLine*, 0x00a51108)
#define DAT_00a51164 GP4_GLOBAL(GraphLine*, 0x00a51164)
#define DAT_00a51168 GP4_ARRAY(int32_t, 0x00a51168)
#define g_pTVManager GP4_GLOBAL(void*, 0x00a51198)
#define DAT_00a5119c GP4_GLOBAL(uint32_t, 0x00a5119c)
#define g_pTrackModel GP4_GLOBAL(TrackModel*, 0x00a512b4)
#define DAT_00a512b8 GP4_GLOBAL(TrackModel*, 0x00a512b8)
#define g_pCarDynamicTexture GP4_GLOBAL(void*, 0x00a513c8)
#define DAT_00a51410 GP4_GLOBAL(DeviceInfo, 0x00a51410)
#define DAT_00a51978 GP4_GLOBAL(uint8_t, 0x00a51978)
#define DAT_00a51980 GP4_ARRAY(int32_t, 0x00a51980)
#define g_reflectedScene GP4_GLOBAL(void*, 0x00a519e8)
#define DAT_00a519ec GP4_GLOBAL(void*, 0x00a519ec)
#define DAT_00a519f0 GP4_GLOBAL(DeviceInfo, 0x00a519f0)
#define g_renderTextureManager GP4_GLOBAL(void*, 0x00a51f9c)
#define DAT_00a51fa0 GP4_GLOBAL(GraphLine*, 0x00a51fa0)
#define DAT_00a51fb4 GP4_GLOBAL(float, 0x00a51fb4)
#define DAT_00a51fd0 GP4_GLOBAL(void*, 0x00a51fd0)
#define arrCars GP4_ARRAY(void*, 0x00a51fd8)
#define DAT_00a532a4 GP4_GLOBAL(GraphLine*, 0x00a532a4)
#define DAT_00a532b4 GP4_GLOBAL(D3DVIEWPORT8, 0x00a532b4)
#define DAT_00a532f0 GP4_ARRAY(int32_t, 0x00a532f0)
#define g_pWeatherManager GP4_GLOBAL(void*, 0x00a53348)
#define g_pLcd GP4_GLOBAL(void*, 0x00a53358)
#define DAT_00a53360 GP4_GLOBAL(uint64_t, 0x00a53360)
#define DAT_00a53368 GP4_GLOBAL(QuadTree*, 0x00a53368)
#define g_pSkyDome GP4_GLOBAL(void*, 0x00a53980)
#define DAT_00a539c4 GP4_ARRAY(char, 0x00a539c4)
#define DAT_00a539cc GP4_GLOBAL(uint8_t, 0x00a539cc)
#define g_pVdu GP4_GLOBAL(void*, 0x00a53a58)
#define DAT_00a53a5c GP4_GLOBAL(const DeviceInfo*, 0x00a53a5c)
#define DAT_00a53a64 GP4_ARRAY(const char, 0x00a53a64)
#define DAT_00a53a65 GP4_GLOBAL(uint8_t, 0x00a53a65)
#define DAT_00a53a74 GP4_GLOBAL(OverlaySprite*, 0x00a53a74)
#define DAT_00a53a78 GP4_GLOBAL(OverlaySprite*, 0x00a53a78)
#define g_pHazeManager GP4_GLOBAL(void*, 0x00a53a7c)
#define g_pFireManager GP4_GLOBAL(void*, 0x00a53a80)
#define g_apDropletManagers GP4_ARRAY(void*, 0x00a53a84)
#define DAT_00a53a94 GP4_GLOBAL(uint32_t, 0x00a53a94)
#define DAT_00a53aa4 GP4_GLOBAL(TrackModel*, 0x00a53aa4)
#define g_nTrackModelIndex GP4_GLOBAL(int32_t, 0x00a53aa8)
#define DAT_00a53aae GP4_GLOBAL(uint8_t, 0x00a53aae)
#define DAT_00a562e4 GP4_GLOBAL(uint32_t, 0x00a562e4)
#define g_pD3DDevice GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)
#define DAT_00abc064 GP4_GLOBAL(uint8_t, 0x00abc064)
// Graphics settings
#define DAT_00a66314 GP4_GLOBAL(uint32_t, 0x00a66314)
#define DAT_00a66320 GP4_GLOBAL(uint32_t, 0x00a66320)
#define DAT_00a66324 GP4_GLOBAL(uint32_t, 0x00a66324)
#define DAT_00a66328 GP4_GLOBAL(uint8_t, 0x00a66328)
#define DAT_00a6632c GP4_GLOBAL(uint32_t, 0x00a6632c)
#define DAT_00a66330 GP4_GLOBAL(uint8_t, 0x00a66330)
#define DAT_00a66334 GP4_GLOBAL(uint32_t, 0x00a66334)
#define DAT_00a66338 GP4_GLOBAL(uint32_t, 0x00a66338)
#define DAT_00a66340 GP4_GLOBAL(uint32_t, 0x00a66340)
#define DAT_00a66344 GP4_GLOBAL(uint32_t, 0x00a66344)
#define DAT_00a6636c GP4_GLOBAL(uint32_t, 0x00a6636c)
#define DAT_00a66370 GP4_GLOBAL(uint32_t, 0x00a66370)
#define DAT_00a66374 GP4_GLOBAL(uint32_t, 0x00a66374)
#define DAT_00a6638c GP4_GLOBAL(uint8_t, 0x00a6638c)
#define DAT_00a66390 GP4_GLOBAL(uint32_t, 0x00a66390)
#define DAT_00a663a0 GP4_GLOBAL(uint8_t, 0x00a663a0)
#define DAT_00a663a4 GP4_GLOBAL(uint32_t, 0x00a663a4)
#define DAT_00a663a8 GP4_GLOBAL(uint32_t, 0x00a663a8)
#define DAT_00a663ac GP4_GLOBAL(uint8_t, 0x00a663ac)
#define DAT_00a663bc GP4_GLOBAL(uint32_t, 0x00a663bc)
#define DAT_00a663c4 GP4_GLOBAL(uint32_t, 0x00a663c4)
#define DAT_00a663d8 GP4_GLOBAL(uint32_t, 0x00a663d8)
#define DAT_00a663dc GP4_ARRAY(uint32_t, 0x00a663dc)
#define DAT_00a663e8 GP4_ARRAY(uint32_t, 0x00a663e8)
#define DAT_00a663f4 GP4_ARRAY(uint32_t, 0x00a663f4)
#define DAT_00a66440 GP4_GLOBAL(uint32_t, 0x00a66440)
#define DAT_00a66444 GP4_GLOBAL(uint32_t, 0x00a66444)
#define DAT_00a66448 GP4_GLOBAL(uint32_t, 0x00a66448)
#define DAT_00a66470 GP4_GLOBAL(int32_t, 0x00a66470)
#define DAT_00a66474 GP4_GLOBAL(int32_t, 0x00a66474)
#define DAT_00a66478 GP4_GLOBAL(uint32_t, 0x00a66478)
#define DAT_00a664b4 GP4_GLOBAL(uint32_t, 0x00a664b4)
#define DAT_00a66540 GP4_GLOBAL(uint32_t, 0x00a66540)
#define DAT_00a6663c GP4_GLOBAL(uint32_t, 0x00a6663c)
#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)
#define DAT_00ae6624 GP4_GLOBAL(uint32_t, 0x00ae6624)
#define DAT_00ae6628 GP4_GLOBAL(uint32_t, 0x00ae6628)
#define DAT_00ae6644 GP4_GLOBAL(uint32_t, 0x00ae6644)

// Font sets of the language directories (the value the font manager keeps at +0x10).
enum : int32_t { kFontsEnglish = 0, kFontsFrench = 1, kFontsGerman = 2, kFontsSpanish = 3, kFontsItalian = 5 };

const uint32_t kShareByName = 2;             // GetTextureIndex: reuse a loaded texture of the same name
const uint32_t kUseDefault = 0x7fffffff;
const uint8_t kSessionRace = 0x44;

static __declspec(noinline) void* AllocateObject(uint32_t size) {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size);
}

static __declspec(noinline) uint32_t Milliseconds() { return GP4_IAT(timeGetTime_t, 0x005f036c)(); }

static __forceinline void CopyText(char* to, const char* from) {
    char c;
    do {
        c = *from++;
        *to++ = c;
    } while (c != 0);
}

static __forceinline int32_t DrawLoadProgress() { return gp4::cdecl_<0x004aa2c0, int32_t>(); }
static __forceinline void EnterStep(uint32_t name) { gp4::cdecl_<0x0046b080, int32_t>(TEXT(name)); }
static __forceinline void LeaveStep() { gp4::cdecl_<0x0046b110, int32_t>(); }
static __forceinline Class_005f0504* Textures() { return g_pD3DEngine->handles_004; }

static __forceinline GraphLine* CreateGraphLine(uint32_t color, float range, float scale) {
    GraphLine* line = static_cast<GraphLine*>(AllocateObject(sizeof(GraphLine)));
    if (line == nullptr) return nullptr;
    line->Color = color;
    line->Range = range;
    line->Scale = scale;
    line->Minimum = -range;
    line->Unknown10[0] = 0;
    line->Unknown10[1] = 0;
    line->Unknown10[2] = 0;
    line->Unknown10[3] = 0;
    line->Enabled20 = 1;
    line->Next24 = nullptr;
    return line;
}

static __forceinline void AddGraphLine(GraphLine* line) {
    gp4::thiscall_<0x00464180, GraphLine*>(DAT_00a519ec, line);
}

static __forceinline bool LanguageIs(uint32_t name) {
    return gp4::cdecl_<0x005dc930, int32_t>(g_szLanguage, TEXT(name)) == 0;
}
static __forceinline int32_t FontSet() { return gp4::thiscall_<0x00476310, int32_t>(g_pFontManager); }

// Loads the fonts of the selected language when the font manager still holds another set.
static __forceinline void SelectLanguageFonts() {
    if ((LanguageIs(0x0064a5a0) && FontSet() != kFontsEnglish) || (LanguageIs(0x0064a594) && FontSet() != kFontsFrench) ||
        (LanguageIs(0x0064a58c) && FontSet() != kFontsGerman) || (LanguageIs(0x0064a580) && FontSet() != kFontsItalian) ||
        (LanguageIs(0x0064a578) && FontSet() != kFontsSpanish)) {
        int32_t fonts;
        if (LanguageIs(0x0064a5a0)) fonts = kFontsEnglish;
        else if (LanguageIs(0x0064a594)) fonts = kFontsFrench;
        else if (LanguageIs(0x0064a58c)) fonts = kFontsGerman;
        else if (LanguageIs(0x0064a580)) fonts = kFontsItalian;
        else if (LanguageIs(0x0064a578)) fonts = kFontsSpanish;
        else fonts = kFontsEnglish;
        gp4::thiscall_<0x004762c0, int32_t>(g_pFontManager, fonts);
    }
}

// The default directional light, which stays switched off.
static __forceinline void SetDefaultLight(D3DLIGHT8* light) {
    gp4::cdecl_<0x0050a280, void>(light, 3, 100000.0f, 100000.0f, 100000.0f);
    light->Direction.x = -0.7f;
    light->Direction.y = -0.7f;
    light->Direction.z = 0.0f;
    light->Diffuse.r = 1.0f;
    light->Diffuse.g = 1.0f;
    light->Diffuse.b = 1.0f;
    light->Ambient.r = 0.0f;
    light->Ambient.g = 0.0f;
    light->Ambient.b = 0.0f;
    light->Specular.r = 1.0f;
    light->Specular.g = 1.0f;
    light->Specular.b = 1.0f;
    Class_005f04b8* engine = g_pD3DEngine;
    if (engine->device_008->SetLight(0, light) >= 0) {
        engine->lightCached_20d8 = 1;
        engine->light0_20e0 = *light;
    }
    engine = g_pD3DEngine;
    if (engine->device_008->LightEnable(0, 0) >= 0) engine->lightEnabled_534[0] = 0;
}

// (value - 100) / 100 style conversion of a gamma slider.
static __forceinline float GammaSetting(uint32_t value) {
    return narrow_f32((ext_i64(value) - ext_f32(DAT_005f051c)) * ext_f32(DAT_005f04e4));
}
static __forceinline void BuildGammaTable(int16_t* table, const uint32_t* settings) {
    const float gamma = GammaSetting(settings[2]);
    const float high = GammaSetting(settings[1]);
    const float low = GammaSetting(settings[0]);
    gp4::cdecl_<0x00495290, void>(table, low, high, gamma);
}

static __forceinline float CockpitSetting(uint32_t value) {
    return narrow_f32((ext_i64(value) - ext_f32(DAT_005f0a48)) * ext_f32(DAT_005f0a44));
}

// Texture quality settings of the texture manager.
static __forceinline void ApplyTextureSettings(char* message) {
    Textures()->field_8ec = static_cast<uint8_t>(DAT_00a66324);
    Textures()->cfg_01c[0] = DAT_00a66328;
    Textures()->cfg_01c[1] = DAT_00a6632c != 0;
    Textures()->cfg_01c[2] = DAT_00a66330;
    Textures()->cfg_01c[3] = DAT_00a66334 != 0;
    Textures()->cfg_01c[4] = DAT_00a66338 != 0;
    const uint32_t quality = DAT_00a66314;
    if (quality != 2 && DAT_00ae6620 > 0x200) {
        if (quality == 4) Textures()->field_018 = 0x10;
        else if (quality == 8) Textures()->field_018 = 0x20;
        else Textures()->field_018 = 0;
    } else {
        Textures()->field_018 = 8;
    }
    gp4::cdecl_<0x005db088, int32_t>(message, TEXT(0x0064a064), Textures()->field_018);
    if (DAT_00a66324 <= 1) {
        if (DAT_00a66444 != 0) DAT_00a66444 = 0;
        if (DAT_00a66540 != 0) DAT_00a66540 = 0;
        if (DAT_00a6663c != 0) DAT_00a6663c = 0;
    }
    gp4::thiscall_<0x0044cfd0, void>(g_pD3DEngine, DAT_00a66440, DAT_00a66440, DAT_00a66444, DAT_00a66448);
    CopyText(Textures()->path_457, DAT_009fb2d4);
    CopyText(Textures()->buf_4d7, TEXT(0x00644d70));
}

// The mesh the texture manager keeps under `index` (-1: none).
static __forceinline TrackModel* MeshByIndex(int32_t index) {
    return index == -1 ? nullptr : reinterpret_cast<TrackModel*>(Textures()->table_02c[index]);
}

// Lets every object of the model use the matrix of its reference object and flags the reference as drawn first.
static __forceinline void ShareReferenceMatrix(TrackModel* model) {
    model->SharesMatrix1f8 = 1;
    if (model->Objects1b4 == nullptr) return;
    for (uint32_t i = 0; i < model->ObjectCount1b0; i++) {
        const MeshObject* reference = &model->Objects1b4[model->ReferenceObject1fc];
        float* matrix = reference->Block08->Parts08[reference->Index0c].Matrix4c;
        const MeshObject* object = &model->Objects1b4[i];
        object->Block08->Parts08[object->Index0c].SharedMatrix8c = matrix;
    }
    const MeshObject* reference = &model->Objects1b4[model->ReferenceObject1fc];
    reference->Block08->Items00[reference->Index0c].Flags |= 1;
}

// A 16-bit simulation angle in radians, -pi..pi.
static __forceinline float SunAngle(int32_t angle) {
    if (angle > 0x8000) angle -= 0x10000;
    return narrow_f32(ext_i32(angle) * ext_f32(DAT_005f0a34));
}

static __forceinline double AngleInDegrees(const Vec3& a, const Vec3& b) {
    gp4::Regs regs = {};
    regs.st_in = 1;
    regs.st_out = 1;
    gp4::x87::set_in_st(regs, 0, ext_f32(a.z) * ext_f32(b.z) + ext_f32(a.x) * ext_f32(b.x) + ext_f32(a.y) * ext_f32(b.y));
    gp4::call_regs(0x005da930, regs);     // acos
    return narrow(gp4::x87::out_st(regs, 0) * ext_f32(DAT_005f0a40) * ext_f32(DAT_005f0a3c));
}

// The byte count 0x00a51978, read as a dword and masked by the caller as at 0x0049738f and 0x0049744c. Out of line,
// because the compiler narrows the read to a byte otherwise and the gate compares the bytes read after a modelled call.
static __declspec(noinline) uint32_t HorizonCountDword() { return GP4_GLOBAL(uint32_t, 0x00a51978); }

// Collects the nodes "horizon_00".."horizon_31" of the track, or the first node called "hor...", and hides them.
static __forceinline void HideHorizons() {
    DAT_00a51978 = 0;
    for (int32_t i = 0; i < 0x20; i++) {
        HorizonName name = GP4_GLOBAL(HorizonName, 0x0064a370);                 // "horizon_00"
        gp4::cdecl_<0x005db088, int32_t>(name.Text, TEXT(0x0064a360), i);
        const int32_t index = gp4::thiscall_<0x00457200, int32_t>(g_pTrackModel, name.Text);
        g_anHorizonNodeIdx[HorizonCountDword() & 0xff] = index;
        if (index != -1) DAT_00a51978++;
    }
    DrawLoadProgress();
    if (DAT_00a51978 == 0) {
        const int32_t count = static_cast<int32_t>(g_pTrackModel->ObjectCount1b0);
        for (int32_t i = 0; i < count; i++) {
            const TrackModel* model = g_pTrackModel;
            const MeshObject* object = static_cast<uint32_t>(i) < model->ObjectCount1b0 ? &model->Objects1b4[i] : nullptr;
            if (gp4::cdecl_<0x005eb150, int32_t>(object->Block08->Names18[object->Index0c].Name, TEXT(0x0064a35c), 3) == 0) {
                g_anHorizonNodeIdx[0] = i;
                DAT_00a51978 = 1;
                break;
            }
        }
    }
    if (DAT_00a51978 == 0) return;
    int32_t i = 0;
    do {
        const int32_t index = g_anHorizonNodeIdx[i];
        if (index != -1) gp4::thiscall_<0x00457660, void>(g_pTrackModel, 0, index);
        i++;
    } while (i < static_cast<int32_t>(HorizonCountDword() & 0xff));
}

// Adds the heat hazes listed in "<track>.hze": name, position, size and the direction to the second point.
static __forceinline void LoadHazes(char* path, char* name, char* message) {
    const char* track = g_aTrackNames[trackIndex].Name;
    gp4::cdecl_<0x005db088, int32_t>(path, TEXT(0x0064a2c4), DAT_00a539c4, track, track);
    void* file = gp4::stdcall_<0x0046b1a0, void*>(path, TEXT(0x00642dd0));
    if (file == nullptr) return;
    for (;;) {
        Vec3 position, extent;
        float width, height;
        const int32_t fields = gp4::cdecl_<0x005dd16e, int32_t>(file, TEXT(0x0064a2a8), name, &position.x, &position.y,
                                                              &position.z, &width, &height, &extent.x, &extent.y, &extent.z);
        DrawLoadProgress();
        if (fields != 9) break;
        height = width;                      // the height in the file is ignored
        gp4::cdecl_<0x005db088, int32_t>(message, TEXT(0x0064a260), name, static_cast<double>(position.x),
                                        static_cast<double>(position.y), static_cast<double>(position.z),
                                        static_cast<double>(width), static_cast<double>(height),
                                        static_cast<double>(extent.x), static_cast<double>(extent.y),
                                        static_cast<double>(extent.z));
        Vec3 from = position;
        Vec3 to = {position.x + extent.x, position.y + extent.y, position.z + extent.z};
        gp4::thiscall_<0x004a6ce0, int32_t>(g_pHazeManager, g_pTrackModel, &from, &to, width, height);
    }
    gp4::stdcall_<0x0046b280, int32_t>(file);
}

// The helmet visor: the tear-off frames and the two overlay quads at the top and bottom of the screen.
static __forceinline void LoadVisor(char* directory, char* name) {
    gp4::cdecl_<0x005db109, char*>(directory, 0x200);
    gp4::thiscall_<0x0044f5c0, void>(Textures());
    gp4::thiscall_<0x0044f4f0, int32_t>(Textures(), TEXT(0x0064a248));
    for (int32_t i = 0; i < 12; i++) {
        gp4::cdecl_<0x005db088, int32_t>(name, TEXT(0x0064a234), i);
        DAT_00a51168[i] = gp4::thiscall_<0x00450710, int32_t>(Textures(), name, kShareByName, kUseDefault, kUseDefault, 0, 0, 0);
    }
    gp4::thiscall_<0x0044f5e0, void>(Textures());

    ScreenRect rect;
    rect.Left = 0;
    rect.Top = 0;
    rect.Right = static_cast<int32_t>(DAT_00ae6620);
    rect.Bottom = static_cast<int32_t>(DAT_00ae6624 >> 2);
    DAT_00a53a74 = gp4::cdecl_<0x0045b7a0, OverlaySprite*>(g_pD3DEngine, &rect, TEXT(0x0064a20c), -1);
    DAT_00a53a74->Flag27 = 0;
    gp4::thiscall_<0x00451220, int32_t>(Textures(), DAT_00a51168[0]);
    gp4::cdecl_<0x0045b920, void>(DAT_00a53a74);

    rect.Bottom = static_cast<int32_t>(DAT_00ae6624);
    rect.Top = static_cast<int32_t>(DAT_00ae6624 - DAT_00ae6624 / 5);
    DAT_00a53a78 = gp4::cdecl_<0x0045b7a0, OverlaySprite*>(g_pD3DEngine, &rect, TEXT(0x0064a1e8), -1);
    DAT_00a53a78->Flag27 = 0;
    gp4::cdecl_<0x0045b920, void>(DAT_00a53a78);
}

// Builds everything the 3D race view needs when a race is entered from the menus: applies the graphics settings,
// loads the cars, the cockpit and the track, and creates the managers of the track effects.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp), as are the g_* globals.
// FUNCTION: GP4 0x00495f00
void __cdecl D3D_MenuToGameInit() {
    char wadPath[0x80];
    char message[0x100];
    char path[0x200];
    char scratch[0x200];
    char trackPath[0x200];
    char visibilityPath[0x200];
    void* object;

    g_pD3DEngine->handles_004->flag_014 = 3;
    IDirect3DDevice8* device = g_pD3DEngine->device_008;
    device->AddRef();
    device->Release();
    DAT_00a562e4 = 0;
    gp4::thiscall_<0x00451b20, void>(Textures());
    gp4::thiscall_<0x00451bb0, void>(Textures());
    gp4::thiscall_<0x00451c90, void>(Textures());
    DAT_00a53a5c = gp4::thiscall_<0x0044d190, const DeviceInfo*>(g_pD3DEngine, TEXT(0x0064a5d4), 1);
    DAT_00a51410 = *DAT_00a53a5c;
    gp4::cdecl_<0x005db088, int32_t>(scratch, TEXT(0x00649f70), TEXT(0x0064a5a8),
                                    DAT_00a51410.Counter0a8 - DAT_00a519f0.Counter0a8,
                                    DAT_00a51410.Counter0ac - DAT_00a519f0.Counter0ac,
                                    DAT_00a51410.Counter12c - DAT_00a519f0.Counter12c,
                                    DAT_00a51410.Counter130 - DAT_00a519f0.Counter130);
    gp4::thiscall_<0x0044d280, void>(g_pD3DEngine);
    DAT_00abc064 = 0;
    DrawLoadProgress();

    object = AllocateObject(0x10);
    DAT_00a519ec = object != nullptr ? gp4::thiscall_<0x00464160, void*>(object, -1) : nullptr;
    DAT_00a4fd58 = CreateGraphLine(0xffff0000, 100.0f, 10000.0f);
    DAT_00a532a4 = CreateGraphLine(0xff00ff00, 10000000.0f, 1000000000.0f);
    DAT_00a51164 = CreateGraphLine(0xff0000ff, 1.0f, 100.0f);
    DAT_00a51fa0 = CreateGraphLine(0xff0000ff, 352.0f, 35200.0f);
    DAT_00a51108 = CreateGraphLine(0xff00ffff, 1000000.0f, 100000000.0f);
    AddGraphLine(DAT_00a51164);
    AddGraphLine(DAT_00a4fd58);
    AddGraphLine(DAT_00a532a4);
    AddGraphLine(DAT_00a51fa0);
    AddGraphLine(DAT_00a51108);

    SelectLanguageFonts();
    CopyText(DAT_00a539c4, DAT_009fb2d4);
    DAT_00a5119c = Milliseconds();
    gp4::cdecl_<0x005db088, int32_t>(wadPath, TEXT(0x0064a56c), g_aTrackNames[trackIndex].Name);     // "cars.wad"
    gp4::cdecl_<0x0046b4a0, void>(wadPath);
    DAT_006458c8 = 1;
    {
        D3DLIGHT8 light;
        SetDefaultLight(&light);
    }
    gp4::thiscall_<0x0044d290, int32_t>(g_pD3DEngine, 0x89, 0);            // D3DRS_LIGHTING
    gp4::thiscall_<0x0044d290, int32_t>(g_pD3DEngine, 0x8b, 0xffa0a0a0);   // D3DRS_AMBIENT
    DrawLoadProgress();

    if (DAT_00a663d8 != 0) {
        BuildGammaTable(DAT_00a4f5c0, DAT_00a663dc);
        BuildGammaTable(DAT_00a4f7c0, DAT_00a663e8);
        BuildGammaTable(DAT_00a4f9c0, DAT_00a663f4);
    }
    gp4::cdecl_<0x00495920, void>(0, 1, 1.0f);
    ApplyTextureSettings(message);
    DAT_00a4d5e8 = DAT_00a66340 != 0;
    DrawLoadProgress();
    gp4::cdecl_<0x0045eb70, void>();
    DrawLoadProgress();
    g_pD3DDevice->GetViewport(&DAT_00a532b4);
    gp4::thiscall_<0x0044cad0, int32_t>(g_pD3DEngine, &DAT_00a532b4);
    gp4::cdecl_<0x00495c30, void>();
    DrawLoadProgress();
    DrawLoadProgress();

    EnterStep(0x0064a560);                   // "LOD manager"
    object = AllocateObject(0x46ac);
    lodManagerPointer = object != nullptr ? gp4::thiscall_<0x004aa890, LodManager*>(object, g_pD3DEngine) : nullptr;
    lodManagerPointer->Unknown3c34 = 0;
    LeaveStep();
    DrawLoadProgress();

    EnterStep(0x0064a548);                   // "CarDynamicTexture init"
    object = AllocateObject(0x99c8);
    g_pCarDynamicTexture = object != nullptr
        ? gp4::thiscall_<0x0048e0b0, void*>(object, g_pD3DEngine, g_renderTextureManager, lodManagerPointer, arrCars,
                                            &g_pTrackModel, DAT_00a66470, DAT_00a66474)
        : nullptr;
    LeaveStep();
    DrawLoadProgress();

    EnterStep(0x0064a538);                   // "CReflectedScene"
    if (DAT_00a66478 != 0) {
        const uint32_t type = DAT_00a66390;
        object = AllocateObject(0x13c);
        g_reflectedScene = object != nullptr
            ? gp4::thiscall_<0x004af130, void*>(object, g_pD3DEngine, type, static_cast<uint32_t>(DAT_00a6638c), DAT_00ae6628,
                                                DAT_00ae6644)
            : nullptr;
    }
    LeaveStep();
    DrawLoadProgress();

    if (g_pHazeManager != nullptr) gp4::thiscall_<0x004a6ed0, int32_t>(g_pHazeManager);
    EnterStep(0x0064a528);                   // "Haze manager"
    if (DAT_00a664b4 != 0 && g_pHazeManager == nullptr) {
        object = AllocateObject(0x78);
        g_pHazeManager = object != nullptr
            ? gp4::thiscall_<0x004a6560, void*>(object, g_pD3DEngine, g_renderTextureManager, static_cast<uint32_t>(DAT_00a663a0),
                                                DAT_00ae6620, DAT_00a663a4)
            : nullptr;
    }
    LeaveStep();
    DrawLoadProgress();

    EnterStep(0x0064a520);                   // "CGP4Vdu"
    void* vdu;
    if (sessionType == kSessionRace) {
        object = AllocateObject(0x30);
        vdu = object != nullptr
            ? gp4::thiscall_<0x00481810, void*>(object, g_pD3DEngine, g_renderTextureManager, g_pFontManager)
            : nullptr;
        g_pVdu = vdu;
    } else {
        vdu = g_pVdu;                        // the one of an earlier race
    }
    if (g_nView_Count == 1 && vdu != nullptr) gp4::thiscall_<0x00482020, void>(vdu);
    LeaveStep();
    DrawLoadProgress();
    gp4::cdecl_<0x00495cb0, void>();         // D3D_LoadCockpit

    EnterStep(0x0064a054);                   // "D3D_LoadCars"
    {
        // The car textures are reduced one step less than the others.
        const uint32_t reduction = Textures()->field_018;
        uint32_t carReduction;
        if (reduction == 8) carReduction = 0;
        else if (reduction == 0x10) carReduction = 8;
        else carReduction = reduction == 0x20 ? 0x10 : 0;
        Textures()->field_018 = carReduction & 0x38;
        gp4::cdecl_<0x0048d600, void>(1, DAT_00a53a64);
        Textures()->field_018 = reduction & 0x38;
    }
    LeaveStep();
    DAT_00a53a65 = 1;
    gp4::thiscall_<0x004710c0, void>(cockpitPointer);
    for (uint32_t i = 0; i < DAT_00a53a94; i++) gp4::thiscall_<0x00486dc0, void>(arrCars[i]);
    DrawLoadProgress();

    EnterStep(0x0064a508);                   // "InitVideoWallsMethod"
    gp4::cdecl_<0x004c6820, void>(g_pD3DEngine, g_renderTextureManager, DAT_00a663bc == 1, DAT_00a663c4);
    LeaveStep();
    gp4::cdecl_<0x0046b580, void>();         // Wad_Close
    gp4::cdecl_<0x005db088, int32_t>(wadPath, TEXT(0x0064a08c), g_aTrackNames[trackIndex].Name);     // "%s.wad"
    gp4::cdecl_<0x0046b4a0, void>(wadPath);
    DrawLoadProgress();
    EnterStep(0x0064a4f0);                   // "InitialiseEnvMapManager"
    gp4::cdecl_<0x004a19d0, void>(g_pD3DEngine);
    LeaveStep();
    DrawLoadProgress();

    EnterStep(0x0064a4e4);                   // "CGP4SkyText"
    object = AllocateObject(0x494);
    g_pSkyText = object != nullptr ? gp4::thiscall_<0x0047f430, void*>(object, g_pD3DEngine, g_pFontManager) : nullptr;
    LeaveStep();
    DrawLoadProgress();
    DrawLoadProgress();

    object = AllocateObject(0x2ac);
    g_pSkyDome = object != nullptr ? gp4::thiscall_<0x0046dfd0, void*>(object) : nullptr;
    {
        const float tilt = CockpitSetting(DAT_00a66370);
        const float shift = CockpitSetting(DAT_00a6636c);
        gp4::thiscall_<0x00470fa0, void>(cockpitPointer, shift, tilt);
    }
    gp4::thiscall_<0x00470f40, void>(cockpitPointer, narrow_f32(ext_i64(DAT_00a66374) * ext_f32(DAT_005f0a44)));
    gp4::thiscall_<0x0046f590, void>(cockpitPointer, 1);
    DrawLoadProgress();
    EnterStep(0x0064a4dc);                   // "CGP4Lcd"
    object = AllocateObject(0x240);
    g_pLcd = object != nullptr
        ? gp4::thiscall_<0x004798b0, void*>(object, g_pD3DEngine, g_pFontManager, cockpitPointer->WheelModeld8c)
        : nullptr;
    LeaveStep();
    DrawLoadProgress();

    {
        const char* track = g_aTrackNames[trackIndex].Name;
        gp4::cdecl_<0x005db088, int32_t>(trackPath, TEXT(0x0064a4c8), DAT_00a539c4, track, track);          // .gp4
    }
    {
        const char* track = g_aTrackNames[trackIndex].Name;
        gp4::cdecl_<0x005db088, int32_t>(visibilityPath, TEXT(0x0064a4b4), DAT_00a539c4, track, track);     // .svl
    }
    gp4::thiscall_<0x0044cb50, int32_t>(g_pD3DEngine);

    // The direction of the sun light.
    Vec3 sun;
    {
        float matrix[16];
        sun.x = 0.0f;
        sun.y = 0.0f;
        sun.z = 1.0f;
        const float yaw = SunAngle((g_wLight_SunAzimuth - 0x8000) & 0xffff);
        const float pitch = SunAngle(g_wLight_SunElevation);
        gp4::stdcall_<0x0055d1c9, void*>(matrix, yaw, pitch, 0.0f);        // D3DXMatrixRotationYawPitchRoll
        gp4::stdcall_<0x0055bdef, void*>(&sun, &sun, matrix);              // D3DXVec3TransformCoord
        gp4::stdcall_<0x0055bad9, void*>(&sun, &sun);                      // D3DXVec3Normalize
    }

    EnterStep(0x0064a4a8);                   // "Track load"
    g_nTrackModelIndex = gp4::thiscall_<0x00450cb0, int32_t>(Textures(), 3, 0);
    g_pTrackModel = MeshByIndex(g_nTrackModelIndex);
    LeaveStep();
    if (DAT_00a66344 != 0) {
        TrackModel* model = g_pTrackModel;
        model->BumpMapped23c = 1;
        model->BumpColor240 = 0xffffff;
        model->BumpColor250 = 0xd0d0d0;
        model->BumpLight244 = sun;
        for (uint32_t i = 0; i < model->MaterialCount1ec; i++) gp4::thiscall_<0x00464fb0, void>(&model->Materials1f0[i]);
    }
    g_pTrackModel->Unknown224 = 1.0f;
    g_pTrackModel->Unknown220 = 3.0f;
    g_pTrackModel->Unknown228 = 0.3f;
    EnterStep(0x0064a494);                   // "Load Collision Data"
    gp4::thiscall_<0x004526a0, int32_t>(g_pTrackModel, trackPath);
    LeaveStep();
    DrawLoadProgress();

    EnterStep(0x0064a488);                   // "Load track"
    if (g_pTrackModel->BumpMapped23c != 0) g_pTrackModel->DrawCallback1a8 = GP4_ARRAY(const void*, 0x00495a40);
    else g_pTrackModel->DrawCallback1a8 = GP4_ARRAY(const void*, 0x00495a70);
    gp4::thiscall_<0x004569d0, int32_t>(g_pTrackModel, trackPath, 0);
    gp4::cdecl_<0x00495aa0, void>();
    DrawLoadProgress();
    LeaveStep();
    DrawLoadProgress();
    if (g_pTrackModel->LightCount1d4 == 1) {
        // The track file has its own light: use it unless it shines upwards.
        const Vec3 light = g_pTrackModel->Lights1d8->Direction28;
        if (!(light.y > DAT_005f0794)) {
            const double variance = AngleInDegrees(sun, light);
            gp4::cdecl_<0x005db088, int32_t>(message, TEXT(0x0064a430), static_cast<double>(light.x),
                                            static_cast<double>(light.y), static_cast<double>(light.z), variance);
            sun = light;
        }
    }
    DAT_00a51fb4 = 3000.0f;
    gp4::thiscall_<0x00457810, uint32_t>(g_pTrackModel, 0, -1);
    DrawLoadProgress();

    EnterStep(0x0064a414);                   // "Quad tree generation (b)"
    {
        TrackModel* model = g_pTrackModel;
        QuadTree* tree = reinterpret_cast<QuadTree*>(model->QuadTree32c);
        gp4::thiscall_<0x0045c950, void>(tree, model, 5);
        DAT_00a53368 = tree;
        const uint32_t mode = DAT_00a66320;
        const bool hardware = mode == 1 || (mode == 2 && (gp4::thiscall_<0x0044a4f0, int32_t>(g_pD3DEngine) & 0xff) != 0);
        DAT_00a53368->Flag26 = hardware;
    }
    LeaveStep();

    EnterStep(0x0064a404);                   // "Env map load"
    {
        const char* track = g_aTrackNames[trackIndex].Name;
        gp4::cdecl_<0x005db088, int32_t>(path, TEXT(0x0064a3f0), DAT_00a539c4, track, track);               // .env
    }
    {
        const char* track = g_aTrackNames[trackIndex].Name;
        gp4::cdecl_<0x005db088, int32_t>(path, TEXT(0x0064a3f0), DAT_00a539c4, track, track);
    }
    gp4::cdecl_<0x004aa540, void>();
    DAT_0064b240 = sun;
    gp4::cdecl_<0x004a2a00, void>(path);
    LeaveStep();
    DrawLoadProgress();
    EnterStep(0x0064a3d4);                   // "Extract special objects (b)"
    gp4::cdecl_<0x00494f10, void>();
    LeaveStep();
    gp4::cdecl_<0x004ad3e0, void>(g_pTrackModel);
    DrawLoadProgress();
    EnterStep(0x0064a3c0);                   // "Init video walls"
    gp4::cdecl_<0x004c6950, void>(g_pTrackModel);
    LeaveStep();
    DrawLoadProgress();

    EnterStep(0x0064a3a8);                   // "Weather manager init"
    gp4::cdecl_<0x005db088, int32_t>(path, TEXT(0x0064a38c), DAT_00a539c4, g_aTrackNames[trackIndex].Name, TEXT(0x0064a3a0));
    object = AllocateObject(0x158);
    g_pWeatherManager = object != nullptr
        ? gp4::thiscall_<0x004c7d70, void*>(object, g_pD3DEngine, g_pTrackModel, DAT_00a512b8, g_pSkyDome, DAT_00a51fd0, path)
        : nullptr;
    LeaveStep();
    DrawLoadProgress();
    {
        LightingParams params;
        params.Ambient[0] = 0.8f;
        params.Ambient[1] = 0.0f;
        params.Ambient[2] = 0.2f;
        params.Unknown0c = 0.5f;
        params.Unknown10 = 0.1f;
        params.Unknown14 = 0.0f;
        params.SunDirection = sun;
        gp4::thiscall_<0x004c8070, void>(g_pWeatherManager, &params, 0);
    }
    DrawLoadProgress();
    ShareReferenceMatrix(g_pTrackModel);
    if (DAT_00a512b8 != nullptr) ShareReferenceMatrix(DAT_00a512b8);

    EnterStep(0x0064a37c);                   // "Get Horizons"
    HideHorizons();
    LeaveStep();
    DrawLoadProgress();
    EnterStep(0x0064a348);                   // "Init TV Manager (a)"
    object = AllocateObject(0x1f08);
    g_pTVManager = object != nullptr ? gp4::thiscall_<0x004bceb0, void*>(object, g_pD3DEngine, g_pFontManager) : nullptr;
    gp4::thiscall_<0x004bcfd0, void>(g_pTVManager);
    LeaveStep();

    g_nSkyNodeIdx = gp4::thiscall_<0x00457200, int32_t>(g_pTrackModel, TEXT(0x0064a344));
    EnterStep(0x0064a334);                   // "Create Sky Dome"
    {
        const float height = gp4::thiscall_<0x004c7b00, float>(g_pWeatherManager);
        gp4::thiscall_<0x0046e060, int32_t>(g_pSkyDome, g_pD3DEngine, 1, 0.0f, height);
    }
    LeaveStep();
    DrawLoadProgress();
    EnterStep(0x0064a328);                   // "Clouds init"
    gp4::thiscall_<0x00482d00, int32_t>(DAT_00a51fd0, g_pSkyDome);
    gp4::thiscall_<0x00482cf0, void>(DAT_00a51fd0);
    {
        // The bridge saves all registers; the cloud update can still see ebx, which holds the GetProcessHeap import.
        gp4::Regs regs = {};
        regs.ebx = GP4_GLOBAL(uint32_t, 0x005f02a4);
        gp4::call_regs(0x0051f36f, regs);
    }
    LeaveStep();
    DrawLoadProgress();

    EnterStep(0x0064a314);                   // "BuildReflectedMesh"
    if (DAT_00a66478 != 0) {
        DAT_00a53aa4 = MeshByIndex(gp4::thiscall_<0x00454000, int32_t>(g_pTrackModel, 1.25f, 20.0f, 1.0f));
        if (DAT_00a53aa4 != nullptr) ShareReferenceMatrix(DAT_00a53aa4);
    }
    LeaveStep();
    if (g_nSkyNodeIdx != -1) gp4::thiscall_<0x00457660, void>(g_pTrackModel, 0, g_nSkyNodeIdx);

    EnterStep(0x0064a304);                   // "CrowdManager"
    object = AllocateObject(0x7528);
    g_pCrowdManager = object != nullptr ? gp4::thiscall_<0x0046ca60, void*>(object, g_pTrackModel, g_pD3DEngine) : nullptr;
    LeaveStep();
    DrawLoadProgress();
    EnterStep(0x0064a2f4);                   // "FlagManager()"
    object = AllocateObject(0x7524);
    g_pFlagManager = object != nullptr ? gp4::thiscall_<0x0046d690, void*>(object, g_pTrackModel) : nullptr;
    LeaveStep();

    for (int32_t i = 1; i <= 16; i++) {
        gp4::cdecl_<0x005db088, int32_t>(scratch, TEXT(0x0064a2e0), i);    // "back%02d_art.tga"
        const int32_t texture = gp4::thiscall_<0x004513b0, int32_t>(Textures(), scratch);
        if (texture != -1) static_cast<TextureRecord*>(Textures()->pool_024)[texture].Flag22 = 1;
    }
    for (int32_t stage = 0; stage < g_pD3DEngine->stageCount_559; stage++) {
        gp4::thiscall_<0x0044d310, int32_t>(g_pD3DEngine, stage, 0x11, 2);     // D3DTSS_MINFILTER
        gp4::thiscall_<0x0044d310, int32_t>(g_pD3DEngine, stage, 0x10, 2);     // D3DTSS_MAGFILTER
        gp4::thiscall_<0x0044d310, int32_t>(g_pD3DEngine, stage, 0x12, 1);     // D3DTSS_MIPFILTER
    }
    DrawLoadProgress();
    object = AllocateObject(0xc);
    DAT_00a4f5a0 = object != nullptr ? gp4::thiscall_<0x004ad170, void*>(object, g_pD3DEngine) : nullptr;

    EnterStep(0x0064a2d8);                   // "Hazes"
    if (g_pHazeManager != nullptr && DAT_00a664b4 != 0) LoadHazes(scratch, message, path);
    LeaveStep();
    DrawLoadProgress();
    gp4::thiscall_<0x0044f4f0, int32_t>(Textures(), TEXT(0x0063f2f8));
    if (DAT_00a663ac & 1) LoadVisor(scratch, message);

    EnterStep(0x0064a1dc);                   // "Droplets"
    EnterStep(0x0064a1c0);                   // "droplet manager init (b)"
    if (DAT_00a663a8 != 0) {
        for (int32_t i = 0; i < 4; i++) {
            object = AllocateObject(0x214);
            g_apDropletManagers[i] = object != nullptr ? gp4::thiscall_<0x0049f080, void*>(object, g_pD3DEngine, 200) : nullptr;
        }
    }
    LeaveStep();
    LeaveStep();
    DrawLoadProgress();
    gp4::cdecl_<0x00495d70, int32_t>(0);     // D3D_LoadTrackAnimations
    DAT_00a53360 = 0;
    gp4::thiscall_<0x0044a980, void>(g_pD3DEngine);
    DrawLoadProgress();
    EnterStep(0x0064a1a8);                   // "Init Track rendering"
    gp4::cdecl_<0x004b4cb0, void>(g_pD3DEngine);
    LeaveStep();
    DrawLoadProgress();
    EnterStep(0x0064a194);                   // "Init Icon Sprites"
    gp4::cdecl_<0x004a7c00, int32_t>(g_pD3DEngine);
    LeaveStep();
    DrawLoadProgress();
    EnterStep(0x0064a178);                   // "Init Old Style Particles"
    gp4::cdecl_<0x0047b920, void>();
    LeaveStep();
    EnterStep(0x0064a16c);                   // "Init Rain"
    gp4::cdecl_<0x004ad870, void>();
    LeaveStep();
    EnterStep(0x0064a158);                   // "HWStartLightsInit"
    gp4::cdecl_<0x004b3e50, void>(g_pD3DEngine, g_pTrackModel);
    LeaveStep();
    DrawLoadProgress();

    if (g_pFireManager != nullptr) gp4::thiscall_<0x004a4b80, void>(g_pFireManager);
    EnterStep(0x0064a148);                   // "Fire manager"
    if (g_pFireManager == nullptr) {
        object = AllocateObject(0xd0);
        g_pFireManager = object != nullptr
            ? gp4::thiscall_<0x004a46c0, void*>(object, g_pD3DEngine, arrCars, &g_pTrackModel, 1, DAT_00ae6620)
            : nullptr;
    }
    LeaveStep();
    DAT_00a539cc = 0;
    for (int32_t i = 0; i < 0x16; i++) DAT_00a532f0[i] = -1;
    for (int32_t i = 0; i < 0x16; i++) DAT_00a51980[i] = -1;
    gp4::cdecl_<0x004aa580, void>();
    DAT_00a53aae = 0;
    DAT_0064590c = 1.0f;
    DrawLoadProgress();

    const uint32_t elapsed = Milliseconds() - DAT_00a5119c;
    DAT_00a5119c = elapsed;
    gp4::cdecl_<0x005db088, int32_t>(message, TEXT(0x0064a11c), narrow(ext_i64(elapsed) * ext_f32(DAT_005f0880)));
    gp4::cdecl_<0x004aa280, void>();
    DAT_00a53a5c = gp4::thiscall_<0x0044d190, const DeviceInfo*>(g_pD3DEngine, TEXT(0x0064a0fc), 1);
    gp4::cdecl_<0x0046b580, void>();         // Wad_Close
}

// The renderer objects as their constructors leave them (0x0044a310, 0x0044ed00).
#define SPEC_ENGINE \
    "0xa4dc28:ptr[0x2ba0]:{0:u32{=0x5f04b8},4:ptr[0xbb0]:{0:u32{=0x5f0504},8:u32{=0,2},0x1c*5/1:u8{=0,1}," \
    "0x24:ptr[0x1300]:{0*2/0x4c:u32{=0,1},4*2/0x4c:ptr[0x20]:{0:u32{=0x6b636162},4:u32{=0x615f3530},8:u32{=0x742e7472},12:u32{=0x6167}}@heap}@heap," \
    "0x28:ptr[0x1500]:zero@heap,0x2c:ptr[0x1000]:{0*4/4:ptr[0x360]:{" SPEC_MESH ",0x1b4:ptr" SPEC_MESH_OBJECTS "}}@heap,0x30*3/4:i32{=-1},0x3c*2/4:u32{=0x40},0x44:u32{=0x40}," \
    "0x48:u8{=0x43},0x49:u8{=0x3a},0x4b:u8{=0x5c},0x8ec:u8{=8},0x8f4:u32{=0x50},0x8f8:u32{=4},0xb80*2/4:u32{=0x40}," \
    "0xb90:ptr[0x300]:zero@heap,0xb94:ptr[0x300]:zero@heap,0xb98*2/4:i32{=-1},0xba0:u32{=0x40},0xba8:ptr[0x300]:zero@heap," \
    "0xbac:i32{=-1}},8:ptr[16]:com=IDirect3DDevice8,0x10:u32{=1},0x14:u32{=0,0x40},0x24:u32{=640},0x28:u32{=480},0x30:f32{=1.0}," \
    "0x434*256/1:u8{=0x80},0x554:u32{=3},0x559:u8{=2,4},0x55c*4/4:u32{=1,2},0x570:i32{=-1},0x574*256/1:u8{=0xff}," \
    "0x1278*256/1:u8{=0x80},0x1378*256/4:i32{=-1},0x1fa8:ptr[0x50]:bytes,0x1fc0*4/4:i32{=-1},0x24ac:u32{=0x40}," \
    "0x24b0:ptr[0x1600]:zero@heap,0x24b4:ptr[0x100]:zero@heap,0x24bc:i32{=-1}},0xa6c0fc:ptr[16]:com=IDirect3DDevice8"

// Object names: "horizon_00", "horizon_01", "horizon_31", "horxzon_..", "sky" and "bloczon_..".
#define SPEC_NAMES \
    "0*4/0x88:u32{=0x69726f68,0x78726f68,0x00796b73,0x636f6c62},4*4/0x88:u32{=0x5f6e6f7a},8*4/0x88:u32{=0x3030,0x3130,0x3133}"
// A mesh as its loader leaves it: up to four objects, three materials and two lights.
#define SPEC_MESH \
    "0x1b0:u32[0..4],0x1d0:ptr[0x228]:{" SPEC_NAMES "},0x1d4:u32{=0,1,2},0x1d8:ptr[0x100]:f32[-2..2],0x1ec:u32[0..2]," \
    "0x1f0:ptr[0x3a0]:{4*2/0x1cc:ptr[0x260]:{0x23c:u8{=0,1},0x240:u32,0x244*3/4:f32[-4..4],0x250:u32}},0x1fc:u32[0..3],0x23c:u8{=0,1}"
#define SPEC_MESH_OBJECTS \
    "[0xd0]:{0xc*4/0x34:u32[0..2],8*4/0x34:ptr[0x20]:{0:ptr[0x40]:bytes,8:ptr[0x1bc]:bytes,0x10:ptr[0x40]:zero,0x14:ptr[0x100]:bytes," \
    "0x18:ptr[0x228]:{" SPEC_NAMES "}}}"
// Session, language (copied from the game's own name that +0x80 of the font manager, a field the original never
// reads, points to; 0x0064a57c matches none; the table 0x0064a578 keeps its image values), fonts, view, light, screen.
#define SPEC_SETTINGS \
    ",0x7ad894:u32[0..16],0x64594c:u32{=1,2},0x7c2ea9:u32{=0,0x44},0x8911f6*2/2:u16,0xae6620:u32{=512,513,640,1024}," \
    "0xae6624:u32{=480,768,601},0xae6628:u32,0xae6644:u32[0..255]," \
    "0x8339b4*2/4:u32,0x8339bc:u32{=0},0x64a578:u32{=0x61707365},0x64a57c:u32{=0x6c6ff1},0x64a580:u32{=0x6c617469}," \
    "0x64a584:u32{=0x6f6e6169},0x64a588:u32{=0},0x64a58c:u32{=0x74756564},0x64a590:u32{=0x686373},0x64a594:u32{=0x6e617266}," \
    "0x64a598:u32{=0x736961e7},0x64a59c:u32{=0},0x64a5a0:u32{=0x6c676e65},0x64a5a4:u32{=0x687369}," \
    "0xa502e4:ptr[0x90]:{0x10:u32{=0,1,2,3,5},0x80:u32{=0x64a5a0,0x64a594,0x64a58c,0x64a580,0x64a578,0x64a57c}}," \
    "0xa66314:u32{=0,2,4,8},0xa66320:u32{=0,1,2},0xa66324:u32[0..3],0xa66328:u8," \
    "0xa6632c:u32{=0,1,2},0xa66330:u8,0xa66334:u32{=0,1,2},0xa66338:u32{=0,1,2},0xa66340:u32{=0,1},0xa66344:u32{=0,1}," \
    "0xa66354:u32,0xa66358*4/4:u32[0..300],0xa6636c*3/4:u32[0..200],0xa6638c:u8,0xa66390:i32[-1..6],0xa663a0:u8{=0,1}," \
    "0xa663a4:u32[0..3],0xa663a8:u32{=0,1},0xa663ac:u8{=0,1,2,3},0xa663b8:u32{=0,50,100},0xa663bc:u32{=0,1},0xa663c4:u32{=0,1}," \
    "0xa663d8:u32{=0,0,0,1},0xa663dc*9/4:u32[1..200],0xa66440:u32,0xa66444:u32{=0,1},0xa66448:u32,0xa66470*2/4:u32,0xa66478:u32{=0,1}," \
    "0x9fb2d4:u32{=0,0x5c3a43},0xa664b4:u32{=0,1,1,1},0xa66540:u32{=0,1},0xa6663c:u32{=0,1},0x82fd31:u8{=0,1}"
// What the modelled loaders leave behind (cockpit, cars, reflection model) and the managers of an earlier race.
#define SPEC_OBJECTS \
    ",0x9fb44c:ptr[16]:bytes,0xa51f9c:ptr[0x114]:bytes,0xa53a64:u8{=0,1},0xa4fcc8:ptr[0xd98]:bytes," \
    "0xa51fd8*22/4:ptr[0x4c00]:{*bytes,0x20:u32[0..3],0x24:u32{=0,1},0x168*25/0x2a0:u32{=0x19},0x16c*25/0x2a0:u32{=0x19},0x170*25/0x2a0:u32{=0x19}}," \
    "0xa512b8:nptr[0x360]:{" SPEC_MESH ",0x1b4:nptr" SPEC_MESH_OBJECTS "}," \
    "0xa53a58:nptr[0x30]:bytes,0xa53a7c:ptr[0x100]:{4:ptr[16]:bytes},0xa53a80:nptr[0xe0]:{0x1c*22/8:u8{=0,1},0xcc:u32[0..22]}," \
    "0xa51fd0:ptr[0x40500]:{0x8c:u32{=1}},0xa51410*4/4:u32,0xa519f0*346/4:u32[0..999],0x64a7c4:i32[1..8],0xa71858:f32[1..900]," \
    "0x643998*2/1:u8{=0,1},0xa4bfd8*256/4:u32,0xa4c3d8:u32{=0,1,2,3},0xa4c3dc:u32{=0,1,5,15,16,63,64,127}," \
    "0xa05c28:u32{=0},0xa05c2c:u32{=0},0xa05c30:u32{=0},0xa05c38:u32{=0},0xa05c3c:u32{=0}"
#define SPEC_CORR \
    "0xa4dc28*+4*+4:copy_always[0xa4dc28],0xa6c0fc:copy_always[0xa4dc28*+8],0x9fb44c:copy_always[0xa4dc28]," \
    "0xa53a7c*+4:copy_always[0xa4dc28],0x8339b4:copy_always[0xa502e4*+0x80*],0x8339b8:copy_always[0xa502e4*+0x80*+4]," \
    /* Exactly two of the reflected scene, the haze manager and the VDU are created, so that allocfail= hits the same objects. */ \
    "0x7c2ea9:const_if_zero[0xa66478,0x44],0xa53a7c:const_if_zero[0xa66478,0],0xa53a7c:const_if_zero[0x7c2ea9,0]," \
    "0xa664b4:const_if_zero[0xa66478,1],0xa664b4:const_if_zero[0x7c2ea9,1]"
// Empty wad indexes, so every file is opened from disk; the haze file holds the line "h 1 2 3 4 5 6 7 8".
#define SPEC_FILES \
    "*.wad!:buf[4]:{0:u32{=0}},*.hze!:buf[0x1c]:{0:u32{=0x20312068},4*6/4:u32{=0x20652065},4:u32{=0x20332032},8:u32{=0x20352034}," \
    "0xc:u32{=0x20372036},0x10:u32{=0x20652038},2*8/2:u8{=0x31,0x32,0x35,0x39}},*!:empty"

GP4_IMPL(0x00495f00, D3D_MenuToGameInit,
    "cdecl() -> void; gfields={" SPEC_ENGINE SPEC_SETTINGS SPEC_OBJECTS "}; corr={" SPEC_CORR "}; files={" SPEC_FILES "}; "
    "model=0x48d600+0x4569d0+0x450710+0x450cb0+0x45e2d0+0x4a2a00+0x4c6950+0x4798b0+0x47f430+0x46d690+0x481810+0x482020"
    "+0x48e0b0+0x4af130+0x4c7d70+0x4c8070+0x494f10+0x45c950+0x495cb0+0x4526a0+0x46ca60+0x46e060+0x51f36f+0x495d70+0x4b4cb0"
    "+0x4c6820+0x45e770+0x495c30+0x46b080+0x4762c0+0x4bceb0+0x4aa2c0; "
    "stackfill=0; comfail=off; maxinsn=5000000; wall=3600; allocfail=@14,@19,@20,@24,@25")
