#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::fchs;
using gp4::x87::fcom;
using gp4::x87::fpatan;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct Vec3 { float x, y, z; };
struct Mat4 { float m[16]; };
struct ScreenRect { int32_t left, top, right, bottom; };
struct ViewportState { uint32_t X, Y, Width, Height; float MinZ, MaxZ; };
struct SectorMask { uint32_t lo, hi; };

// View frustum that 0x00446240 fills from the view and projection matrices.
struct ViewFrustum {
    uint8_t Unknown00[0x98];
    uint32_t Unknown98;
    uint8_t Unknown9c[0x10];
    Vec3 CameraPos;
    uint8_t Unknownb8[0xc];
};
static_assert(sizeof(ViewFrustum) == 0xc4, "49 dwords");

// Block at engine+0x20e0, copied out when the flag at engine+0x20d8 is set.
struct SunLightBlock {
    uint8_t Unknown00[0x40];
    Vec3 Direction;
    uint8_t Unknown4c[0x1c];
};
static_assert(sizeof(SunLightBlock) == 0x68, "26 dwords");

// The original reuses the saved frustum's stack slot for the light block: when the engine holds no
// light block, the direction is read from what the frustum copy left there.
union FrustumOrLight {
    ViewFrustum frustum;
    SunLightBlock light;
};

// Per-pass render settings (the caller's second argument, kept at 0x00a53aa0).
struct PassSettings {
    uint32_t Fog0, Fog4, Fog8;
    uint32_t MipBias;
    uint8_t Unknown10[0x28];
    uint32_t ReflectionPass;     // +0x38
    uint8_t Unknown3c[0x10];
    uint32_t Unknown4c;
    uint8_t Unknown50;
    uint8_t Unknown51[3];
    uint32_t Unknown54;
    uint32_t DrawQueuedStream;   // +0x58
    uint32_t Unknown5c;
    uint32_t DrawSteeringWheels; // +0x60
    uint8_t Unknown64[0x10];
    uint32_t HazePass;           // +0x74
    uint8_t Unknown78[0x20];
    uint32_t Unknown98;
    uint8_t Unknown9c[0x1c];
    uint32_t ShowOwnCar;         // +0xb8
    uint32_t DrawCrowd;          // +0xbc
    uint8_t Unknownc0[8];
    uint32_t Unknownc8;
    uint8_t Unknowncc[0x2c];
    uint32_t Unknownf8;
};
static_assert(offsetof(PassSettings, Unknownf8) == 0xf8, "layout");

struct TextureEntry { uint8_t Unknown00[0x18]; uint32_t Width, Height; uint8_t Unknown20[0x2c]; };
static_assert(sizeof(TextureEntry) == 0x4c, "stride 76");
struct TextureTable { uint8_t Unknown00[0x24]; TextureEntry* Entries; };

struct RenderEngine {
    uint32_t Unknown00;
    TextureTable* Textures;
    IDirect3DDevice8* Device;
    uint8_t Unknown0c[0x528];
    uint32_t Light0Enabled;      // +0x534
    uint8_t Unknown538[0x1aa0];
    Mat4 World;                  // +0x1fd8
    uint8_t Unknown2018[0x40];
    Mat4 View;                   // +0x2058
    Mat4 Projection;             // +0x2098
    uint8_t HasSunLight;         // +0x20d8
    uint8_t Unknown20d9[7];
    SunLightBlock SunLight;      // +0x20e0
    uint8_t Unknown2148[0x2d8];
    Mat4 InverseView;            // +0x2420
    Mat4 ReflectionTexture;      // +0x2460
    uint32_t Unknown24a0;
};
static_assert(offsetof(RenderEngine, World) == 0x1fd8 && offsetof(RenderEngine, Unknown24a0) == 0x24a0, "layout");

struct WeatherManager {
    uint8_t Unknown00[0x18];
    float Unknown18, Unknown1c, Unknown20;
    uint8_t Unknown24[0xc];
    Vec3 SunColour;              // +0x30
    float FogStart;              // +0x3c
    uint32_t FogColour;          // +0x40
};

struct CarScenePart {
    uint8_t Hidden;
    uint8_t Unknown01[0x8e];
    Vec3 Position;               // car+0x364 for the root part: row 3 of its world matrix
    uint8_t Unknown9b[0x205];
};
static_assert(sizeof(CarScenePart) == 0x2a0, "stride 0x2a0");
struct CarModel {
    uint8_t Unknown00[0x20];
    uint8_t Unknown20;
    uint8_t Unknown21[3];
    uint8_t Unknown24;
    uint8_t Unknown25[0x2b0];
    CarScenePart Parts[25];      // +0x2d5
    uint8_t Unknown4475[0x557];
    uint8_t Unknown49cc, Unknown49cd, Unknown49ce, Unknown49cf;
    uint8_t Unknown49d0[0x35];
    uint8_t Hidden4a05;
    uint8_t Unknown4a06[0x4e];
    uint8_t InUse;               // +0x4a54
};
static_assert(offsetof(CarModel, Unknown49cc) == 0x49cc && offsetof(CarModel, InUse) == 0x4a54, "layout");

struct LodRecord { int32_t CarIndex; float Distance; uint8_t Unknown08[0x70]; };
static_assert(sizeof(LodRecord) == 0x78, "stride 0x78");
struct LodManager { uint8_t Unknown00[0x3c48]; uint32_t Count; LodRecord Records[1]; };

