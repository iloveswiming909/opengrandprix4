#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/CReflectedScene.h>
#include <gp4/types/Class_005f04b8.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::fcom;
using gp4::x87::fsqrt;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct Vec3 { float x, y, z; };
struct ViewportState { uint32_t X, Y, Width, Height; float MinZ, MaxZ; };

// View frustum that 0x00446240 fills from the view and projection matrices; passed by value.
struct ViewFrustum {
    uint8_t Unknown00[0x98];
    uint32_t Unknown98;
    uint8_t Unknown9c[0x10];
    Vec3 CameraPos;
    uint8_t Unknownb8[0xc];
};
static_assert(sizeof(ViewFrustum) == 0xc4, "49 dwords");

// Per-pass render settings (kept at 0x00a53aa0 while 0x0049a1a0 draws the pass).
struct PassSettings {
    uint8_t Unknown00[0x3c];
    int32_t ReflectTrackRange;   // +0x3c, 0 = the track's objects are not reflected
    uint32_t ReflectCars;        // +0x40
    uint32_t ReflectObjects;     // +0x44
    uint8_t Unknown48[0x24];
    uint32_t ReflectCrowd;       // +0x6c
};
static_assert(offsetof(PassSettings, ReflectCrowd) == 0x6c, "layout");

struct WeatherManager {
    uint8_t Unknown00[0x1c];
    float Unknown1c;             // how strong the reflections are (track wetness)
};

struct LodRecord {
    int32_t CarIndex;
    uint8_t Unknown04[0x64];
    float Unknown68;             // compared with the two fade limits: larger = drawn stronger
    uint8_t Unknown6c[9];
    uint8_t Reflected;           // +0x75
    uint8_t Unknown76[2];
};
static_assert(sizeof(LodRecord) == 0x78, "stride 0x78");
struct LodManager { uint8_t Unknown00[0x3c48]; uint32_t Count; LodRecord Records[1]; };

struct FireManager { uint8_t Unknown00[0xcc]; uint8_t ActiveCount; };
struct ShaderParameters { uint8_t Unknown00[0x64]; uint32_t Colour; };
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)  // 0.0
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)  // 0.5
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)  // 1.0
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)  // 255.0
#define DAT_005f04e4 GP4_GLOBAL(float, 0x005f04e4)  // 0.01
#define DAT_005f0518 GP4_GLOBAL(float, 0x005f0518)
#define DAT_005f09dc GP4_GLOBAL(float, 0x005f09dc)
#define DAT_005f0a6c GP4_GLOBAL(float, 0x005f0a6c)
#define DAT_006458f4 GP4_GLOBAL(float, 0x006458f4)
#define DAT_0064590c GP4_GLOBAL(float, 0x0064590c)
#define DAT_006459e8 GP4_GLOBAL(float, 0x006459e8)
#define DAT_006459ec GP4_GLOBAL(float, 0x006459ec)
#define g_pD3DEngine GP4_GLOBAL(Class_005f04b8*, 0x00a4dc28)
#define DAT_00a4df50 GP4_GLOBAL(int32_t, 0x00a4df50)
#define g_pCrowdManager GP4_GLOBAL(void*, 0x00a4f558)
#define lodManagerPointer GP4_GLOBAL(LodManager*, 0x00a4f55c)
#define DAT_00a4fd54 GP4_GLOBAL(uint32_t, 0x00a4fd54)
#define g_pTrackModel GP4_GLOBAL(void*, 0x00a512b4)
#define g_reflectedScene GP4_GLOBAL(CReflectedScene*, 0x00a519e8)
#define arrCars GP4_ARRAY(void*, 0x00a51fd8)
#define DAT_00a53294 GP4_GLOBAL(Vec3, 0x00a53294)
#define g_pWeatherManager GP4_GLOBAL(WeatherManager*, 0x00a53348)
#define g_pFireManager GP4_GLOBAL(FireManager*, 0x00a53a80)
#define DAT_00a53aa0 GP4_GLOBAL(PassSettings*, 0x00a53aa0)
#define DAT_00a53aac GP4_ARRAY(uint8_t, 0x00a53aac)
#define DAT_00a53aae GP4_GLOBAL(uint8_t, 0x00a53aae)
#define DAT_00a64e7c GP4_GLOBAL(float, 0x00a64e7c)
#define DAT_00a66398 GP4_GLOBAL(uint32_t, 0x00a66398)
#define DAT_00a6639c GP4_GLOBAL(uint32_t, 0x00a6639c)
#define DAT_00a6c0f8 GP4_GLOBAL(int32_t, 0x00a6c0f8)