struct RenderQuad {
    uint32_t Unknown00, Texture4, Texture8, Unknown0c;
    ScreenRect Rect;             // +0x10
    uint32_t Colour;             // +0x20
};
struct ShaderParameters { uint8_t Unknown00[0x60]; float Level; uint32_t Colour; };
struct Cockpit { int32_t Mode; uint8_t Unknown04[0x44]; RenderQuad* VisorQuad; };
struct DriverEntry { char Name[0x12]; uint8_t Valid; uint8_t Unknown13[9]; };
static_assert(sizeof(DriverEntry) == 0x1c, "stride 28");
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define DAT_005f04e4 GP4_GLOBAL(float, 0x005f04e4)
#define DAT_005f051c GP4_GLOBAL(float, 0x005f051c)
#define DAT_005f0570 GP4_GLOBAL(float, 0x005f0570)
#define DAT_005f0640 GP4_GLOBAL(float, 0x005f0640)
#define DAT_005f06b4 GP4_GLOBAL(float, 0x005f06b4)
#define DAT_005f06e4 GP4_GLOBAL(float, 0x005f06e4)
#define DAT_005f0794 GP4_GLOBAL(float, 0x005f0794)
#define DAT_005f09c0 GP4_GLOBAL(double, 0x005f09c0)
#define DAT_005f09f8 GP4_GLOBAL(float, 0x005f09f8)
#define DAT_005f0a0c GP4_GLOBAL(float, 0x005f0a0c)
#define DAT_005f0a10 GP4_GLOBAL(float, 0x005f0a10)
#define DAT_005f0a78 GP4_GLOBAL(float, 0x005f0a78)
#define DAT_005f0a7c GP4_GLOBAL(float, 0x005f0a7c)
#define DAT_005f0a80 GP4_GLOBAL(float, 0x005f0a80)
#define DAT_006458cc GP4_ARRAY(uint8_t, 0x006458cc)
#define DAT_006458e8 GP4_ARRAY(uint32_t, 0x006458e8)
#define DAT_006458fc GP4_GLOBAL(int32_t, 0x006458fc)
#define g_nView_Count GP4_GLOBAL(int32_t, 0x0064594c)
#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define DAT_006459c4 GP4_GLOBAL(uint32_t, 0x006459c4)
#define DAT_006459cc GP4_GLOBAL(uint32_t, 0x006459cc)
#define DAT_006459d0 GP4_GLOBAL(uint32_t, 0x006459d0)
#define DAT_006459f0 GP4_GLOBAL(int32_t, 0x006459f0)
#define DAT_00645a7c GP4_GLOBAL(uint8_t, 0x00645a7c)
#define DAT_00645a7d GP4_GLOBAL(uint8_t, 0x00645a7d)
#define DAT_00645a7e GP4_GLOBAL(uint8_t, 0x00645a7e)
#define DAT_00645a80 GP4_ARRAY(uint8_t, 0x00645a80)
#define DAT_00645a90 GP4_GLOBAL(float, 0x00645a90)
#define DAT_00645a94 GP4_GLOBAL(float, 0x00645a94)
#define DAT_00645a98 GP4_GLOBAL(float, 0x00645a98)
#define g_bSession_OverFlag GP4_GLOBAL(uint16_t, 0x0066d870)
#define g_nTrackCam_CurrentIndex GP4_GLOBAL(uint32_t, 0x00679bd8)
#define g_nCarCam_PositionIndex GP4_GLOBAL(int32_t, 0x00679bdc)
#define g_bTvDirector_EnabledFlags GP4_GLOBAL(uint8_t, 0x007ad88e)
#define g_nGameMode GP4_GLOBAL(int32_t, 0x007ad898)
#define g_abEntry_OwnerNodeId GP4_ARRAY(uint8_t, 0x007c2a1c)
#define g_abEntry_CarIdWithFlags GP4_ARRAY(uint8_t, 0x007c2a48)
#define DAT_009fa970 GP4_GLOBAL(uint32_t, 0x009fa970)
#define DAT_009fa9ec GP4_GLOBAL(uint32_t, 0x009fa9ec)
#define g_pD3DEngine GP4_GLOBAL(RenderEngine*, 0x00a4dc28)
#define DAT_00a4dc30 GP4_ARRAY(int32_t, 0x00a4dc30)
#define DAT_00a4df50 GP4_GLOBAL(int32_t, 0x00a4df50)
#define g_pCrowdManager GP4_GLOBAL(void*, 0x00a4f558)
#define lodManagerPointer GP4_GLOBAL(LodManager*, 0x00a4f55c)
#define DAT_00a4f560 GP4_GLOBAL(Mat4, 0x00a4f560)
#define DAT_00a4fbc0 GP4_GLOBAL(uint32_t, 0x00a4fbc0)
#define cockpitPointer GP4_GLOBAL(Cockpit*, 0x00a4fcc8)
#define g_pSkyText GP4_GLOBAL(void*, 0x00a502c8)
#define g_fSunDirectStrength GP4_GLOBAL(float, 0x00a502cc)
#define g_pFontManager GP4_GLOBAL(void*, 0x00a502e4)
#define DAT_00a50ac8 GP4_GLOBAL(Mat4, 0x00a50ac8)
#define viewCameraCar GP4_ARRAY(int32_t, 0x00a5110c)
#define DAT_00a51168 GP4_ARRAY(uint32_t, 0x00a51168)
#define g_pTVManager GP4_GLOBAL(void*, 0x00a51198)
#define DAT_00a512a8 GP4_GLOBAL(SectorMask, 0x00a512a8)
#define g_pTrackModel GP4_GLOBAL(void*, 0x00a512b4)
#define DAT_00a512b8 GP4_GLOBAL(void*, 0x00a512b8)
#define g_pCarDynamicTexture GP4_GLOBAL(void*, 0x00a513c8)
#define g_reflectedScene GP4_GLOBAL(void*, 0x00a519e8)
#define DAT_00a51f58 GP4_GLOBAL(Mat4, 0x00a51f58)
#define g_renderTextureManager GP4_GLOBAL(void*, 0x00a51f9c)
#define DAT_00a51fb8 GP4_GLOBAL(SectorMask, 0x00a51fb8)
#define arrCars GP4_ARRAY(CarModel*, 0x00a51fd8)
#define DAT_00a53290 GP4_GLOBAL(uint32_t, 0x00a53290)
#define DAT_00a53294 GP4_GLOBAL(Vec3, 0x00a53294)
#define DAT_00a532a0 GP4_GLOBAL(uint32_t, 0x00a532a0)
#define DAT_00a532b4 GP4_GLOBAL(ViewportState, 0x00a532b4)
#define DAT_00a532cc GP4_GLOBAL(ViewFrustum*, 0x00a532cc)
#define DAT_00a532f0 GP4_ARRAY(uint32_t, 0x00a532f0)
#define g_pWeatherManager GP4_GLOBAL(WeatherManager*, 0x00a53348)
#define DAT_00a533f8 GP4_GLOBAL(uint32_t, 0x00a533f8)
#define DAT_00a539bc GP4_GLOBAL(uint8_t*, 0x00a539bc)
#define DAT_00a539cc GP4_GLOBAL(uint8_t, 0x00a539cc)
#define DAT_00a539d0 GP4_ARRAY(uint32_t, 0x00a539d0)
#define DAT_00a53a4c GP4_GLOBAL(uint32_t, 0x00a53a4c)
#define DAT_00a53a50 GP4_GLOBAL(RenderQuad*, 0x00a53a50)
#define DAT_00a53a54 GP4_GLOBAL(uint8_t, 0x00a53a54)
#define g_pVdu GP4_GLOBAL(void*, 0x00a53a58)
#define DAT_00a53a70 GP4_GLOBAL(uint32_t, 0x00a53a70)
#define DAT_00a53a74 GP4_GLOBAL(RenderQuad*, 0x00a53a74)
#define DAT_00a53a78 GP4_GLOBAL(RenderQuad*, 0x00a53a78)
#define g_pHazeManager GP4_GLOBAL(void*, 0x00a53a7c)
#define g_pFireManager GP4_GLOBAL(uint8_t*, 0x00a53a80)
#define g_apDropletManagers GP4_ARRAY(void*, 0x00a53a84)
#define DAT_00a53a94 GP4_GLOBAL(uint32_t, 0x00a53a94)
#define DAT_00a53a98 GP4_GLOBAL(uint32_t, 0x00a53a98)
#define DAT_00a53aa0 GP4_GLOBAL(PassSettings*, 0x00a53aa0)
#define DAT_00a53aac GP4_ARRAY(uint8_t, 0x00a53aac)
#define DAT_00a53ac8 GP4_GLOBAL(uint32_t, 0x00a53ac8)
#define g_dwView_SecondViewActive GP4_GLOBAL(uint32_t, 0x00a53ad0)
#define DAT_00a562ee GP4_GLOBAL(uint8_t, 0x00a562ee)
#define g_bRender_ShowBestLine GP4_GLOBAL(uint8_t, 0x00a562ef)
#define DAT_00a562f0 GP4_GLOBAL(uint8_t, 0x00a562f0)
#define DAT_00a562f1 GP4_GLOBAL(uint8_t, 0x00a562f1)
#define DAT_00a562f4 GP4_GLOBAL(uint32_t, 0x00a562f4)
#define DAT_00a562f8 GP4_GLOBAL(uint32_t, 0x00a562f8)
#define DAT_00a562fc GP4_GLOBAL(uint32_t, 0x00a562fc)
#define DAT_00a56300 GP4_GLOBAL(uint32_t, 0x00a56300)
#define DAT_00a56304 GP4_GLOBAL(uint32_t, 0x00a56304)
#define DAT_00a56308 GP4_GLOBAL(uint16_t, 0x00a56308)
#define DAT_00a5630b GP4_GLOBAL(uint8_t, 0x00a5630b)
#define DAT_00a6633c GP4_GLOBAL(uint32_t, 0x00a6633c)
#define DAT_00a66378 GP4_GLOBAL(uint32_t, 0x00a66378)
#define DAT_00a6637c GP4_GLOBAL(uint32_t, 0x00a6637c)
#define DAT_00a66388 GP4_GLOBAL(int32_t, 0x00a66388)
#define DAT_00a663a8 GP4_GLOBAL(uint32_t, 0x00a663a8)
#define DAT_00a663ac GP4_GLOBAL(uint32_t, 0x00a663ac)
#define DAT_00a663b0 GP4_GLOBAL(uint32_t, 0x00a663b0)
#define DAT_00a663cc GP4_GLOBAL(uint32_t, 0x00a663cc)
#define DAT_00a663d0 GP4_GLOBAL(uint32_t, 0x00a663d0)
#define DAT_00a663d4 GP4_GLOBAL(uint32_t, 0x00a663d4)
#define DAT_00a66478 GP4_GLOBAL(uint32_t, 0x00a66478)
#define DAT_00a664b4 GP4_GLOBAL(uint32_t, 0x00a664b4)
#define DAT_00a664e0 GP4_GLOBAL(uint32_t, 0x00a664e0)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(const char*, 0x00a6987c)
#define g_bView_ModeForRenderer GP4_GLOBAL(uint8_t, 0x00a6e21c)
#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)
#define DAT_00ae6624 GP4_GLOBAL(uint32_t, 0x00ae6624)
#define DAT_00b1b8dc GP4_ARRAY(DriverEntry, 0x00b1b8dc)

typedef int16_t(__stdcall* GetAsyncKeyState_t)(int32_t key);
typedef void(__fastcall* DrawModel_t)(void* self, void*, int32_t part, int32_t, int32_t);
typedef void(__fastcall* CullModel_t)(void* self, void*, ViewFrustum* frustum, uint32_t maskLo, uint32_t maskHi, int32_t);

enum : uint32_t { kFloat0_85 = 0x3f59999a, kFormatDxt5 = 0x35545844, kFormatA8R8G8B8 = 0x15 };

static __forceinline void SetRenderState(uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d290, void>(g_pD3DEngine, state, value);
}
static __forceinline void SetTextureStageState(uint32_t stage, uint32_t type, uint32_t value) {
    gp4::thiscall_<0x0044d310, void>(g_pD3DEngine, stage, type, value);
}

// Depth write and test on, less-or-equal: every sub-pass starts from this state.
static __forceinline void SetDepthDefaults() {
    SetRenderState(0xe, 1);
    SetRenderState(7, 1);
    SetRenderState(0x17, 4);
}

static __forceinline void ApplyFogState() {
    if (DAT_00a6633c != 0) {
        SetRenderState(0x8c, 3);
        SetRenderState(0x22, DAT_006459c4);
        SetRenderState(0x24, DAT_006459cc);
        SetRenderState(0x25, DAT_006459d0);
        SetRenderState(0x30, 0);
        SetRenderState(0x1c, 1);
    } else {
        SetRenderState(0x30, 0);
        SetRenderState(0x1c, 0);
    }
}

static __forceinline Ext ext_u32(uint32_t v) {
    return ext_i64(static_cast<int64_t>(static_cast<uint64_t>(v)));
}