static __forceinline void SetRenderState(uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d290, void>(g_pD3DEngine, state, value);  // DeviceQueueRenderState
}

// The CRT's __ftol.
static int32_t FloatToInt(const Ext& v) {
    gp4::Regs r = {};
    r.st_in = 1;
    gp4::x87::set_in_st(r, 0, v);
    gp4::call_regs(0x005daabc, r);
    return static_cast<int32_t>(r.eax);
}

// The two limits a car's value fades between. The original keeps the lower one in the pass's last
// argument slot, which the caller still owns; the helper keeps that store.
static __declspec(noinline) void CarFadeLimits(float* lower, float* upper) {
    const Ext rest = ext_f32(DAT_005f0428) - ext_f32(DAT_00a64e7c);
    const Ext factor = rest + rest + ext_f32(DAT_005f0428);
    *lower = narrow_f32(ext_f32(DAT_006459ec) * factor);
    *upper = narrow_f32(factor * ext_f32(DAT_006459e8));
}

// Draws the mirrored scene (sky, track objects, crowd, fire, cars, loose objects) into the reflected
// scene's target for wet track. `callback` goes to the scene (the empty function 0x005ae990 at the only
// call site); its stack slot is reused for the cars' lower fade limit.
// The spec leaves the crowd without camera flashes (their state is -1) and shares one track and one car mesh.
// Name: provisional, from what it calls and its only call site in ProcessCarRenderPass.
// FUNCTION: GP4 0x004999c0
void __cdecl Render_DrawReflectionPass(ViewFrustum frustum, int32_t viewType, uint32_t callback) {
    float strength = g_pWeatherManager->Unknown1c;
    if (strength < DAT_005f09dc) {
        strength = 0.0f;
    } else if (strength >= DAT_005f0518) {
        strength = 1.0f;
    } else {
        strength = narrow_f32(fsqrt((ext_f32(strength) - ext_f32(DAT_005f09dc)) * ext_f32(DAT_005f0a6c)));
    }
    if (DAT_00a6c0f8 < 5) return;

    // On a dry track the last wet strength is kept; never below one half.
    if (strength <= DAT_005f0420) {
        strength = DAT_005f0424 > DAT_0064590c ? 0.5f : DAT_0064590c;
    } else {
        if (DAT_005f0424 > strength) strength = 0.5f;
        DAT_0064590c = strength;
    }

    DAT_00a53aae = 1;
    DAT_00a53aac[DAT_00a4df50] = 1;

    const uint32_t percent = g_reflectedScene->mode_064 == 0 ? DAT_00a66398 : DAT_00a6639c;
    const Ext detail = ext_i64(static_cast<int64_t>(static_cast<uint64_t>(percent))) * ext_f32(DAT_005f04e4) *
                       ext_f32(DAT_00a64e7c);
    float scale;
    if ((fcom(ext_f32(DAT_005f04e4), detail) & 0x4100) == 0) {
        scale = 0.01f;
    } else {
        scale = narrow_f32(detail);
    }

    const uint32_t clearColour = DAT_00a4fd54;
    ViewportState viewport;
    gp4::thiscall_<0x0044cb00, int32_t>(g_pD3DEngine, &viewport);  // D3DEngine_GetViewport
    if (gp4::thiscall_<0x004b01e0, uint8_t>(g_reflectedScene, &frustum, clearColour, callback)) {
        gp4::thiscall_<0x004c86d0, void>(g_pWeatherManager, 0);  // CWeatherManager_ApplySunLight
        SetRenderState(7, 1);
        SetRenderState(0xe, 1);
        SetRenderState(0x17, 4);
        gp4::cdecl_<0x004990b0, void>(&frustum, static_cast<uint32_t>(viewType != 2), 1, strength, 1);
        SetRenderState(0x1c, 0);

        const int32_t trackRange = DAT_00a53aa0->ReflectTrackRange;
        if (trackRange != 0) {
            const float range = narrow_f32((ext_f32(DAT_00a64e7c) + ext_f32(DAT_005f0428)) * ext_f32(DAT_005f0424) *
                                           ext_i32(trackRange) * ext_f32(DAT_006458f4));
            gp4::thiscall_<0x004b0cf0, void>(g_reflectedScene, g_pTrackModel, strength, range, scale);
        }
        if ((g_pD3DEngine->field_570 & 0x10) != 0 && DAT_00a53aa0->ReflectCrowd != 0) {
            gp4::thiscall_<0x0046d500, void>(g_pCrowdManager);
        }
        FireManager* fire = g_pFireManager;
        if (fire->ActiveCount > 0) gp4::thiscall_<0x004a5c70, void>(fire, DAT_00a53294);
        gp4::thiscall_<0x0044c080, void>(g_pD3DEngine);

        LodManager* lod = lodManagerPointer;
        LodRecord* record = lod->Records;
        const uint32_t count = lod->Count;
        for (uint32_t i = 0; i < count; i++) record[i].Reflected = 0;
        if (DAT_00a53aa0->ReflectCars != 0) {
            float* lower = reinterpret_cast<float*>(&callback);
            float upper;
            CarFadeLimits(lower, &upper);
            for (uint32_t n = count; n != 0; n--, record++) {
                const int32_t car = record->CarIndex;
                if (!(record->Unknown68 > *lower)) continue;
                Ext fade;
                if (record->Unknown68 > upper) {
                    fade = ext_f32(DAT_005f0428);
                } else {
                    fade = (ext_f32(record->Unknown68) - ext_f32(*lower)) / (ext_f32(upper) - ext_f32(*lower));
                }
                const uint32_t alpha = static_cast<uint32_t>(FloatToInt(fade * ext_f32(DAT_005f0448)));
                gp4::cdecl_<0x0045ee70, ShaderParameters*>(4)->Colour = alpha << 24;  // GetShader
                gp4::thiscall_<0x0048a7a0, void>(arrCars[car], g_reflectedScene, g_pTrackModel, strength, scale);
                record->Reflected = 1;
            }
        }
        if (DAT_00a53aa0->ReflectObjects != 0) {
            gp4::cdecl_<0x0049c6b0, void>(&frustum, viewType, 1, strength, scale);
        }
        gp4::cdecl_<0x0048cbf0, void>(g_pD3DEngine, -1, 1);
        gp4::cdecl_<0x004b3f60, void>(g_pD3DEngine, 1);
        gp4::thiscall_<0x004b04b0, void>(g_reflectedScene);
    }
    gp4::thiscall_<0x0044cad0, int32_t>(g_pD3DEngine, &viewport);  // D3DEngine_SetViewport
}