static __forceinline void ApplyMipBias() {
    const float bias = narrow_f32((ext_u32(DAT_00a53aa0->MipBias) - ext_f32(DAT_005f051c)) * ext_f32(DAT_005f04e4) *
                                  ext_f32(DAT_005f06e4));
    if (DAT_009fa9ec != 0) {
        const uint32_t bits = *reinterpret_cast<const uint32_t*>(&bias);
        SetTextureStageState(0, 0x13, bits);
        SetTextureStageState(1, 0x13, bits);
        SetTextureStageState(2, 0x13, bits);
        SetTextureStageState(3, 0x13, bits);
    }
}

static __forceinline void EnableSunLight(uint32_t enable) {
    RenderEngine* engine = g_pD3DEngine;
    if (engine->Device->LightEnable(0, enable) >= 0) engine->Light0Enabled = enable;
}

static __forceinline void UpdateCameraSpray() {
    gp4::cdecl_<0x00494b00, void>();
    if (gp4::cdecl_<0x00494690, uint8_t>()) gp4::cdecl_<0x00494b00, void>();
}

static __forceinline int32_t CockpitVisible(int32_t viewIndex) {
    return gp4::thiscall_<0x0046fda0, int32_t>(cockpitPointer, viewIndex);
}

static __forceinline void DrawModel(void* model, int32_t part) {
    (*reinterpret_cast<DrawModel_t**>(model))[4](model, nullptr, part, 0, 0);
}

static __forceinline void HideCar(CarModel* car) {
    for (int i = 0; i < 25; i++) car->Parts[i].Hidden = 1;
    car->Hidden4a05 = 1;
}

static __forceinline const char* GetDriverName(int32_t car) {
    const uint32_t entry = DAT_00a532f0[car];
    if (g_nGameMode == 4 && (g_abEntry_CarIdWithFlags[car] & 0xc0)) {
        const uint32_t owner = g_abEntry_OwnerNodeId[car];
        if (owner < 0x16 && DAT_00b1b8dc[owner].Valid) return DAT_00b1b8dc[owner].Name;
    }
    g_dwBridgeVar_878 = entry;
    gp4::cdecl_<0x00516142, void>();
    return g_dwBridgeVar_87C;
}

static __forceinline uint32_t StringLength(const char* s) {
    uint32_t n = 0;
    while (s[n]) n++;
    return n;
}

static __forceinline bool SameRect(const ScreenRect& a, const ScreenRect& b) {
    return a.left == b.left && a.top == b.top && a.right == b.right && a.bottom == b.bottom;
}

// The CRT's __ftol.
static int32_t FloatToInt(const Ext& v) {
    gp4::Regs r = {};
    r.st_in = 1;
    gp4::x87::set_in_st(r, 0, v);
    gp4::call_regs(0x005daabc, r);
    return static_cast<int32_t>(r.eax);
}

// The CRT's pow, result kept at full precision.
static Ext Power(float base, double exponent) {
    gp4::Regs r = {};
    r.st_in = 2;
    r.st_out = 1;
    gp4::x87::set_in_st(r, 0, gp4::x87::ext(exponent));
    gp4::x87::set_in_st(r, 1, ext_f32(base));
    gp4::call_regs(0x005dbcd0, r);
    return gp4::x87::out_st(r, 0);
}

// Loads the pass's matrices, sun light and fog into the D3D engine and flushes its state cache.
static __forceinline void BeginPass(FrustumOrLight* saved, Mat4* inverseView, Vec3* sunDir, Mat4* texture,
                                    Mat4* rotation, Mat4* scale) {
    gp4::thiscall_<0x0044a980, void>(g_pD3DEngine);
    SetRenderState(0x3c, 0xffffffff);
    const PassSettings* settings = DAT_00a53aa0;
    gp4::thiscall_<0x0044cfd0, void>(g_pD3DEngine, settings->Fog0, settings->Fog0, settings->Fog4, settings->Fog8);
    gp4::cdecl_<0x0049a110, int>();

    RenderEngine* engine = g_pD3DEngine;
    engine->View = DAT_00a51f58;
    *inverseView = engine->View;
    gp4::stdcall_<0x0055c8fa, int>(inverseView, 0, inverseView);
    engine->InverseView = *inverseView;
    inverseView->m[12] = 0.0f;
    inverseView->m[13] = 0.0f;
    inverseView->m[14] = 0.0f;
    if (engine->HasSunLight) saved->light = engine->SunLight;
    gp4::thiscall_<0x00491c50, int>(sunDir, &saved->light.Direction);
    const float angle = narrow_f32(fpatan(fchs(ext_f32(sunDir->x)), fchs(ext_f32(sunDir->z))));
    gp4::stdcall_<0x0055ce65, int>(rotation, angle);
    gp4::stdcall_<0x0055c3ee, int>(inverseView, inverseView, rotation);

    static const Mat4 kTexture = {{0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                   0.0f, 0.5f, 1.0f, 0.0f, 0.5f, 0.0f, 0.0f, 1.0f}};
    *texture = kTexture;
    gp4::stdcall_<0x0055ccbb, int>(scale, static_cast<uint32_t>(kFloat0_85), static_cast<uint32_t>(kFloat0_85),
                                   static_cast<uint32_t>(kFloat0_85));
    gp4::stdcall_<0x0055c3ee, int>(texture, inverseView, texture);
    gp4::stdcall_<0x0055c3ee, int>(texture, scale, texture);
    engine->ReflectionTexture = *texture;

    engine->Device->SetTransform(2, reinterpret_cast<const D3DMATRIX*>(&DAT_00a51f58));
    engine = g_pD3DEngine;
    engine->Projection = DAT_00a50ac8;
    engine->Device->SetTransform(3, reinterpret_cast<const D3DMATRIX*>(&DAT_00a50ac8));
    g_pD3DEngine->World = DAT_00a4f560;
    gp4::thiscall_<0x004c86d0, void>(g_pWeatherManager, 0);
    const WeatherManager* weather = g_pWeatherManager;
    gp4::cdecl_<0x00498f10, void>(weather->FogStart, weather->FogColour);
    g_pD3DEngine->Unknown24a0 = 0;
    gp4::thiscall_<0x0044d440, void>(g_pD3DEngine);
}

// Name tags over the cars: each tag is the driver's picture (flag 0x10) and name (flag 8).
static __forceinline void DrawCarNameTags(uint32_t flags, uint32_t maxTags) {
    const LodManager* lod = lodManagerPointer;
    const uint32_t carCount = lod->Count;
    const LodRecord* records = lod->Records;
    const uint32_t width = DAT_00ae6620;
    const uint32_t height = DAT_00ae6624;
    float spread = 0.0f;
    if (width / height >= 2) {
        spread = narrow_f32(ext_u32(width) * ext_f32(DAT_005f0570) / ext_i32(static_cast<int32_t>(height)));
    }
    gp4::thiscall_<0x00477980, void>(g_pFontManager, 2, 3.0f, spread);
    gp4::thiscall_<0x004778a0, void>(g_pFontManager, 2, 0xff4000);
    gp4::thiscall_<0x004779a0, void>(g_pFontManager, 2, 1);
    gp4::thiscall_<0x00477a00, void>(g_pFontManager, 2, 1);
    gp4::thiscall_<0x00477a40, int>(g_pFontManager, 2, 0);
    SetRenderState(0x1d, 0);
    SetRenderState(0x1c, 0);
    SetRenderState(0x89, 0);

    uint8_t tagged[0x40];
    uint8_t count = 0;
    for (uint8_t i = 0; i < carCount; i++) {
        if (count >= maxTags) break;
        const LodRecord* record = &records[i];
        const int32_t car = record->CarIndex;
        if ((record->Distance > DAT_005f0420 || g_bView_ModeForRenderer == 0x80) &&
            record->Distance < DAT_00645a90 &&
            ((flags & 0x20) || (g_abEntry_CarIdWithFlags[car] & 0xc0))) {
            tagged[count++] = static_cast<uint8_t>(car);
        }
    }

    for (uint32_t k = count; k != 0; k--) {
        const uint32_t car = tagged[k - 1];
        Vec3 pos = arrCars[car]->Parts[0].Position;
        gp4::stdcall_<0x0055bdef, int>(&pos, &pos, &DAT_00a51f58);

        const float* proj = DAT_00a50ac8.m;
        const Ext x = ext_f32(pos.x);
        const Ext y = ext_f32(pos.y);
        const Ext z = ext_f32(pos.z);
        const Ext rhw = ext_f32(DAT_005f0428) /
                        (ext_f32(proj[11]) * z + ext_f32(proj[7]) * y + ext_f32(proj[3]) * x + ext_f32(proj[15]));
        const Ext depth = (ext_f32(proj[10]) * z + ext_f32(proj[6]) * y + x * ext_f32(proj[2]) + ext_f32(proj[14])) * rhw;
        if (fcom(depth, ext_f32(DAT_005f0420)) & 0x4100) continue;

        const float screenX = narrow_f32((z * ext_f32(proj[8]) + y * ext_f32(proj[4]) + x * ext_f32(proj[0]) +
                                          ext_f32(proj[12])) * rhw * ext_f32(DAT_005f0424) + ext_f32(DAT_005f0424));
        float screenY = narrow_f32((z * ext_f32(proj[9]) + y * ext_f32(proj[5]) + x * ext_f32(proj[1]) +
                                    ext_f32(proj[13])) * rhw * ext_f32(DAT_005f0794) + ext_f32(DAT_005f0424) -
                                   ext_f32(DAT_005f0a78));
        if (flags & 0x10) {
            uint32_t picture = DAT_00a539d0[car];
            if (picture == 0) picture = DAT_00a53a4c;
            if (picture != 0 && DAT_00a53a50 != nullptr) {
                ScreenRect rect;
                rect.left = FloatToInt(ext_u32(DAT_00a532b4.Width) * ext_f32(screenX) -
                                       ext_f32(DAT_00645a94) * ext_f32(DAT_005f0424));
                rect.top = FloatToInt(ext_u32(DAT_00a532b4.Height) * ext_f32(screenY) -
                                      ext_f32(DAT_00645a98) * ext_f32(DAT_005f0424));
                rect.right = FloatToInt(ext_i32(rect.left) + ext_f32(DAT_00645a94));
                rect.bottom = FloatToInt(ext_i32(rect.top) + ext_f32(DAT_00645a98));
                DAT_00a53a50->Rect = rect;
                DAT_00a53a50->Texture8 = picture;
                gp4::cdecl_<0x0045b920, void>(DAT_00a53a50);
                gp4::cdecl_<0x0045bd20, int>(DAT_00a53a50);
            }
            screenY = screenY - DAT_005f09f8;
        }
        if (flags & 8) {
            const char* name = GetDriverName(car);
            gp4::thiscall_<0x00477920, void>(g_pFontManager, screenX, screenY, 0, 2, name, 0);
        }
    }
}