// Input state after the callees' accepted specs. The engine sits at 0x00a80000 and the track model at 0x00a84000
// (as in 0x004b0cf0's spec), so that every object of the pass holds the one engine and the one track.
#define PLANE "f32[-10..10],f32[-10..10],f32[-10..10],f32{=1000000},"
#define SPEC_FRUSTUM \
    PLANE PLANE PLANE PLANE PLANE PLANE PLANE PLANE "f32,f32,f32,f32,f32{=0,0.5,2,50,100000},f32,f32{=0.5,1},f32{=100,5000}," \
    "f32,f32,f32,f32,f32,f32,f32,f32,f32"
#define SPEC_PASS \
    "0xa6c0f8:i32{=4,5,6,8,9,5,6},0x64590c:f32{=0,0.25,0.5,0.75,1},0xa4df50:u32[0..3],0xa66398*2/4:u32{=0,1,50,100},0xa64e7c:f32{=0,0.25,0.5,1}," \
    "0xa4fd54:u32,0xa53294*3/4:f32[-1..1],0xa53aa0:ptr[0x100]:{0x3c:u32{=0,1,20,50},0x40:u32{=0,1,1},0x44:u32{=0,1,1}," \
    "0x6c:u32{=0,1,1},0x98:u32{=0,1}},0xa562ee:u8{=0,1},0x6459f0:u32{=0xffffffff}," \
    "0xa519e8:ptr[0x140]:{4:u32{=0xa80000},0xc:nptr[16]:{0:ptr[0x40]:{8:u32{=0x46b3c0},0x14:u32{=0x5a8350},0x18:u32{=0x5a82b0}}}," \
    "0x14:ptr[0x40]:bytes,0x18*2/4:u32{=20,16},0x64:u32{=0,1}},"
#define SPEC_ENGINE \
    "0xa4dc28:u32{=0xa80000},0xa80000:u32{=0x5f04b8},0xa80004:ptr[0xbb0]:{0x24:ptr[0x4c0]:u32{=0},0xb80:u32{=2}},0xa80008:ptr[16]:com=IDirect3DDevice8," \
    "0xa8001c*6/4:u32{=0,8,640},0xa80034*256/4:u32{=0,1,2},0xa80434*256/1:u8{=0,0x80},0xa80554:u32{=0,1,2,3},0xa8056c*2/1:u8{=0,1}," \
    "0xa80570:u32{=1,0x10,0x12,0x13},0xa80574*256/1:u8{=0xff},0xa80e78*256/4:u32{=0,1,2},0xa81278*256/1:u8{=0,0x80}," \
    "0xa81378*256/4:i32{=-1},0xa81f7c*8/4:u32{=0,1},0xa81f9c*8/1:u8{=0,1,0x80},0xa81fa4:u8{=0,1},0xa81fa8:ptr[0x50]:bytes," \
    "0xa81fac:u8{=0,1,0x80},0xa81fd8*48/4:f32[-2..2],0xa82098*16/4:f32[-2..2],0xa820d8:u8{=1},0xa820e0*26/4:f32[-2..2]," \
    "0xa824a4:u8{=0},0xa824ac:u32{=64},0xa824b0:ptr[0x1600]:u32{=0},0xa824b4:ptr[256]:u32{=0},0xa824b8*2/1:u8{=0,1}," \
    "0xa6c0fc:ptr[16]:com=IDirect3DDevice8,0x9fb3e4:u32{=0xa80000},"
#define SPEC_WEATHER \
    "0xa53348:ptr[0x180]:{4:u32{=0xa80000},8*16/4:f32{=0,0.25,0.5,1},0x1c:f32{=0,0.05,0.25,0.75,1},0x3c:f32[-9..9],0x40*10/4:f32[0..1]," \
    "0x48:u32,0x68*26/4:f32[-2..2],0xd0*8/4:f32{=0,1,3.5}},"
#define SPEC_SKY \
    "0xa53980:ptr[0x100]:{0x28:u32{=0,1},0x2c:u32{=0xa80000},0x30*16/4:u32{=0,1,0x1234}}," \
    "0x645908:f32{=1,2.5},0x6459c4:u32{=0x808080,0xc0d0e0},0x6459c8:f32{=1000,3000},0x6459cc:f32{=10,200},0x6459d0:f32{=5000,8000}," \
    "0x6459d4:f32{=0.5,2},0x6459d8:f32{=1,60},0x6459dc:f32{=1,2},0x6459e0:f32{=1.5,70},0x6459e4:f32{=-5,12},0x9fa980:u32{=0,1}," \
    "0xa49ad4:u32{=1,2},0xa49ad8:u32{=0,2,4,6,8,16,32},0xa49470*48/4:f32,0xa49778*48/4:f32,0xa4fbc8*16/4:u32[0..3]," \
    "0xa51978:u8{=0,1,2},0xa6633c:u32{=0,1},0xa532d0:f32{=1.25,1.5},0xa51f98:f32{=0,1},0xa5328c:f32{=100,1000},"