static __forceinline void LoadTexture(const char* path, uint32_t format, uint32_t* texture) {
    IDirect3DDevice8* device = g_pD3DEngine->Device;
    const int32_t file = gp4::stdcall_<0x0046b070, int32_t>(path);
    gp4::stdcall_<0x00560857, int>(device, file, -1, -1, 1, 0, format, 1, 4, 4, 0, 0, 0, texture);
}

// Loads mp_default.tga and one mp_<driver>.tga per human entry, once.
static __forceinline void LoadDriverPictures() {
    char path[0x200];
    char name[0x40];
    DAT_00a53a50 = gp4::cdecl_<0x0045b890, RenderQuad*>(g_pD3DEngine, DAT_00645a80, -1, -1);
    const uint32_t format = DAT_009fa970 ? kFormatDxt5 : kFormatA8R8G8B8;
    const char* const defaultPath = GP4_ARRAY(const char, 0x0064a750);
    int n = 0;
    do {
        path[n] = defaultPath[n];
    } while (defaultPath[n++] != 0);
    LoadTexture(path, format, &DAT_00a53a4c);
    for (int car = 0; car < 0x16; car++) {
        if (!arrCars[car]->InUse || !(g_abEntry_CarIdWithFlags[car] & 0xc0)) continue;
        const char* driver = GetDriverName(car);
        gp4::cdecl_<0x005dba30, char*>(name, driver, 0x40);
        name[0x3f] = 0;
        for (uint32_t i = 0; i < StringLength(name); i++) {
            if (!gp4::cdecl_<0x005dd7db, int>(static_cast<int>(name[i])) && name[i] != ' ' && name[i] != '_' && name[i] != '-') {
                name[i] = '_';
            }
        }
        gp4::cdecl_<0x005db088, int>(path, GP4_ARRAY(const char, 0x0064a734), name);
        LoadTexture(path, format, &DAT_00a539d0[car]);
    }
    DAT_00a539cc = 1;
}

static __forceinline bool IsOnboardCamera(int32_t position) {
    return position == 4 || position == 1 || position == 5 || position == 6;
}

static __forceinline bool NameTagsAllowed(uint32_t flags) {
    const uint8_t mode = g_bView_ModeForRenderer;
    if (mode == 0xa0) return true;
    if (mode == 0 && !(flags & 2)) return false;
    if (flags & 4) return true;
    return mode != 0x80 && !IsOnboardCamera(g_nCarCam_PositionIndex);
}

struct PassArguments {
    int32_t ViewType;
    PassSettings* Settings;
    const Mat4* View;
    const Mat4* Projection;
    int32_t Target;              // render target slot, -1 = back buffer
    int32_t ViewIndex;
};

static __declspec(noinline) void RenderPass(const PassArguments& pass) {
    const int32_t viewType = pass.ViewType;
    PassSettings* const settings = pass.Settings;
    const Mat4* const view = pass.View;
    const Mat4* const projection = pass.Projection;
    const int32_t target = pass.Target;
    const int32_t viewIndex = pass.ViewIndex;
    ViewFrustum frustum;
    FrustumOrLight saved;
    Mat4 inverseView, texture, matrixA, matrixB;
    Vec3 sunDir;
    SectorMask maskOut;

    DAT_00a4df50 = viewIndex;
    if (viewType == 0 && viewIndex == 0) gp4::cdecl_<0x00498770, void>();
    const Mat4 savedView = DAT_00a51f58;
    const Mat4 savedProjection = DAT_00a50ac8;
    DAT_00a51f58 = *view;
    DAT_00a50ac8 = *projection;
    gp4::cdecl_<0x00446240, int>(&frustum, view, projection);
    UpdateCameraSpray();

    const uint32_t saved_a4fbc0 = DAT_00a4fbc0;
    const uint32_t saved_a532a0 = DAT_00a532a0;
    const uint32_t saved_a533f8 = DAT_00a533f8;
    const uint32_t saved_a53290 = DAT_00a53290;
    const int32_t savedViewIndex = DAT_00a4df50;
    saved.frustum = frustum;
    if (DAT_00a562f0 == 0) DAT_00a562f1 = 0;

    // Nested passes: the heat haze and the mirrors render through this function again.
    void* haze = g_pHazeManager;
    if (viewType == 0) {
        if (haze != nullptr && DAT_00a664b4 != 0 && settings->HazePass != 0) {
            const WeatherManager* weather = g_pWeatherManager;
            DAT_00a562f4 = 0;
            DAT_00a562f8 = 0;
            DAT_00a562fc = 0;
            DAT_00a56300 = 0;
            DAT_00a56304 = 0;
            DAT_00a56308 = 0;
            const Ext heat = (ext_f32(DAT_005f0428) - ext_f32(weather->Unknown20)) * Power(weather->Unknown18, DAT_005f09c0);
            float strength = narrow_f32(heat);
            if (!(fcom(heat, ext_f32(DAT_005f0a10)) & 0x4100)) {
                strength = 1.0f;
            } else if (strength > DAT_005f0a0c) {
                strength = narrow_f32((ext_f32(strength) - ext_f32(DAT_005f0a0c)) * ext_f32(DAT_005f0a80));
            } else {
                strength = 0.0f;
            }
            gp4::thiscall_<0x004a6fa0, void>(haze, strength, *view, *projection, DAT_00a4fbc0, DAT_00a533f8,
                                             DAT_00a532a0, DAT_00a53290, &frustum, 0x00499f80u);
        }
        if (DAT_00a664e0 != 0) gp4::cdecl_<0x004c7430, void>(&frustum);
    }
    DAT_00a532a0 = saved_a532a0;
    DAT_00a4fbc0 = saved_a4fbc0;
    DAT_00a533f8 = saved_a533f8;
    DAT_00a53290 = saved_a53290;
    frustum = saved.frustum;
    DAT_00a4df50 = savedViewIndex;
    DAT_00a53aa0 = settings;

    BeginPass(&saved, &inverseView, &sunDir, &texture, &matrixB, &matrixA);
    UpdateCameraSpray();
    DAT_00a51f58 = *view;
    DAT_00a50ac8 = *projection;

    if (target != -1) {
        DAT_00a532b4.X = 0;
        DAT_00a532b4.Y = 0;
        TextureTable* textures = g_pD3DEngine->Textures;
        int32_t slot = gp4::thiscall_<0x0045e770, int32_t>(g_renderTextureManager, target);
        DAT_00a532b4.Width = (slot == -1 ? nullptr : &textures->Entries[slot])->Width;
        textures = g_pD3DEngine->Textures;
        slot = gp4::thiscall_<0x0045e770, int32_t>(g_renderTextureManager, target);
        DAT_00a532b4.Height = (slot == -1 ? nullptr : &textures->Entries[slot])->Height;
        DAT_00a532b4.MinZ = 0.0f;
        DAT_00a532b4.MaxZ = 1.0f;
    } else {
        gp4::thiscall_<0x0044cb00, int>(g_pD3DEngine, &DAT_00a532b4);
    }
    UpdateCameraSpray();
    gp4::cdecl_<0x004ad6b0, void>(g_pD3DEngine, settings);

    // Track sectors seen from the camera.
    DAT_00a512a8.hi = 0;
    DAT_00a512a8.lo = 0;
    if (DAT_00645a7c != 0) {
        gp4::cdecl_<0x004c7770, uint32_t>();
        if (viewType == 0 && g_bView_ModeForRenderer == 0x80) {
            const uint32_t camera = g_nTrackCam_CurrentIndex;
            if (camera < 0x20) DAT_00a512a8.hi = 1u << (camera & 31);
            else DAT_00a512a8.lo = 1u << ((camera - 0x20) & 31);
        } else {
            DAT_00a512a8 = *gp4::thiscall_<0x004585a0, const SectorMask*>(g_pTrackModel, &maskOut, &frustum.CameraPos);
        }
        DAT_00a51fb8 = *gp4::thiscall_<0x00458640, const SectorMask*>(g_pTrackModel, &maskOut, &DAT_00a512a8);
    }

    for (uint32_t i = 0; i < DAT_00a53a94; i++) {
        CarModel* car = arrCars[i];
        if (!car->InUse) {
            HideCar(car);
        } else if (viewType == 2) {
            gp4::thiscall_<0x0048a940, void>(car, &frustum, 0x3dcccccdu, 0);
        } else {
            const Vec3 pos = car->Parts[0].Position;
            const SectorMask mask = *gp4::thiscall_<0x004585a0, const SectorMask*>(g_pTrackModel, &maskOut, &pos);
            if ((mask.lo | mask.hi) == 0 || ((mask.lo & DAT_00a51fb8.lo) | (mask.hi & DAT_00a51fb8.hi)) != 0) {
                gp4::thiscall_<0x0048a940, void>(arrCars[i], &frustum, 0x40a00000u, 1);
            } else {
                HideCar(arrCars[i]);
            }
        }
    }

    // The camera's own car is not drawn from inside it.
    bool hideOwnCar;
    if (viewType == 1) {
        if (DAT_00a6637c != 0 && settings->ShowOwnCar == 0) {
            hideOwnCar = true;
        } else if (DAT_006458fc != -1) {
            hideOwnCar = !(DAT_00a66378 & 0x80) || g_nCarCam_PositionIndex == 9 || g_nCarCam_PositionIndex == 5;
        } else {
            hideOwnCar = !(DAT_00a66378 & 0x40);
        }
    } else {
        hideOwnCar = CockpitVisible(viewIndex) ||
                     (g_bView_ModeForRenderer == 0xc0 && (g_nCarCam_PositionIndex == 9 || g_nCarCam_PositionIndex == 5));
    }
    if (hideOwnCar) {
        const int32_t own = viewCameraCar[viewIndex];
        if (own != -1) HideCar(arrCars[own]);
    }

    ScreenRect viewport;
    viewport.left = 0;
    viewport.top = 0;
    viewport.right = DAT_00a532b4.X + DAT_00a532b4.Width - DAT_00a532b4.X;
    viewport.bottom = DAT_00a532b4.Y + DAT_00a532b4.Height - DAT_00a532b4.Y;
    gp4::thiscall_<0x004aa9d0, void>(lodManagerPointer, arrCars, DAT_00a53a94, *view, *projection, &viewport,
                                     DAT_00a53aa0, viewCameraCar[viewIndex], DAT_00645a7d,
                                     static_cast<uint8_t>(g_bView_ModeForRenderer == 0), frustum.Unknown98, viewType);
    gp4::cdecl_<0x004a4660, void>(static_cast<uint8_t>(settings->Unknownf8 != 0));
    gp4::cdecl_<0x0047dae0, void>();

    {
        const LodManager* lod = lodManagerPointer;
        const LodRecord* record = lod->Records;
        for (uint32_t n = lod->Count; n != 0; n--, record++) {
            const int32_t index = record->CarIndex;
            if (viewType != 0 && viewType != 4) {
                CarModel* car = arrCars[index];
                car->Unknown49cc = 0;
                car->Unknown49cd = 0;
                car->Unknown49ce = 0;
                car->Unknown49cf = 0;
            } else {
                const uint8_t selected = DAT_006458fc != -1 && DAT_006458fc == index;
                CarModel* car = arrCars[index];
                car->Unknown49cc = 1;
                car->Unknown49cd = 1;
                car->Unknown49ce = selected;
                car->Unknown49cf = 1;
            }
        }
    }

    ApplyFogState();
    {
        const int32_t cockpitCar = CockpitVisible(viewIndex) ? viewCameraCar[viewIndex] : -1;
        gp4::cdecl_<0x004a4220, void>(settings->Unknown50, settings->Unknown4c, g_pTrackModel, cockpitCar);
    }
    SetRenderState(7, 1);
    SetRenderState(0xe, 1);
    SetRenderState(0x17, 4);
    SetRenderState(0x1c, 0);
    gp4::thiscall_<0x0048f400, void>(g_pCarDynamicTexture, DAT_00a53aa0, frustum, DAT_00a53294,
                                     &g_pWeatherManager->Unknown18, DAT_00a53a98);
    DAT_00a532cc = &frustum;
    gp4::cdecl_<0x00499fc0, void>();
    {
        void* track = g_pTrackModel;
        (*reinterpret_cast<CullModel_t**>(track))[5](track, nullptr, &frustum, DAT_00a512a8.lo, DAT_00a512a8.hi, 0);
    }

    const Vec3 sunColour = g_pWeatherManager->SunColour;
    for (uint32_t i = 0; i < DAT_00a53a94; i++) {
        CarModel* car = arrCars[i];
        if (!car->InUse) continue;
        const Ext sum = ext_f32(g_pWeatherManager->Unknown1c) * ext_f32(DAT_005f0640) + ext_f32(g_fSunDirectStrength);
        const uint32_t order = fcom(ext_f32(DAT_005f0428), sum) & 0x500;
        const float strength = order == 0x100 ? 1.0f : narrow_f32(sum);
        gp4::thiscall_<0x0048ac10, void>(car, DAT_00a53294, sunColour, strength);
    }

    BeginPass(&saved, &inverseView, &sunDir, &texture, &matrixA, &matrixB);
    gp4::thiscall_<0x004c86d0, void>(g_pWeatherManager, 0);

    // Render-to-texture passes, before the scene begins.
    DAT_00a562ee = 0;
    DAT_00a53aac[DAT_00a4df50] = 0;
    if (DAT_00a66478 != 0 && DAT_00a53aa0->ReflectionPass != 0) {
        gp4::cdecl_<0x004999c0, void>(frustum, viewType, 0x005ae990u);
    }
    ApplyFogState();
    if (DAT_00a53aac[DAT_00a4df50] != 0) gp4::thiscall_<0x004b06f0, void>(g_reflectedScene);
    gp4::thiscall_<0x00490540, void>(g_pCarDynamicTexture);
    if (viewType == 0 && DAT_00a663a8 != 0) gp4::cdecl_<0x0049d600, void>(DAT_00a4df50);

    DAT_006459f0 = target;
    const uint8_t begun = target != -1
        ? gp4::thiscall_<0x0045e5e0, uint8_t>(g_renderTextureManager, target, 0, 3, 0, 0x3f800000, 0)
        : gp4::thiscall_<0x0044ad60, uint8_t>(g_pD3DEngine, 1);
    if (begun) {
        gp4::cdecl_<0x00499dc0, uint8_t>();
        if (DAT_00a53a54 == 2) {
            SetRenderState(8, 2);
            SetRenderState(9, 1);
        } else {
            SetRenderState(8, 3);
            SetRenderState(9, 2);
        }
        SetRenderState(7, 1);
        g_pD3DEngine->Unknown24a0 = 0;
        {
            const float cloud = g_pWeatherManager->Unknown1c;
            float level;
            if (cloud == DAT_005f0420) {
                level = 1.0f;
            } else if (cloud < DAT_005f06b4) {
                level = narrow_f32(ext_f32(DAT_005f0428) - (ext_f32(cloud) + ext_f32(cloud)));
            } else {
                level = narrow_f32((ext_f32(DAT_005f0428) -
                                    (ext_f32(cloud) - ext_f32(DAT_005f06b4)) * ext_f32(DAT_005f0a7c)) * ext_f32(DAT_005f0424));
            }
            gp4::cdecl_<0x0045ee70, ShaderParameters*>(7)->Level = level;
        }
        if (DAT_00a53aac[DAT_00a4df50] != 0) gp4::thiscall_<0x004b09f0, void>(g_reflectedScene);
        ApplyMipBias();
        SetRenderState(0x89, 1);
        SetRenderState(0x2f, 0);
        EnableSunLight(1);
        ApplyFogState();
        if (settings->Unknown98 != 0) {
            gp4::cdecl_<0x004b50b0, void>(g_pD3DEngine, viewType);
            ApplyMipBias();
        }
        SetRenderState(7, 1);
        SetRenderState(0xe, 0);
        SetRenderState(0x17, 4);
        if (g_bRender_ShowBestLine != 0 && g_bView_ModeForRenderer != 0x80 && g_pTrackModel != nullptr) {
            for (uint32_t i = 0; i < DAT_00a53ac8; i++) {
                const int32_t part = DAT_00a4dc30[i];
                if (part != -1 && !gp4::thiscall_<0x00457790, uint8_t>(g_pTrackModel, part)) {
                    DrawModel(g_pTrackModel, DAT_00a4dc30[i]);
                }
            }
        }
        SetRenderState(0xe, 1);
        SetRenderState(0x89, 0);
        EnableSunLight(0);
        gp4::thiscall_<0x004c86d0, void>(g_pWeatherManager, 0);
        ApplyFogState();
        {
            const uint32_t grey = FloatToInt(ext_f32(g_pWeatherManager->Unknown18) * ext_f32(DAT_005f0448));
            const uint32_t colour = (((grey << 8) | grey) << 8) | grey;
            gp4::cdecl_<0x0045ee70, ShaderParameters*>(0xb)->Colour = colour;
        }

        SetDepthDefaults();
        DrawModel(g_pTrackModel, -1);
        gp4::cdecl_<0x004990b0, void>(&frustum, static_cast<uint8_t>(viewType != 2), 0, 0x3f800000u, 1);
        SetDepthDefaults();
        if (viewType == 0 && g_pHazeManager != nullptr) gp4::thiscall_<0x004a7b70, void>(g_pHazeManager);
        SetDepthDefaults();
        if (g_pFireManager[0xcc] > 0) gp4::thiscall_<0x004a5180, void>(g_pFireManager, &frustum, DAT_00a53294);
        SetDepthDefaults();
        gp4::cdecl_<0x0049c860, void>(viewIndex, &frustum, viewType);
        SetDepthDefaults();
        if (*DAT_00a539bc == 0) {
            gp4::thiscall_<0x004f2dc0, void>(DAT_00a539bc, viewType, frustum, DAT_00a51f58);
            if (settings->Unknownc8 != 0) gp4::thiscall_<0x004f3780, int>(DAT_00a539bc);
        }
        SetDepthDefaults();
        SetRenderState(0x1c, 0);
        gp4::thiscall_<0x004923d0, void>(g_pCarDynamicTexture, &g_pWeatherManager->Unknown18, DAT_00a53a70,
                                         static_cast<uint8_t>(viewType != 3));
        SetDepthDefaults();
        if (settings->DrawCrowd != 0) gp4::thiscall_<0x0046d530, void>(g_pCrowdManager, &frustum);
        SetDepthDefaults();
        if (DAT_00a512b8 != nullptr) DrawModel(DAT_00a512b8, -1);
        SetDepthDefaults();
        gp4::thiscall_<0x0044c080, void>(g_pD3DEngine);
        if (DAT_00a53a54 == 1) {
            SetRenderState(8, 3);
            SetRenderState(9, 2);
        }
        if (DAT_00a53aa0->DrawSteeringWheels != 0) {
            const int32_t cockpitCar = CockpitVisible(viewIndex) ? viewCameraCar[viewIndex] : -1;
            gp4::cdecl_<0x0048b390, void>(g_pD3DEngine, cockpitCar);
        }
        SetTextureStageState(1, 0x18, 0);
        SetTextureStageState(0, 0x18, 0);
        SetRenderState(0x89, 0);
        if (settings->Unknown5c != 0) gp4::cdecl_<0x0048cbf0, void>(g_pD3DEngine, -1, 0);
        if (settings->DrawQueuedStream != 0) gp4::cdecl_<0x004ae2c0, int>();
        if (settings->Unknown54 != 0) {
            SetRenderState(0x1c, 0);
            gp4::cdecl_<0x0047d500, void>(g_pD3DEngine);
            ApplyFogState();
        }
        gp4::thiscall_<0x0044c080, void>(g_pD3DEngine);
        gp4::cdecl_<0x004b3f60, void>(g_pD3DEngine, 0);
        if ((viewType == 0 || viewType == 4) && g_pVdu != nullptr) gp4::thiscall_<0x00481bc0, void>(g_pVdu);

        if (viewType == 1 && DAT_006458fc == -1) {
            bool showVisor;
            if (DAT_00a66378 & 4) {
                showVisor = gp4::thiscall_<0x004a4b50, uint8_t>(g_pFireManager, viewCameraCar[viewIndex]) != 0;
            } else {
                showVisor = (DAT_00a66378 & 3) != 0;
            }
            if (showVisor) {
                RenderQuad* quad = cockpitPointer->VisorQuad;
                if (quad != nullptr) {
                    const uint32_t colour = (DAT_00a66378 & 1) ? 0xa0ffffffu : 0xffffffffu;
                    if (quad->Colour != colour) {
                        quad->Colour = colour;
                        gp4::cdecl_<0x0045b920, void>(quad);
                    }
                    gp4::cdecl_<0x0045bd20, int>(quad);
                }
            }
        }

        bool cockpitDrawn = false;
        if (viewType != 2 && viewType != 1 && viewType != 3) {
            if (CockpitVisible(viewIndex) && cockpitPointer->Mode != 1) {
                gp4::cdecl_<0x0049cc70, void>(viewIndex);
                cockpitDrawn = true;
            }
        }
        gp4::thiscall_<0x0044c080, void>(g_pD3DEngine);
        if (cockpitDrawn) gp4::cdecl_<0x0049ce40, void>(viewIndex);

        if (DAT_00a663a8 != 0 && g_dwView_SecondViewActive == 0 && viewType == 0) {
            if (DAT_00a663ac != 0 || !CockpitVisible(viewIndex)) {
                const uint32_t slot = DAT_006458e8[currentView];
                if (slot < 4) {
                    void* droplets = g_apDropletManagers[slot];
                    if (droplets != nullptr) gp4::thiscall_<0x004a0f50, void>(droplets);
                }
            }
        }

        // Visor strips over the top quarter and the bottom fifth of the cockpit view.
        if ((viewType == 0 || viewType == 4) && CockpitVisible(viewIndex) && DAT_00a53a74 != nullptr && (DAT_00a663ac & 1)) {
            const CarModel* car = arrCars[viewCameraCar[viewIndex]];
            ScreenRect rect;
            rect.left = DAT_00a532b4.X;
            rect.top = DAT_00a532b4.Y;
            const uint32_t strip = DAT_00a51168[DAT_006458cc[car->Unknown24 + car->Unknown20 * 2]];
            rect.right = rect.left + DAT_00a532b4.Width;
            rect.bottom = (DAT_00a532b4.Height >> 2) + rect.top;
            if (!SameRect(DAT_00a53a74->Rect, rect) || DAT_00a53a74->Texture4 != strip) {
                DAT_00a53a74->Texture4 = strip;
                DAT_00a53a74->Rect = rect;
                gp4::cdecl_<0x0045b920, void>(DAT_00a53a74);
            }
            gp4::cdecl_<0x0045bd20, int>(DAT_00a53a74);
            if (DAT_00a53a78 != nullptr) {
                rect.left = DAT_00a532b4.X;
                rect.right = DAT_00a532b4.Width + rect.left;
                rect.bottom = DAT_00a532b4.Height + DAT_00a532b4.Y;
                rect.top = rect.bottom - DAT_00a532b4.Height / 5;
                if (!SameRect(DAT_00a53a78->Rect, rect)) {
                    DAT_00a53a78->Rect = rect;
                    gp4::cdecl_<0x0045b920, void>(DAT_00a53a78);
                }
                gp4::cdecl_<0x0045bd20, int>(DAT_00a53a78);
            }
        }

        bool drawFinalOverlay;
        if (g_dwView_SecondViewActive != 0 && viewType == 4) {
            if (g_bSession_OverFlag != 0) gp4::thiscall_<0x0047fd00, void>(g_pSkyText, 1, 0);
            drawFinalOverlay = true;
        } else if (viewType == 0) {
            SetRenderState(0x89, 0);
            EnableSunLight(0);
            SetRenderState(7, 0);
            SetRenderState(0x1d, 0);
            uint8_t tvHudDrawn = 0;
            if (DAT_00645a7e != 0 && DAT_00a663b0 != 0) {
                const uint32_t tagFlags = DAT_00a663d0;
                const uint32_t maxTags = DAT_00a663d4;
                if (tagFlags & 1) {
                    if (DAT_00a539cc == 0 && (tagFlags & 0x10)) LoadDriverPictures();
                    if (NameTagsAllowed(tagFlags)) DrawCarNameTags(tagFlags, maxTags);
                }
                if (DAT_00a663cc != 0) {
                    const uint8_t mode = g_bView_ModeForRenderer;
                    if (mode == 0xa0 || (mode != 0 && mode != 0x80 && !IsOnboardCamera(g_nCarCam_PositionIndex))) {
                        tvHudDrawn = gp4::thiscall_<0x004bcfe0, uint8_t>(g_pTVManager);
                    }
                    if (CockpitVisible(viewIndex) == 1) {
                        gp4::thiscall_<0x0047fd00, void>(g_pSkyText, 1, 1);
                    } else if (g_bView_ModeForRenderer == 0x80 || g_bTvDirector_EnabledFlags != 0) {
                        gp4::thiscall_<0x004bd040, void>(g_pTVManager);
                        gp4::thiscall_<0x0047fd00, void>(g_pSkyText, 0, 0);
                    } else {
                        gp4::thiscall_<0x0047fd00, void>(g_pSkyText, 1, 0);
                    }
                } else {
                    gp4::thiscall_<0x0047fd00, void>(g_pSkyText, 1, 0);
                }
            }
            if (g_dwView_SecondViewActive == 0) {
                if (DAT_00a66388 != 0 && tvHudDrawn) {
                    gp4::thiscall_<0x004bd030, int>(g_pTVManager, 1);
                } else if (DAT_00a66388 == 2 && g_bView_ModeForRenderer != 0x80) {
                    gp4::thiscall_<0x004bd030, int>(g_pTVManager, 0);
                }
            }
            drawFinalOverlay = g_dwView_SecondViewActive == 0;
        } else {
            drawFinalOverlay = viewType == 4;
        }
        if (drawFinalOverlay) gp4::cdecl_<0x004a7d20, int>(g_pD3DEngine);
        if (viewType == 3) {
            const uint32_t quad = gp4::cdecl_<0x004c7760, uint32_t>();
            if (quad != 0) gp4::cdecl_<0x0045bd20, int>(quad);
        }
        if (DAT_00a53a54 == 2) {
            SetRenderState(8, 3);
            SetRenderState(9, 2);
        }

        // The N key switches the VDU page of the second view.
        if (GP4_IAT(GetAsyncKeyState_t, 0x005f02c8)(0x4e) & 0x8000) {
            if (g_nView_Count == 1 && currentView == 2 && DAT_00a5630b == 0) {
                if (g_pVdu != nullptr && g_dwView_SecondViewActive != 0 && g_bView_ModeForRenderer == 0) {
                    gp4::thiscall_<0x00481980, void>(g_pVdu);
                }
                DAT_00a5630b = 1;
            }
        } else {
            DAT_00a5630b = 0;
        }

        if (DAT_006459f0 != -1) gp4::thiscall_<0x0045e740, void>(g_renderTextureManager);
        else gp4::thiscall_<0x0044c4c0, int>(g_pD3DEngine, 1);
    }

    DAT_00a51f58 = savedView;
    DAT_00a50ac8 = savedProjection;
}