#define SPEC_TRACK \
    "0xa6e21c:u8{=0x80,0,1},0xa53288:f32{=0,1,10},0xa51fa8*3/4:f32[-4..4]," \
    "0xa53a9c:ptr[0x2018]:{4:ptr[64]:{0:u16{=0,1,3,4,5,5},2*5/2:u16{=0,1,2,3,0x4000,0x8001,0x4002,0x8003},16:u16{=0,2,3},18*3/2:u16{=0,1,2,3}}," \
    "8*4096/2:u16{=0,0,8},0x2008*2/8:f32{=-300},0x200c*2/8:f32{=200}}," \
    "0xa512b4:u32{=0xa84000},0xa84000:u32{=0x5f0548},0xa84014:u32{=0,4,5,6,9,100},0xa841ac:u32{=0xa80000},0xa841b0:u32{=4},0xa841b4:u32{=0xa84400}," \
    "0xa841b8:ptr[88]:{0*4/20:u32{=0,8},4*4/20:u32{=0,1,3,3}},0xa841bc:ptr[256]:bytes,0xa841c0:ptr[0x254]:bytes,0xa841f0:u32{=0xa85200},0xa841f8:u8{=0,1},0xa841fc:u32[0..3]," \
    "0xa84404*4/52:u32{=0,0xa84000},0xa84408*4/52:u32{=0xa84600},0xa8440c:u32{=3},0xa84440:u32{=2},0xa84474:u32{=1},0xa844a8:u32{=0}," \
    "0xa84410*4/52:u32{=0,1,1,0xffffffff},0xa84414*4/52:u32{=0,1,2},0xa84418*4/52:ptr[16]:{0*4/4:u32{=0,1}}," \
    "0xa84600:u32{=0xa84700},0xa84604:u32{=0xa84800},0xa84608:u32{=0xa84a00},0xa84610:u32{=0xa84900},0xa84614:u32{=0xa85000},0xa84618:u32{=0xa84d00}," \
    "0xa84700*4/20:u32{=0,8,8,0x18,0x18,0x58,0x1008,0x1018,0x48},0xa84704*4/20:u32{=0,8,16,0x02000000,0x02000008}," \
    "0xa84708*4/20:u32,0xa8470c*4/20:u32{=0,1},0xa84750*12/4:u32{=0,1,2},0xa84710*4/20:f32{=0,0.25,1,2}," \
    "0xa84800*4/60:f32{=0,0.5,1,3},0xa84804*4/60:f32{=0,0.5,3},0xa84808*4/60:f32[-6..6],0xa8480c*4/60:f32[-6..6],0xa84810*4/60:f32[-6..6]," \
    "0xa8482c*4/60:f32[-12..12],0xa84830*4/60:f32[-12..12],0xa84834*4/60:f32[-12..12],0xa84838*4/60:u8{=0,1,1,1}," \
    "0xa84930*2/4:u32{=1,2,3,9,0xffffffff},0xa84920*2/4:u32{=2,3,0xffffffff},0xa84910*2/4:u32{=3,9,0xffffffff},0xa84900*2/4:u32{=9,0xffffffff}," \
    "0xa84a00*148/4:f32[-2..2],0xa84a8c*4/148:ptr[72]:f32[-2..2],0xa84a90*4/148:u8{=0,1},0xa84d00*136/4:f32[-20..20]," \
    "0xa85000*4/36:u32{=0,0xa85100,0xa85180},0xa85100*2/128:ptr[24]:{20:u32{=0x4598c0}},0xa8515c*2/128:u32{=1,2}," \
    "0xa85204*2/460:u32{=0xa84000},0xa85224*2/460:u32{=32},0xa85228*2/460:ptr[144]:{128*3/4:f32{=1,2}}," \
    "0xa8533c*2/460:ptr[16]:com=IDirect3DVertexBuffer8,0xa85340*2/460:ptr[16]:com=IDirect3DIndexBuffer8," \
    "0xa85368*2/460:u32{=0xa85100},0xa85370*2/460:u32{=0,1,2,2},0xa85374*2/460:u32{=0xa84700},"