// Renders one view: culls the scene, draws every layer into the back buffer (or into render target
// `target`), then the overlays of view types 0 (main view) and 4.
// The original leaves its argument slots untouched, so the body runs in its own frame.
// Function name and the g_* globals after gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0049a1a0
void __cdecl ProcessCarRenderPass(int32_t viewType, PassSettings* settings, const Mat4* view, const Mat4* projection,
                                  int32_t target, int32_t viewIndex) {
    const PassArguments pass = {viewType, settings, view, projection, target, viewIndex};
    RenderPass(pass);
}

// Input state, one macro per object of the frame.
#define SPEC_ENGINE \
    "0xa4dc28:ptr[0x2ba0]:{0:u32{=0x5f04b8},4:ptr[0xbb0]:{36:ptr[0x4c0]:{24*16/76:u32{=64,128,256}," \
    "28*16/76:u32{=64,128,256},0x38*16/76:u32{=0,0x40,0x80},0x40*16/76:ptr[16]:com=IDirect3DSurface8," \
    "72*16/76:i32{=-1}},0xb80:u32{=2},0xb90:ptr[0x18]:{8:u32{=0,1},20:u32{=0,1}}@heap,0xb98:i32[-1..1]}," \
    "8:ptr[16]:com=IDirect3DDevice8,28*2/4:u32{=0,8},36:u32{=640,1024}," \
    "40:u32{=480,768},48:f32{=1.0},0x34*256/4:u32{=0,1,2},0x434*256/1:u8{=0,0x80},0x534*8/4:u32{=0,1}," \
    "0x554:u32{=3},0x559:u8{=2,4},0x574*256/1:u8{=0xff},0xe78*256/4:u32{=0,1,2},0x1278*256/1:u8{=0,0x80}," \
    "0x1378*256/4:i32{=-1},0x1f7c*8/4:u32{=0,0x40},0x1f9c*8/1:u8{=0,1,0x80},0x1fa4:u8{=0,1}," \
    "0x1fa8:ptr[0x50]:bytes,0x1fac:u8{=0,1,0x80},0x1fd8*48/4:f32[-2..2],0x20d8:u8{=0,1},0x20e0*26/4:f32[-2..2]," \
    "0x24ac:u32{=64},0x24b0:ptr[0x1600]:u32{=0},0x24b4:ptr[256]:u32{=0}},"
#define SPEC_WEATHER \
    "0xa53348:ptr[0x140]:{4:ptr[16]:bytes,8*16/4:f32{=0,0.25,0.5,1},24:f32[0..1]," \
    "0x1c:f32{=0,0,0.05,0.25,0.75,1},32:f32{=0,0,0.1,0.5},0x48:u32,0x4c*7/4:f32{=0,0.5},0x68*26/4:f32[-2..2],0xd0:f32{=0,0.5}},"
#define SPEC_TRACK \
    "0xa512b4:ptr[0x298]:{0:u32{=0x5f0548},0x1ac:ptr[16]:bytes,0x1dc:u32{=0,0,0,1,4}," \
    "0x1e0:ptr[0x1b0]:{8*5/84:u32[0..0x44],0xc*5/84:u32[0..2],16*5/84:u32[0..2]," \
    "20*5/84:f32{=0.5,2,1e30},24*5/84:f32{=0,0.5,2},28*5/84:f32{=0,0.5,2}}},"
#define SPEC_CARS \
    "0xa53a94:u32{=0,1,3,3,3,3},0xa51fd4*5/4:ptr[0x5000]:{24:ptr[16]:bytes,32:u8{=0,1},36:u8{=0,1}," \
    "0x168*25/672:u32{=25},0x16c*25/672:u32{=25},0x170*25/672:u32{=25}," \
    "0x174*25/672:u8{=0,1},0x178*25/672:ptr[0xc0]:u32[0..3],0x1b4*12/4:f32[-1..1]," \
    "0x2d4*25/672:u8{=0,1},0x334*15/4:f32[-1..1],0x374*15/4:f32[-1..1],0x370*2/64:f32{=1},0xd0:i32{=-1,0,1}," \
    "0x4a30:ptr[64]:{48:u32{=0,0x7f,0xff}},0x4a54:u8[0..5],0x4a58:u32[0..100]}," \
    "0xa51fe8*18/4:ptr[0x5000]:u32{=0},0xa5110c*4/4:i32{=0,1,2,3,-1}," \
    "0xa4f55c:ptr[0x4800]:{0x3c38:u8{=0xff},0x3c44:u32[0..3],0x3c48:u32[0..3],0x3c4c*4/120:u32[0..2]," \
    "0x3c50*4/120:f32[-20..99],0x3cb4*4/120:f32[0..1],0x3cb9*4/120:u8{=0,1},0x3cba*4/120:u8{=0,1}," \
    "0x3cbb*4/120:u8{=0,1},0x3cc1*4/120:u8{=0,1},0x469c:ptr[256]:u32[0..100],0x46a0:u8{=0,1}},"
#define SPEC_QUAD \
    ":nptr[0xb0]:{0:ptr[16]:bytes,4:i32[0..3],8:u32[0..2],0xc:nptr[16]:com=IDirect3DVertexBuffer8," \
    "16*4/4:i32[0..800],32:i32{=-1,-1593835521},36*4/1:u8{=0,1},40*12/4:f32[-8..8]}"
#define SPEC_STATE \
    ",0xa4d5e8:u8{=0,1},0xa58ad8:u32,0xa6633c:u32{=0,1},0xa66378:u32{=0,1,2,4,5,5,4,64,128,192}," \
    "0xa6637c:u32{=0,1},0xa66388:u32{=0,1,2},0xa663a8*2/4:u32{=0,1,1,1},0xa663b0:u32[0..9],0xa663cc:u32{=0,1,1}," \
    "0xa663d0:u32{=0,63,47,43,55,13,27,47},0xa663d4:u32[0..4],0xa539cc:u8{=0,1,1,1}," \
    "0xa532f0*22/4:u32[0..21],0x7ad898:u32{=0,4,4},0x7c2a1c*22/1:u8{=0,1,2,0x16},0xb1b8ee*22/28:u8{=0,1}," \
    "0xb1b8dc*22/28:u32{=0,0x5f2d2141,0x206142},0x9fa970:u32{=0,1}," \
    "0xa539d0*22/4:u32[0..9],0xa717cc:nptr[16]:u32{=0},0xa53a4c:u32{=0,1},0xa53a50" SPEC_QUAD ",0xa53a74*2/4" SPEC_QUAD "," \
    "0xa4b860:u8{=1},0xa502c8:ptr[256]:bytes,0x7c2e6c:u8{=1},0xae6620:u32{=640,2048},0xae6624:u32{=480,768}," \
    "0xa502e4:ptr[12]:{0*3/4:ptr[0xb30]:{36*2/4:f32{=1},0x470:ptr[16]:com=IDirect3DVertexBuffer8,0x474:ptr[16]:bytes}}," \
    "0xa51198:ptr[0x1f00]:{0*2/4:ptr[16]:bytes,60:ptr[16]:com=IDirect3DVertexBuffer8,92:u32{=0},0x1cc0:u32{=16},0x1cd0:u32{=0,1},0x1ee8:u32{=0,1}}," \
    "0x7c2a48*22/1:u8{=0,1,64,65,129},0x645a90:f32{=1,200,9e9,9e9},0xa664b4:u32{=0,1,1},0xa664e0:u32{=0,1}," \
    "0xa66478:u32{=0,1},0xa6c0f8:u32[0..8],0xa519e8:ptr[0x140]:{4:ptr[16]:bytes},0xa53a7c:nptr[0x58]:{4:ptr[16]:bytes,16:u8{=0}," \
    "20*3/4:ptr[0x48]:{8:u32,16*3/4:f32[-10..10],64:u8{=0,1},0x44:u32{=0}},0x54:u8[0..3]}," \
    "0xa6e21c:u8{=0,0,128,160,192,64},0x6458fc:i32{=-1,-1,0,1},0x64594c:u32{=1,1,2},0x645950:u32{=1,2,2}," \
    "0x645a7c*3/1:u8[0..5],0x679bd8:u32{=0,5,0x20,0x25},0x679bdc:i32{=0,1,4,5,6,9},0x7ad88e:u8{=0,1}," \
    "0x9fa9ec:u32{=0,1},0xa4dc30*8/4:i32{=-1,0,1,2},0xa53ac8:u32[0..4],0xa502cc:f32{=0,0.5,1}," \
    "0xa4f560*16/4:f32[-2..2],0xa53294*3/4:f32[-1..1],0xa53a54:u8{=0,1,2},0xa53a70:f32{=0,0.5,1}," \
    "0xa53ad0:u32{=0,1},0xa562ef*29/1:u8{=0,1},0xa53aac*4/1:u8{=0,1},0x66d870:u16{=0,1},0xa51168*8/4:u32[0..3]," \
    "0x6458cc*8/1:u8[0..3],0xa51f58*16/4:f32[-2..2],0xa50ac8*16/4:f32[-2..2],0xa51fb4:f32[-2..2]," \
    "0xa53288:f32{=1,2},0xa532d0:f32{=1,1.5},0x6459d4*4/4:f32{=0.5,1,2},0xa4fbc0:u32,0xa532a0:u32," \
    "0xa533f8:u32,0xa53290:u32,0x6450a4:f32{=0,0.5,1},0x6450a8*2/1:u8{=0,1},0x6450b0:u8{=0,1}," \
    "0xa64e74:f32{=0,1,2.5},0xa64e6c:f32[-16..16]," \
    "0xa512b8:nptr[64]:{0:ptr[32]:{16:u32{=0x4d4c70}}},0xa53a58:ptr[0x30]:{0:ptr[0x60]:bytes,8:u8{=0,1}," \
    "9:u8{=0,1,2},0xa:u8{=0},0xc:ptr[16]:bytes,16:ptr[64]:{0:ptr[32]:{16:u32{=0x4d4c70}}}}," \
    "0x645954:u32{=0},0xa4f558:ptr[0x60]:{0x55:u8{=1}},0x679d30:ptr[0x41c]:bytes," \
    "0xa53a84*4/4:u32{=0xa57000},0x6458e0*6/4:u32[0..3],0xa57004:ptr[16]:bytes,0xa57008:u32[0..4]," \
    "0xa5700c:ptr[0x1c0]:{4*4/112:i32[1..20],8*4/112:u32[0..10],0xc*4/112:u32[0..9],16*4/112:f32{=0,1,100}," \
    "20*4/112:i32{=-1,0,1,2}},0xa57014:f32{=0.0,0.5,1.5},0xa57018:i32{=-1,0},0xa56598:u32{=0xa57000}," \
    "0xa56534:ptr[16]:com=IDirect3DVertexBuffer8,0xa6c0fc:ptr[16]:com=IDirect3DDevice8,0x9fb3e4:ptr[16]:bytes"