// The cars share one level-of-detail table at 0x00ab4000.
#define SPEC_CARS \
    "0xa51fd8*22/4:ptr[0x4bc0]:{0x18:u32{=0xa80000},0x30*25/4:f32[0..2],0xd4*4/4:f32,0xe4:u8{=0,1},0x100*25/4:f32[-2..2],0x174*25/672:u8{=1}," \
    "0x178*25/672:u32{=0xab4000},0x17c*25/672:i32{=1,2,3,5,18,20,25},0x180*25/672:i32{=-1,0,1},0x184*25/672:f32[-3..3],0x188*25/672:f32[-3..3]," \
    "0x18c*25/672:f32[-3..3],0x190*25/672:u8{=0,0,1},0x2d4*25/672:u8{=0,1,1,1},0x2d5*25/672:u8{=1,0,0,0},0x334*16/4:f32[-1..1]," \
    "0x364*3/4:f32[-20..20],0x370:f32{=1},0x3f4*25/672:f32[0..2],0x49d0:u8{=0,1},0x4a04:u8{=0,1,1,1}," \
    "0x4a30:ptr[64]:{36*3/4:f32,48:u32{=0,0x404040,0x7f},52:u32{=0,0xff8040}},0x4a34:u8{=0xff,0},0x4a4c:u8{=0,1},0x4b5c:u8{=0,1},0x4b74*16/4:f32[-4..4]}," \
    "0xab4000*47/4:i32{=-1},0xab4004*5/4:ptr[0x2a0]:{0:ptr[64]:{16:u32{=0x5a8350}},0x1b0:i32{=2},0x1b4:ptr[104]:{8*2/52:ptr[32]:{0:ptr[64]:bytes," \
    "4:ptr[0x200]:bytes,8:ptr[0x260]:{140*4/148:ptr[72]:f32,144*4/148:u8{=0,1}},20:ptr[128]:bytes,24:ptr[0x230]:bytes},12*2/52:i32[0..3]}," \
    "0x1bc:ptr[256]:bytes,0x1c0:ptr[0x130]:bytes,0x1c4:ptr[64]:i32{=-1},0x1ec:u32[0..3],0x1f0:ptr[0x600]:u32{=0},0x1f8:u8{=0,1},0x1fc:i32[0..1]}," \
    "0xab40bc*4/1:u8{=4,5},0xa4d684:u32{=0xab4000},0x644ba8:i32{=0,25},0x6444d0*25/4:u32{=0,1},0x644374*4/1:u8{=1},0xa4d518:u32{=0,1,2}," \
    "0xa4d5e8:f32{=0,0.5,1},0xa4d694:u8{=0,1},0xa4fcc8:ptr[0xd90]:f32[-100..100],0x644280*2/4:u32{=0,1},0x9fb3f8*20/4:ptr[256]:bytes," \
    "0x9fb44c:u32{=0xa80000},0xa4d5ec:ptr[0x200]:{0x1b0:u32{=2},0x1b4:ptr[112]:{8*2/52:ptr[32]:{20:ptr[256]:bytes},12*2/52:u32[0..3]}}," \
    "0xa4f55c:ptr[0x4800]:{0x3c48:u32[0..3],0x3c4c*4/120:u32[0..3],0x3c50*4/120:f32[-100..100],0x3cb4*4/120:f32[0..1],0x3cc1*4/120:u8{=0,1}}," \
    "0xa4d6a4:nptr[16]:com=IDirect3DVertexBuffer8,0xa4d6a8:ptr[16]:com=IDirect3DIndexBuffer8,0x644c08:i32{=-1,0,1},"
#define SPEC_OBJECTS \
    "0xa53a80:ptr[256]:{4:u32{=0xa80000},8:u32{=0xa51fd8},28*22/8:u8{=0,0,1},32*22/8:ptr[192]:{0:ptr[16]:{4:u32{=0xa80000}},4:u32[0..3]," \
    "16*3/4:f32[-9..9],48:u8{=0,1}},0xcc:u8{=0,1}},0xa58b38:u32{=0,1,2},0xa58b84*36/4:u32{=0,1}," \
    "0xa4f558:ptr[0x520]:{0:ptr[0x4ec]:{12*2/4:ptr[0x200]:u32{=0},60*50/24:i32{=-1}},0x55*2/1:u8{=0,1},0x518:f32{=-1,3.4e38}}," \
    "0xa53ad8*2/32:u32[0..2],0xa53adc:u32{=0,1,6,0x1fffffe},0xa53ae0*6/4:i32[-100000..100000],0xa53afc:u32{=0,2,0x155}," \
    "0xa53b00*6/4:i32{=0,0x8000,0x8001,0xffff,100},0xa53b1c:u32{=0},0xa51980*3/4:u32{=1,2,4,22,0,0xffffffff}," \
    "0xa66958:ptr[64]:com=IDirect3DVertexBuffer8,0xa6695c:ptr[64]:com=IDirect3DIndexBuffer8,0xa66960:u32{=0},0x66d88d:u8{=0,1,5,6,200}," \
    "0x7ad894:i32[0..16],0xa667c0*102/4:f32,0x9fb084*4/4:f32,0x65e370:i32{=-1,0,1,2}"

GP4_IMPL(0x004999c0, Render_DrawReflectionPass,
    "cdecl(" SPEC_FRUSTUM ",i32{=0,1,2,3,4},u32{=0x5ae990}) -> void; globals=layout=mesh_00453330; "
    "gfields={" SPEC_PASS SPEC_ENGINE SPEC_WEATHER SPEC_SKY SPEC_TRACK SPEC_CARS SPEC_OBJECTS "}; "
    "comfail=off:IDirect3DVertexBuffer8::Lock; maxinsn=40000000; wall=3600")