#define SPEC_SETTINGS \
    "ptr[256]:{0*3/4:u32{=1,2,3},0xc:u32[0..20],16:u32[0..1000],20:u32[0..200],24*2/4:u32[0..1000]," \
    "40:u32{=0,1,3,3},0x2c:u32{=0,1},48:i32[0..3],56:u32{=0,1},76:u32,0x50:u8{=0,1,2},0x54*36/4:u32{=0,1}," \
    "0xf0:u32[0..99999],0xf4:u32{=50,100,200},0xf8:u32{=0,1}}"
#define SPEC_CREWS \
    "0xa539bc:ptr[0x660]:{0:u8{=0,1},20:ptr[16]:i32[0..2],24:ptr[16]:u32{=0},48:i32{=0},52:u32{=0},0xe8:ptr[16]:bytes," \
    "0x184:u8{=0,1},0x188:ptr[0xf0]:u32{=0},0x224:u32{=0,1},0x650:ptr[256]:u32{=0}}," \
    "0xaa0820:ptr[64]:f32,"
// One flat ground triangle pair around the origin, so the camera can touch the ground.
#define SPEC_GROUND \
    ",0x9fb0bc:ptr[48]:{0*2/24:u16{=0},2*2/24:u16{=1},4*2/24:u16{=2},6*2/24:u16{=2,4,8,16},8*2/24:f32[-1..1]," \
    "12*2/24:f32[0.5..1],16*2/24:f32[-1..1],20*2/24:f32[-3..3]}"
#define SPEC_OBJECTS \
    "0xa51f9c:ptr[256]:{4:ptr[16]:bytes,0xc:ptr[256]:{0*8/28:u32[0..640],4*8/28:u32[0..480]," \
    "0xc*8/28:u32{=0x4b,0x4d},16*8/28:i32{=-1},24*8/28:u32[0..3]},20:ptr[64]:u32[0..3]," \
    "24:u32[0..3],64:i32{=-1}}," \
    "0xa4fcc8:ptr[0xd90]:{0:u32{=0,1},0x48" SPEC_QUAD ",76:ptr[16]:bytes,0x98*294/4:u32{=0,1}," \
    "0x530*294/4:i32{=-1,0,1,2,3},0x9c8*294/1:u8{=0,1}," \
    "0xd88*2/4:ptr[0x210]:{0:ptr[32]:{16:u32{=0x4d4c70,0x4d4c90}},0x1b0:i32[0..4],0x1b4:ptr[0xd8]:" \
    "{8*4/52:ptr[32]:{0:ptr[256]:bytes},0xc*4/52:i32[0..5]}}}," \
    "0xa53358:ptr[0x240]:{0:ptr[0x2a0]:{0x1b0:u32{=0,1},0x1c0:ptr[0x200]+0x100:{0*128/4:f32{=0,1,2.5,-3}}," \
    "0x1c4:ptr[64]:{0*4/12:i32{=-1}},0x1d0:ptr[0x440]:u8{0x4c,0x43,0x44,0}}," \
    "8:ptr[16]:{0*3/4:ptr[0xb30]:{0x468:i32{=-1},0x470:ptr[16]:com=IDirect3DVertexBuffer8," \
    "0x474:ptr[0x2060]:{8:ptr[16]:com=IDirect3DDevice8}}}}," \
    "0xa513c8:ptr[0x99c0]:{0xc:ptr[16]:bytes,20:ptr[16]:bytes,24:ptr[16]:bytes,0x4a0:i32{=-1}," \
    "0x4d8:u32{=36},0x9948:ptr[0x4000]:bytes,0x994c:u32[0..3],0x15f4:ptr[16]:{0:ptr[256]:bytes}," \
    "0x15f8:u32{=0xa51fd8},0x8b2c*2/4:u32,0x8b34:ptr[16]:com=IDirect3DVertexBuffer8}," \
    "0x9fb3f8*20/4:ptr[256]:bytes," \
    "0xa53a80:ptr[256]:{4:ptr[16]:bytes,8:u32{=0xa51fd8},28*22/8:u8{=0,1}," \
    "0x20*22/8:ptr[256]:{4:u32[0..3],16*3/4:f32[-9..9],52:f32[0..10]},0xcc:u8{=0,1}}," SPEC_CREWS \
    "0xa4f5a0:ptr[16]:layout=didev_004ad3d0,0xa53980:ptr[256]:u32{=0}"
// Every object of the frame holds the one engine (0x00a4dc28), LOD manager and render target manager.
#define SPEC_CORR \
    "0xa4dc28*+4*+4:copy_always[0xa4dc28],0xa53348*+4:copy_always[0xa4dc28],0xa51f9c*+4:copy_always[0xa4dc28]," \
    "0xa513c8*+0xc:copy_always[0xa4dc28],0xa513c8*+20:copy_always[0xa4f55c]," \
    "0xa513c8*+24:copy_always[0xa51f9c],0xa51fd4#5/4*+24:copy_always[0xa4dc28]," \
    "0xa4fcc8*+76:copy_always[0xa4dc28],0xa4fcc8*+72*+0:copy_always[0xa4dc28]," \
    "0xa53a74#2/4*+0:copy_always[0xa4dc28],0xa53a58*+0xc:copy_always[0xa4dc28]," \
    "0xa53a50*+0:copy_always[0xa4dc28],0xa57004:copy_always[0xa4dc28],0xa53a80*+4:copy_always[0xa4dc28]," \
    "0xa53a80*+0x20#22/8*+0:copy_always[0xa53a80],0xa519e8*+4:copy_always[0xa4dc28]," \
    "0xa539bc*+0xe8:copy_always[0xa4dc28],0xa53a7c*+4:copy_always[0xa4dc28],0x9fb3e4:copy_always[0xa4dc28]," \
    "0xa502e4*+0#3/4*+0x474:copy_always[0xa4dc28],0xa51198*+0:copy_always[0xa4dc28],0xa51198*+4:copy_always[0xa502e4]"

GP4_IMPL(0x0049a1a0, ProcessCarRenderPass,
    "cdecl(i32{=0,0,0,0,0,0,0,0,1,1,2,3,4,4}," SPEC_SETTINGS ",ptr[64]:{0*14/4:f32[-1..1],56:f32[2..9],60:f32[1..2]},"
    "ptr[64]:{0*2/20:f32[0.2..1],40*2/4:f32[0.5..1],56:f32[-1..0]},i32{=-1,-1,-1,-1,0,1,2},i32{=0,1}) -> void; "
    "globals=layout=mesh_00453330; gfields={" SPEC_ENGINE SPEC_WEATHER SPEC_TRACK SPEC_CARS SPEC_OBJECTS SPEC_STATE SPEC_GROUND "}; corr={" SPEC_CORR "}; "
    "comfail=off:IDirect3DVertexBuffer8::Lock; maxinsn=40000000; wall=3600")
