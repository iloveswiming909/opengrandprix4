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
using gp4::x87::fsqrt;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct Mat4 { float m[16]; };
struct ViewportState { uint32_t X, Y, Width, Height; float MinZ, MaxZ; };
struct ViewAngles { uint32_t Pitch, Yaw, Roll; };

struct RenderEngine {
    uint8_t Unknown000[0x554];
    uint32_t Unknown554;
    uint8_t Unknown558[0x15];
    uint8_t Unknown56d;
};
struct WeatherManager {
    uint8_t Unknown00[0x18];
    float Unknown18, Unknown1c, Unknown20, Unknown24;
};
struct PitCrews { uint8_t Unknown00[0x198]; void* Unknown198; };

struct CarNode {
    uint8_t Attached;             // car+0x174 for node 0
    uint8_t Unknown001[0x15f];
    uint8_t Shown;                // car+0x2d4
    uint8_t Unknown161[0x5f];
    Mat4 World;                   // car+0x334
    uint8_t Unknown200[0x84];
    float WheelToe;               // car+0x3f8
    float WheelSpin;              // car+0x3fc
    float WheelCamber;            // car+0x400
    uint8_t Unknown290[0x10];
};
static_assert(sizeof(CarNode) == 0x2a0 && offsetof(CarNode, World) == 0x1c0 && offsetof(CarNode, WheelToe) == 0x284, "layout");
struct CarModel {
    uint8_t Unknown0000[0x174];
    CarNode Nodes[25];
    uint8_t Unknown4314[0x54];
    Mat4 RestMatrix[25];          // +0x4368
    uint8_t Unknown49a8[0x28];
    uint8_t RearLightOn;          // +0x49d0
    uint8_t Unknown49d1[3];
    float WheelValue[4];          // +0x49d4
    uint8_t Unknown49e4[0x24];
    float Unknown4a08[3];
    uint8_t Unknown4a14[0x14];
    float SteerAngle;             // +0x4a28
    uint8_t RevLights;            // +0x4a2c
    uint8_t Unknown4a2d[0x1f];
    uint8_t Unknown4a4c;
    uint8_t Unknown4a4d[7];
    uint8_t InUse;                // +0x4a54
    uint8_t Unknown4a55[3];
    uint32_t Segment;             // +0x4a58
};
static_assert(offsetof(CarModel, RestMatrix) == 0x4368 && offsetof(CarModel, WheelValue) == 0x49d4 &&
              offsetof(CarModel, SteerAngle) == 0x4a28 && offsetof(CarModel, Segment) == 0x4a58, "layout");
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f04dc GP4_GLOBAL(float, 0x005f04dc)
#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)
#define DAT_005f0944 GP4_GLOBAL(float, 0x005f0944)
#define DAT_005f09dc GP4_GLOBAL(float, 0x005f09dc)
#define DAT_005f09e8 GP4_GLOBAL(float, 0x005f09e8)
#define DAT_005f0a34 GP4_GLOBAL(float, 0x005f0a34)
#define DAT_005f0a38 GP4_GLOBAL(float, 0x005f0a38)
#define DAT_005f0a84 GP4_GLOBAL(float, 0x005f0a84)
#define DAT_005f0a98 GP4_GLOBAL(float, 0x005f0a98)
#define DAT_005f0a9c GP4_GLOBAL(float, 0x005f0a9c)
#define DAT_005f0aa0 GP4_GLOBAL(float, 0x005f0aa0)
#define DAT_006458c8 GP4_GLOBAL(uint8_t, 0x006458c8)
#define DAT_006458fc GP4_GLOBAL(int32_t, 0x006458fc)
#define g_nView_Count GP4_GLOBAL(int32_t, 0x0064594c)
#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define DAT_00645954 GP4_GLOBAL(uint32_t, 0x00645954)
#define DAT_00645acc GP4_GLOBAL(int32_t, 0x00645acc)
#define DAT_00645ad0 GP4_GLOBAL(int32_t, 0x00645ad0)
#define DAT_00645ad4 GP4_ARRAY(float, 0x00645ad4)
#define g_anCarModel_RenderPartByPhysPartBit_23 GP4_ARRAY(int32_t, 0x00645ae8)
#define DAT_00645b44 GP4_ARRAY(float, 0x00645b44)
#define DAT_00645b4c GP4_GLOBAL(float, 0x00645b4c)
#define DAT_00645b50 GP4_ARRAY(float, 0x00645b50)
#define DAT_00645b58 GP4_GLOBAL(uint8_t, 0x00645b58)
#define DAT_00645b5c GP4_GLOBAL(int32_t, 0x00645b5c)
#define g_bSession_PausedFlag GP4_GLOBAL(uint16_t, 0x00679b4e)
#define g_nCarCam_PositionIndex GP4_GLOBAL(int32_t, 0x00679bdc)
#define g_dwView_FocusCarPtr GP4_GLOBAL(uint32_t, 0x00679d30)
#define g_nSim_TimeStepCopy GP4_GLOBAL(uint32_t, 0x006f2e90)
#define g_bPitLcd_FreezeScreenActive GP4_GLOBAL(uint8_t, 0x00852d99)
#define g_nCarBridge_SteerAngle GP4_GLOBAL(uint32_t, 0x008660b0)
#define g_awCarBridge_Val408ff6_3 GP4_GLOBAL(uint16_t, 0x00876f14)
#define DAT_00876f16 GP4_GLOBAL(uint16_t, 0x00876f16)
#define DAT_00876f18 GP4_GLOBAL(uint16_t, 0x00876f18)
#define g_bLcdScreen_ChangeRequest GP4_GLOBAL(uint8_t, 0x00893cfa)
#define g_wCockpitBridge_ViewPitch GP4_GLOBAL(uint16_t, 0x00954190)
#define g_wCockpitBridge_ViewYaw GP4_GLOBAL(uint16_t, 0x00954192)
#define g_wCockpitBridge_ViewRoll GP4_GLOBAL(uint16_t, 0x00954194)
#define g_pD3DEngine GP4_GLOBAL(RenderEngine*, 0x00a4dc28)
#define g_afCarModel_SuspMatrixCache_22x4 GP4_ARRAY(Mat4, 0x00a4df58)
#define g_pCrowdManager GP4_GLOBAL(void*, 0x00a4f558)
#define g_pFlagManager GP4_GLOBAL(void*, 0x00a4f5a8)
#define DAT_00a4fc48 GP4_ARRAY(Mat4, 0x00a4fc48)
#define cockpitPointer GP4_GLOBAL(void*, 0x00a4fcc8)
#define g_fSunDirectStrength GP4_GLOBAL(float, 0x00a502cc)
#define DAT_00a502d0 GP4_GLOBAL(uint64_t, 0x00a502d0)
#define DAT_00a50ac8 GP4_GLOBAL(Mat4, 0x00a50ac8)
#define viewCameraCar GP4_ARRAY(int32_t, 0x00a5110c)
#define DAT_00a51118 GP4_GLOBAL(Mat4, 0x00a51118)
#define g_pTVManager GP4_GLOBAL(void*, 0x00a51198)
#define DAT_00a511a0 GP4_ARRAY(ViewAngles, 0x00a511a0)
#define DAT_00a512c0 GP4_ARRAY(Mat4, 0x00a512c0)
#define DAT_00a51980 GP4_ARRAY(uint32_t, 0x00a51980)
#define DAT_00a519e0 GP4_ARRAY(float, 0x00a519e0)
#define DAT_00a519ec GP4_GLOBAL(void*, 0x00a519ec)
#define DAT_00a51f58 GP4_GLOBAL(Mat4, 0x00a51f58)
#define g_renderTextureManager GP4_GLOBAL(void*, 0x00a51f9c)
#define arrCars GP4_ARRAY(CarModel*, 0x00a51fd8)
#define DAT_00a532b4 GP4_GLOBAL(ViewportState, 0x00a532b4)
#define DAT_00a532e8 GP4_GLOBAL(uint64_t, 0x00a532e8)
#define DAT_00a532f0 GP4_ARRAY(int32_t, 0x00a532f0)
#define g_pWeatherManager GP4_GLOBAL(WeatherManager*, 0x00a53348)
#define DAT_00a53350 GP4_GLOBAL(uint64_t, 0x00a53350)
#define DAT_00a53360 GP4_GLOBAL(uint64_t, 0x00a53360)
#define DAT_00a53370 GP4_GLOBAL(uint64_t, 0x00a53370)
#define DAT_00a53978 GP4_GLOBAL(float, 0x00a53978)
#define DAT_00a5397c GP4_GLOBAL(float, 0x00a5397c)
#define DAT_00a53984 GP4_GLOBAL(float, 0x00a53984)
#define DAT_00a539bc GP4_GLOBAL(PitCrews*, 0x00a539bc)
#define DAT_00a539c0 GP4_GLOBAL(void*, 0x00a539c0)
#define g_pVdu GP4_GLOBAL(void*, 0x00a53a58)
#define DAT_00a53a60 GP4_GLOBAL(uint32_t, 0x00a53a60)
#define DAT_00a53a70 GP4_GLOBAL(uint32_t, 0x00a53a70)
#define g_pFireManager GP4_GLOBAL(void*, 0x00a53a80)
#define DAT_00a53a94 GP4_GLOBAL(uint32_t, 0x00a53a94)
#define g_dwView_SecondViewActive GP4_GLOBAL(uint32_t, 0x00a53ad0)
#define DAT_00a562ea GP4_GLOBAL(uint8_t, 0x00a562ea)
#define DAT_00a56328 GP4_GLOBAL(uint64_t, 0x00a56328)
#define DAT_00a56330 GP4_GLOBAL(uint64_t, 0x00a56330)
#define DAT_00a56340 GP4_ARRAY(float, 0x00a56340)
#define DAT_00a564a0 GP4_GLOBAL(uint32_t, 0x00a564a0)
#define DAT_00a564a8 GP4_GLOBAL(uint32_t, 0x00a564a8)
#define DAT_00a66368 GP4_GLOBAL(uint32_t, 0x00a66368)
#define DAT_00a66384 GP4_GLOBAL(uint32_t, 0x00a66384)
#define DAT_00a663cc GP4_GLOBAL(uint32_t, 0x00a663cc)
#define DAT_00a66968 GP4_GLOBAL(int64_t, 0x00a66968)
#define DAT_00a66970 GP4_GLOBAL(uint8_t, 0x00a66970)
#define DAT_00a66974 GP4_GLOBAL(uint32_t, 0x00a66974)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(int32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(int32_t, 0x00a69880)
#define g_dwBridgeVar_88C GP4_GLOBAL(int32_t, 0x00a6988c)
#define g_dwBridgeVar_890 GP4_GLOBAL(uint32_t, 0x00a69890)
#define g_dwBridgeVar_894 GP4_GLOBAL(uint32_t, 0x00a69894)
#define DAT_00a69898 GP4_GLOBAL(const int32_t*, 0x00a69898)
#define DAT_00a6989c GP4_GLOBAL(uint32_t, 0x00a6989c)
#define g_dwCarBridge_RearLightOn GP4_GLOBAL(uint32_t, 0x00a698a0)
#define g_dwCarBridge_ModelIndex GP4_GLOBAL(uint32_t, 0x00a698a4)
#define g_dwCarBridge_CarByte7C GP4_GLOBAL(uint32_t, 0x00a698a8)
#define g_anCarBridge_WheelByte214_4 GP4_ARRAY(int32_t, 0x00a698ac)
#define g_anCarBridge_WheelByte2A4_4 GP4_ARRAY(uint32_t, 0x00a698bc)
#define g_dwCarBridge_Bit7A20Clear GP4_GLOBAL(uint32_t, 0x00a698cc)
#define g_pD3DDevice GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)
#define g_bView_ModeForRenderer GP4_GLOBAL(uint8_t, 0x00a6e21c)
#define DAT_00a96a90 GP4_GLOBAL(uint8_t, 0x00a96a90)
#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)
#define DAT_00ae6624 GP4_GLOBAL(uint32_t, 0x00ae6624)

typedef uint32_t(__stdcall* timeGetTime_t)();
typedef int32_t(__stdcall* QueryPerformanceCounter_t)(int64_t* counter);
typedef int16_t(__stdcall* GetAsyncKeyState_t)(int32_t key);

enum { kNoNode = 0x19, kKeyF11 = 0x7a, kKeyControl = 0x11 };

// Current time in microseconds, from the multimedia timer or the performance counter.
static __forceinline uint64_t FrameTime() {
    if (DAT_00a66970 == 0) gp4::cdecl_<0x004b4c40, void>();
    if (DAT_00a66974 != 0) return static_cast<uint64_t>(GP4_IAT(timeGetTime_t, 0x005f036c)()) * 1000u;
    int64_t counter;
    GP4_IAT(QueryPerformanceCounter_t, 0x005f0254)(&counter);
    gp4::Regs r = {};  // the CRT's __ftol, 64-bit result
    r.st_in = 1;
    gp4::x87::set_in_st(r, 0, ext_i64(counter) * (ext_f32(DAT_005f09e8) / ext_i64(DAT_00a66968)));
    gp4::call_regs(0x005daabc, r);
    return (static_cast<uint64_t>(r.edx) << 32) | r.eax;
}

// Bridge angles are 16-bit turns kept in a dword.
static __forceinline int32_t SignedAngle(int32_t angle) {
    return angle > 0x8000 ? angle - 0x10000 : angle;
}
static __forceinline Ext ext_u32(uint32_t v) {
    return ext_i64(static_cast<int64_t>(static_cast<uint64_t>(v)));
}

static __forceinline void MatrixMultiply(Mat4* out, const Mat4* a, const Mat4* b) {
    gp4::stdcall_<0x0055c3ee, int>(out, a, b);
}
static __forceinline void MatrixTranslation(Mat4* out, float x) {
    gp4::stdcall_<0x0055cd4b, int>(out, x, 0.0f, 0.0f);
}
static __forceinline void SetNodeMatrix(CarModel* car, int32_t node, const Mat4* matrix) {
    gp4::thiscall_<0x00487530, void>(car, node, matrix);
}
static __forceinline int32_t CockpitVisible(int32_t viewIndex) {
    return gp4::thiscall_<0x0046fda0, int32_t>(cockpitPointer, viewIndex);
}
static __forceinline void RenderPass(int32_t viewType, uint32_t settings, const Mat4* view, const Mat4* projection,
                                     int32_t target, int32_t viewIndex) {
    gp4::cdecl_<0x0049a1a0, void>(viewType, settings, view, projection, target, viewIndex);
}

// First frame after loading: draws every car at every level of detail once.
static __forceinline void PreloadCars() {
    gp4::thiscall_<0x004c8850, void>(g_pWeatherManager);
    const uint32_t wet = gp4::thiscall_<0x004c8060, uint8_t>(g_pWeatherManager);
    gp4::thiscall_<0x0046cb30, int>(g_pCrowdManager, wet);
    gp4::thiscall_<0x0044c970, void>(g_pD3DEngine);
    gp4::thiscall_<0x0044ad60, uint8_t>(g_pD3DEngine, 1);
    gp4::thiscall_<0x0044a980, void>(g_pD3DEngine);
    Mat4 identity;
    for (int i = 0; i < 16; i++) identity.m[i] = i % 5 == 0 ? 1.0f : 0.0f;
    gp4::thiscall_<0x004c86d0, void>(g_pWeatherManager, 0);
    for (int i = 0; i < 22; i++) {
        if (arrCars[i] == nullptr) continue;
        float detail = 1.0f;
        uint32_t below;
        do {
            for (uint32_t node = 0; node < 25; node++) gp4::thiscall_<0x004874a0, void>(arrCars[i], node, detail);
            SetNodeMatrix(arrCars[i], 0, &identity);
            gp4::thiscall_<0x00488ed0, void>(arrCars[i], 0, 0);
            const Ext next = ext_f32(detail) - ext_f32(DAT_005f04dc);
            detail = narrow_f32(next);
            below = fcom(next, ext_f32(DAT_005f0420)) & 0x100;
        } while (below == 0);
    }
    gp4::thiscall_<0x0044c4c0, int>(g_pD3DEngine, 1);
    gp4::thiscall_<0x0044c980, void>(g_pD3DEngine);
    DAT_006458c8 = 0;
}

// Places wheel g_dwBridgeVar_87C and its suspension arm, then moves on to the next wheel. `travel` and `camber`
// hold the four suspension heights and wheel angles.
static __forceinline void UpdateWheel(uint32_t modelIndex, const float* travel, const float* camber) {
    static const int32_t kWheelNode[4] = {0x16, 0x18, 0x12, 0x14};
    static const int32_t kArmNode[4] = {0x15, 0x17, 0x11, 0x13};
    gp4::cdecl_<0x00510a72, void>();
    const int32_t wheel = g_dwBridgeVar_87C;
    float toe = 0.0f;
    if (wheel > 1) toe = narrow_f32(ext_i32(g_dwBridgeVar_880) * ext_f32(DAT_005f0a98));
    const int32_t side = wheel & 1;
    const float armAngle = narrow_f32(
        fpatan((ext_f32(travel[wheel]) - ext_f32(DAT_00645ad4[wheel])) / ext_f32(DAT_00645b4c), gp4::x87::ext_one()) *
        ext_f32(DAT_00645b44[side]));
    Mat4 armRotation;
    gp4::stdcall_<0x0055cf02, int>(&armRotation, armAngle);
    const float lean = narrow_f32(ext_f32(armAngle) * ext_f32(DAT_00645b50[wheel < 2]) +
                                  ext_f32(camber[wheel]) * ext_f32(DAT_00645b44[side]));
    Mat4 leanRotation;
    gp4::stdcall_<0x0055cf02, int>(&leanRotation, lean);

    CarModel* car = arrCars[modelIndex];
    const int32_t wheelNode = kWheelNode[wheel];
    if (car->Nodes[wheelNode].Attached) {
        const float spin = narrow_f32(ext_i32(SignedAngle(static_cast<int32_t>(g_dwBridgeVar_890 << 8))) * ext_f32(DAT_005f0a34));
        const int32_t rate = g_dwBridgeVar_88C < 0 ? -g_dwBridgeVar_88C : g_dwBridgeVar_88C;
        gp4::thiscall_<0x004875a0, void>(car, wheelNode, rate);
        DAT_00a56340[wheel + modelIndex * 4] = spin;
        Mat4 matrix = car->RestMatrix[wheelNode];
        Mat4 rotation;
        gp4::stdcall_<0x0055d1c9, int>(&rotation, toe, spin, 0.0f);
        MatrixMultiply(&rotation, &rotation, &leanRotation);
        MatrixMultiply(&matrix, &matrix, &armRotation);
        MatrixMultiply(&matrix, &rotation, &matrix);
        SetNodeMatrix(car, wheelNode, &matrix);
        gp4::thiscall_<0x00487570, void>(car, wheelNode, narrow_f32(ext_i32(rate) * ext_f32(DAT_005f0944)));
        car->Nodes[wheelNode].WheelToe = toe;
        car->Nodes[wheelNode].WheelSpin = spin;
        car->Nodes[wheelNode].WheelCamber = lean;
    } else {
        gp4::thiscall_<0x004875a0, void>(car, wheelNode, 0);
    }

    const int32_t armNode = kArmNode[wheel];
    if (car->Nodes[armNode].Attached) {
        float pivot = narrow_f32(ext_f32(DAT_00645b4c) * ext_f32(DAT_005f0424));
        const Mat4 rest = car->RestMatrix[armNode];
        if (side == 0) pivot = narrow_f32(fchs(ext_f32(pivot)));
        Mat4 matrix, back;
        MatrixTranslation(&matrix, pivot);
        MatrixTranslation(&back, narrow_f32(fchs(ext_f32(pivot))));
        MatrixMultiply(&matrix, &matrix, &armRotation);
        MatrixMultiply(&matrix, &matrix, &rest);
        MatrixMultiply(&matrix, &matrix, &back);
        g_afCarModel_SuspMatrixCache_22x4[wheel + modelIndex * 4] = matrix;
    }
    g_dwBridgeVar_87C = wheel + 1;
}

// Copies the simulation state of car `carIndex` into its render model.
static __forceinline void UpdateCarModel(uint32_t carIndex) {
    arrCars[carIndex]->Unknown4a4c = 0;
    g_dwBridgeVar_878 = carIndex;
    gp4::cdecl_<0x005107da, void>();
    if (g_dwBridgeVar_890 == 0) return;

    const uint32_t modelIndex = g_dwCarBridge_ModelIndex;
    DAT_00a51980[carIndex] = g_dwCarBridge_CarByte7C;
    CarModel* car = arrCars[modelIndex];
    DAT_00a532f0[modelIndex] = static_cast<int32_t>(carIndex);
    car->InUse = 1;
    car->Nodes[2].Shown = g_dwCarBridge_Bit7A20Clear != 0;
    car->WheelValue[0] = narrow_f32(ext_u32(g_anCarBridge_WheelByte2A4_4[2]) * ext_f32(DAT_005f0a38));
    car->WheelValue[1] = narrow_f32(ext_u32(g_anCarBridge_WheelByte2A4_4[3]) * ext_f32(DAT_005f0a38));
    car->WheelValue[3] = narrow_f32(ext_u32(g_anCarBridge_WheelByte2A4_4[1]) * ext_f32(DAT_005f0a38));
    car->WheelValue[2] = narrow_f32(ext_u32(g_anCarBridge_WheelByte2A4_4[0]) * ext_f32(DAT_005f0a38));
    car->RearLightOn = g_dwCarBridge_RearLightOn != 0;
    float camber[4];
    for (int i = 0; i < 4; i++) {
        camber[i] = narrow_f32(ext_i32(SignedAngle(g_anCarBridge_WheelByte214_4[i])) * ext_f32(DAT_005f0a84));
    }
    car->SteerAngle = narrow_f32(ext_u32(g_nCarBridge_SteerAngle) * ext_f32(DAT_005f0aa0));

    const uint32_t revs = DAT_00a6989c;
    uint8_t lights;
    if (revs & 0x10) lights = 6;
    else if (revs & 8) lights = 5;
    else if (revs & 4) lights = 4;
    else if (revs & 2) lights = 3;
    else lights = (revs & 1) ? 2 : 1;
    car->RevLights = lights;

    gp4::cdecl_<0x00494c30, void>(&DAT_00a51118);
    DAT_00a511a0[modelIndex].Pitch = g_wCockpitBridge_ViewPitch;
    DAT_00a511a0[modelIndex].Yaw = g_wCockpitBridge_ViewYaw;
    DAT_00a511a0[modelIndex].Roll = g_wCockpitBridge_ViewRoll;
    float travel[4];
    const int32_t* heights = DAT_00a69898;
    for (int i = 0; i < 4; i++) {
        travel[i] = narrow_f32(ext_i32(heights[i]) * ext_f32(DAT_005f0a9c) * ext_f32(DAT_005f082c));
    }

    const float pitch = narrow_f32(ext_i32(SignedAngle(g_awCarBridge_Val408ff6_3)) * ext_f32(DAT_005f0a84));
    const float yaw = narrow_f32(ext_i32(SignedAngle(DAT_00876f16)) * ext_f32(DAT_005f0a34));
    const float roll = narrow_f32(ext_i32(SignedAngle(DAT_00876f18)) * ext_f32(DAT_005f0a84) * ext_f32(DAT_005f0424));
    Mat4 first, second, body;
    gp4::stdcall_<0x0055cf02, int>(&first, roll);
    gp4::stdcall_<0x0055cdc9, int>(&second, narrow_f32(ext_f32(pitch) * ext_f32(DAT_005f0424)));
    MatrixMultiply(&first, &first, &second);
    gp4::stdcall_<0x0055ce65, int>(&second, narrow_f32(ext_f32(yaw) * ext_f32(DAT_005f0424)));
    MatrixMultiply(&body, &first, &second);
    MatrixMultiply(&body, &body, &car->RestMatrix[2]);
    SetNodeMatrix(car, 2, &body);

    // Attach the parts the physics model still has, detach the ones it lost.
    uint32_t lost = g_dwBridgeVar_894;
    for (int i = 0; i < 23; i++, lost >>= 1) {
        const int32_t node = g_anCarModel_RenderPartByPhysPartBit_23[i];
        if (node == kNoNode) continue;
        if (lost & 1) {
            if (car->Nodes[node].Attached) gp4::thiscall_<0x0048b250, void>(car, node);
        } else {
            if (!car->Nodes[node].Attached) gp4::thiscall_<0x0048b1f0, void>(car, node);
        }
    }
    SetNodeMatrix(car, 0, &DAT_00a51118);
    car->Unknown4a08[0] = DAT_00a5397c;
    car->Unknown4a08[1] = DAT_00a53984;
    car->Unknown4a08[2] = DAT_00a53978;

    g_dwBridgeVar_878 = carIndex;
    g_dwBridgeVar_87C = 0;
    do {
        UpdateWheel(modelIndex, travel, camber);
    } while (g_dwBridgeVar_87C < 4);
    gp4::thiscall_<0x004877e0, void>(car);
    gp4::thiscall_<0x0048dd00, void>(car);
    g_dwBridgeVar_878 = carIndex;
    gp4::cdecl_<0x00510752, void>();
    car->Segment = g_dwBridgeVar_878;
}

// Takes the camera of view `view` from its car and measures the camera speed.
static __forceinline void UpdateViewCamera(int32_t view) {
    gp4::stdcall_<0x00510abf, void>(view);
    const int32_t carIndex = DAT_00a532f0[g_dwBridgeVar_878];
    if (carIndex == -1) return;
    const int32_t cameraCar = static_cast<int32_t>(DAT_00a51980[carIndex] & 0x1f) - 1;
    Mat4* current = &DAT_00a4fc48[view];
    Mat4* previous = &DAT_00a512c0[view];
    *previous = *current;
    *current = arrCars[cameraCar]->Nodes[0].World;
    viewCameraCar[view] = cameraCar;
    const Ext dx = ext_f32(current->m[12]) - ext_f32(previous->m[12]);
    const Ext dy = ext_f32(current->m[13]) - ext_f32(previous->m[13]);
    const Ext dz = ext_f32(current->m[14]) - ext_f32(previous->m[14]);
    DAT_00a519e0[view] = narrow_f32(fsqrt(dz * dz + dy * dy + dx * dx) * ext_f32(DAT_005f09e8) /
                                    ext_i64(static_cast<int64_t>(DAT_00a53350)));
}

// Strength of the direct sun light, at most 1.
static __forceinline void UpdateSunStrength() {
    const WeatherManager* weather = g_pWeatherManager;
    const Ext strength = (ext_f32(DAT_005f0428) - ext_f32(weather->Unknown24)) *
                         (ext_f32(DAT_005f0428) - ext_f32(weather->Unknown20)) * ext_f32(weather->Unknown18) +
                         ext_f32(DAT_005f09dc);
    const uint32_t order = fcom(ext_f32(DAT_005f0428), strength) & 0x500;
    g_fSunDirectStrength = order == 0x100 ? 1.0f : narrow_f32(strength);
}

// Lays out view `view` in the split screen (1, 2 or 4 views).
static __forceinline void SetViewport(int32_t view) {
    const int32_t count = g_nView_Count;
    uint32_t width = DAT_00ae6620;
    if (count >= 4) width >>= 1;
    const uint32_t screenHeight = DAT_00ae6624;
    uint32_t height = screenHeight;
    if (count >= 2) height >>= 1;
    const int32_t columns = count / 4;
    DAT_00a532b4.X = static_cast<uint32_t>(view % 2 * columns) * width;
    DAT_00a532b4.Width = width;
    DAT_00a532b4.Height = height;
    DAT_00a532b4.MinZ = 0.0f;
    DAT_00a532b4.MaxZ = 1.0f;
    const uint32_t top = static_cast<uint32_t>(view / (columns + 1)) * height;
    DAT_00a532b4.Y = top == screenHeight ? 0 : top;
    gp4::thiscall_<0x0044cad0, int>(g_pD3DEngine, &DAT_00a532b4);
}

// Works out the camera of the mirrors; false when this view has none to draw.
static __forceinline bool MirrorView(int32_t view, Mat4* mirror) {
    DAT_006458fc = -1;
    if (CockpitVisible(view)) {
        if (g_dwView_SecondViewActive != 0) {
            const bool forced = currentView == 2 && DAT_00645b58 == 1;
            const uint32_t focus = g_dwView_FocusCarPtr;
            if (!forced && DAT_00a564a0 != focus) return false;
            DAT_00645b58 = 0;
            DAT_00a564a0 = focus;
        }
        gp4::thiscall_<0x00470e10, void>(cockpitPointer, mirror, 0);
        return true;
    }
    const uint32_t option = DAT_00a66384;
    if (option == 0 || g_dwView_SecondViewActive != 0) return false;
    if (option != 2) {
        if (g_bView_ModeForRenderer != 0xc0) return false;
        const int32_t position = g_nCarCam_PositionIndex;
        if (position != 2 && position != 3 && position != 7 && position != 8 && position != 0xb && position != 9) return false;
    }
    const int32_t cameraCar = viewCameraCar[view];
    DAT_006458fc = cameraCar;
    gp4::thiscall_<0x00470e10, void>(cockpitPointer, mirror, &arrCars[cameraCar]->Nodes[0].World);
    return true;
}

static __forceinline void RenderMirrors(int32_t view) {
    Mat4 mirrorView, mirrorProjection;
    if (!MirrorView(view, &mirrorView)) return;
    gp4::thiscall_<0x0045e4b0, uint8_t>(g_renderTextureManager);
    gp4::thiscall_<0x00471050, void>(cockpitPointer, &mirrorProjection);
    const int32_t target = gp4::thiscall_<0x00470d70, int32_t>(cockpitPointer);
    RenderPass(1, 0x00a6653c, &mirrorView, &mirrorProjection, target, view);
    gp4::thiscall_<0x0045e4d0, void>(g_renderTextureManager);
}

// Renders view `view`. `views` grows to 2 when the pit display needs its own pass.
static __forceinline void RenderView(int32_t view, int32_t* views) {
    Mat4* camera = &DAT_00a4fc48[view];
    currentView = view + 1;
    gp4::stdcall_<0x00510abf, void>(view);
    const int32_t cameraCar = static_cast<int32_t>(g_dwBridgeVar_878);
    viewCameraCar[view] = cameraCar;
    *camera = arrCars[cameraCar]->Nodes[0].World;
    gp4::stdcall_<0x005105ec, void>(view);
    gp4::stdcall_<0x005105ad, void>(view);
    if (CockpitVisible(view)) {
        g_bLcdScreen_ChangeRequest = 1;
        // The display update prints its labels through edi when it redraws the whole panel. The frame passes
        // no cursor: edi is still the end of the matrix copied above.
        gp4::Regs regs = {};
        regs.eax = 1;
        regs.ecx = 1;
        regs.ebx = static_cast<uint32_t>(view);
        regs.ebp = reinterpret_cast<uint32_t>(camera);
        regs.edi = reinterpret_cast<uint32_t>(camera + 1);
        gp4::call_regs(0x00514ab5, regs);
        gp4::cdecl_<0x0049d010, void>(currentView - 1, viewCameraCar[view], camera, &DAT_00a51f58);
    } else {
        gp4::thiscall_<0x0046f730, void>(cockpitPointer, currentView - 1);
    }
    if (g_dwView_SecondViewActive == 0 || currentView == 1) SetViewport(view);

    const Mat4 savedView = DAT_00a51f58;
    const Mat4 savedProjection = DAT_00a50ac8;
    if (DAT_00a66368 != 0) RenderMirrors(view);
    DAT_00a51f58 = savedView;
    DAT_00a50ac8 = savedProjection;

    const uint32_t second = g_dwView_SecondViewActive;
    if (second == 1 && DAT_00645954 == 1 && g_bPitLcd_FreezeScreenActive == 0) {
        if (currentView == 1) {
            if (g_pVdu != nullptr) {
                gp4::thiscall_<0x0045e4b0, uint8_t>(g_renderTextureManager);
                const int32_t target = gp4::thiscall_<0x004820a0, int32_t>(g_pVdu);
                RenderPass(0, 0x00a66440, &DAT_00a51f58, &DAT_00a50ac8, target, 0);
                gp4::thiscall_<0x0045e4d0, void>(g_renderTextureManager);
            }
            if (*views == 1) *views = 2;
        } else {
            DAT_00a53a70 = 0;
            RenderPass(4, 0x00a66440, &DAT_00a51f58, &DAT_00a50ac8, -1, 1);
        }
    } else if (second == 0 || currentView == 2) {
        GP4_IAT(timeGetTime_t, 0x005f036c)();
        int32_t repeats = DAT_00645b5c;
        for (;;) {
            RenderPass(0, 0x00a66440, &DAT_00a51f58, &DAT_00a50ac8, -1, view);
            if (--repeats == 0) break;
            g_pD3DDevice->Present(nullptr, nullptr, nullptr, nullptr);
        }
        GP4_IAT(timeGetTime_t, 0x005f036c)();
    }
    if (g_pVdu != nullptr) gp4::thiscall_<0x00481ac0, void>(g_pVdu, camera);
}

// Ctrl+F11 pressed since the last frame.
static __declspec(noinline) int32_t KeyState(int32_t key) {
    return GP4_IAT(GetAsyncKeyState_t, 0x005f02c8)(key);
}

static __forceinline void PollCtrlF11() {
    if ((KeyState(kKeyF11) & 0x8001) == 0x8001 && (KeyState(kKeyControl) & 0x8000)) {
        DAT_00a562ea = 1;
    } else if (DAT_00a562ea != 0) {
        DAT_00a562ea = 0;
    }
}

// Updates the render models from the simulation and draws all views of one frame.
static __forceinline void RenderFrame() {
    for (int i = 0; i < 22; i++) {
        CarModel* car = arrCars[i];
        DAT_00a51980[i] = 0xffffffff;
        DAT_00a532f0[i] = -1;
        car->InUse = 0;
    }
    for (uint32_t i = 0; i < DAT_00a53a94; i++) UpdateCarModel(i);
    for (int32_t view = 0; view < g_nView_Count; view++) UpdateViewCamera(view);
    gp4::cdecl_<0x0049dab0, int>();
    g_dwBridgeVar_878 = 0x00a53ad8;
    gp4::cdecl_<0x005109d5, void>();
    if (DAT_00a663cc != 0) gp4::thiscall_<0x004bd120, void>(g_pTVManager);
    if (DAT_00a96a90 != 0) {
        gp4::thiscall_<0x004d90e0, void>(DAT_00a539c0);
        DAT_00a96a90 = 0;
    }
    gp4::thiscall_<0x004ed320, void>(DAT_00a539bc->Unknown198);
    gp4::thiscall_<0x004d9710, void>(DAT_00a539c0);
    gp4::thiscall_<0x004d8e20, void>(DAT_00a539c0);
    gp4::thiscall_<0x004c8af0, void>(g_pWeatherManager);
    gp4::thiscall_<0x004c8750, void>(g_pWeatherManager);
    UpdateSunStrength();
    gp4::cdecl_<0x005ae990, void>();
    gp4::thiscall_<0x004a4c00, int>(g_pFireManager, static_cast<uint32_t>(DAT_00a53360), static_cast<uint32_t>(DAT_00a53360 >> 32));
    if (g_bSession_PausedFlag == 0) {
        gp4::cdecl_<0x004c6e40, void>(static_cast<uint32_t>(DAT_00a53360), static_cast<uint32_t>(DAT_00a53360 >> 32));
        if (g_bSession_PausedFlag == 0) gp4::thiscall_<0x004f2d40, void>(DAT_00a539bc);
    }
    PollCtrlF11();
    gp4::thiscall_<0x0044c970, void>(g_pD3DEngine);
    gp4::thiscall_<0x0044a980, void>(g_pD3DEngine);
    g_pD3DEngine->Unknown554 = g_pD3DEngine->Unknown56d ? 3 : 1;
    gp4::cdecl_<0x005ae990, void>();
    gp4::thiscall_<0x0046ded0, void>(g_pFlagManager);

    int32_t views = g_nView_Count;
    if (views == 1 && g_dwView_SecondViewActive == 1) views = 2;
    for (int32_t view = 0; view < views; view++) RenderView(view, &views);

    currentView = 1;
    gp4::stdcall_<0x00510abf, void>(0);
    gp4::cdecl_<0x004accc0, void>(4, &DAT_00a532b4);
    GP4_IAT(timeGetTime_t, 0x005f036c)();
    KeyState(kKeyF11);
    DAT_00a564a8++;
    if (DAT_00a53a60 == 1) {
        const float bottom = narrow_f32(ext_u32(DAT_00ae6624 - 0x20));
        gp4::thiscall_<0x00464270, void>(DAT_00a519ec, 48.0f, bottom, 200.0f, 10.0f, g_pD3DEngine);
    }
    gp4::thiscall_<0x0044c980, void>(g_pD3DEngine);
}

// Renders one race frame and keeps the frame timers.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp), as are the g_* globals.
// FUNCTION: GP4 0x0049dbb0
void __cdecl ProcessRaceFrame() {
    gp4::cdecl_<0x005086b0, int>();
    gp4::cdecl_<0x004aa6c0, void>();
    if (DAT_006458c8 != 0) PreloadCars();
    gp4::cdecl_<0x004acc30, void>();

    const uint64_t start = FrameTime();
    DAT_00a53360 = start - DAT_00a53370;
    DAT_00a502d0 = start - DAT_00a532e8;
    DAT_00a53370 = start;
    DAT_00a56328 += DAT_00a502d0;
    const uint64_t step = static_cast<uint64_t>(g_nSim_TimeStepCopy) * 1000000u;
    DAT_00a53350 = gp4::stdcall_<0x005dd810, uint64_t>(static_cast<uint32_t>(step), static_cast<uint32_t>(step >> 32), 0x10000u, 0u);

    int32_t frames = DAT_00645ad0;
    if (frames != 0) {
        for (;;) {
            RenderFrame();
            if (--frames == 0) break;
            g_pD3DDevice->Present(nullptr, nullptr, nullptr, nullptr);
        }
    }

    const uint64_t end = FrameTime();
    DAT_00a532e8 = end;
    DAT_00a56330 += end - DAT_00a53370;
    if (DAT_00645acc == 1) DAT_00645acc = 0;
}

// Input state, one macro per object of the frame (after the accepted 0x0049a1a0, which draws most of it).
#define SPEC_LAYOUTS \
    "carbg_0066fef0+idx_00510a72+readout_00515187+pair_00514584+display_00514ab5+" \
    "cars_00433709+seg1a_00510752+save_00510309+slotcar_00510abf+mesh_00453330"
#define SPEC_FRAME \
    "0x6458c8:u8{=0,0,0,1},0x645ad0:u8{=0,1,1,1,1,1,1,2},0x645b5c:u8{=1,1,2},0x645acc:u8{=0,1,2},0xa66970:u8{=1},0xa66974:u8{=0,1}," \
    "0xa66968:u32[1..9999999],0xa53370:u32,0xa532e8:u32,0xa56328*4/4:u32," \
    "0x6f2e90:u32[1..65536],0x679b4e:u8{=0,0,1},0xa562ea:u8{=0,1},0xa564a8:u32,0xa53a60:u8{=0,1},0xa66368:u8{=0,1,1}," \
    "0xa66384:u8{=0,1,1,1,1,2},0x645b58:u8{=0,1},0xa564a0:u32{=0x66fef0,0x67030c,0x670728},0x852d99:u8{=0,0,1},0xa96a90:u8{=0,1}," \
    "0x66d886:u16{=0x8000},0xa53978*4/4:f32[-9..9],0xa4fc48*32/4:f32[-9..9],0xa519ec:ptr[16]:u8{=0}," \
    "0x6448c0*25/12:u8{=0},0x6448c0:u8{=25},"
#define SPEC_BRIDGE \
    "0x66ff6c*22/0x41c:u8{=1,2,3,0x41,0x82},0x66ff6a*22/0x41c:u8{=0,0x20,0x40,1,0x80,0,0},0x6700f2*22/0x41c:u8[0..21]," \
    "0x88ff20*4/4:i32[-8192..65536],0x954180*2/2:u16,0x602964*4/4:i32[0..32000],0x602974*3/2:i16[-9999..9999]," \
    "0x66ff6f*22/0x41c:u8{=0,1,2,3,4,5,9},0x7c2e75:u8{=0}," \
    "0x853f38*3/4:u32{=256,512,640},0x853f44*3/4:u32[99..999],0x853f50*3/4:i32[-4096..4096]," \
    "0x853f14*3/4:u32{=0,0x66fef0,0x67030c,0x670728},0x679d2c:u32{=0,0x66fef0,0x67030c},0x853f5c*9/4:i32[-99999..99999],0x853f8c*3/4:u32{=0,5,0x20},0x853f98*3/4:i32{=2,3,7,8,9,11,0,1}," \
    "0x854013*3/1:u8{=0,0,0,0xc0,0xc0,0xc0,0x80,0xa0},0x853fec*3/2:u16{=0,1,2,4,8,16}," \
    "0x66ff73*22/0x41c:u8{=0,1,2,0x40,0x80},0x66ff73:u8{=0,0,0x20},0x7c2e6c:u8{=1},"
#define SPEC_ENGINE \
    "0xa4dc28:ptr[0x2ba0]:{0:u32{=0x5f04b8},4:ptr[0xbb0]:{36:ptr[0x4c0]:{24*16/76:u32{=64,128,256}," \
    "28*16/76:u32{=64,128,256},0x38*16/76:u32{=0,0x40,0x80},0x40*16/76:ptr[16]:com=IDirect3DSurface8," \
    "72*16/76:i32{=-1}},0xb80:u32{=2},0xb90:ptr[0x18]:{8:u32{=0,1},20:u32{=0,1}}@heap,0xb98:i32[-1..1]}," \
    "8:ptr[16]:com=IDirect3DDevice8,28*2/4:u32{=0,8},36:u32{=640,1024}," \
    "40:u32{=480,768},48:f32{=1.0},0x34*256/4:u32{=0,1,2},0x434*256/1:u8{=0,0x80},0x534*8/4:u32{=0,1}," \
    "0x554:u32{=3},0x559:u8{=2,4},0x56d:u8{=0,1},0x574*256/1:u8{=0xff},0xe78*256/4:u32{=0,1,2},0x1278*256/1:u8{=0,0x80}," \
    "0x1378*256/4:i32{=-1},0x1f7c*8/4:u32{=0,0x40},0x1f9c*8/1:u8{=0,1,0x80},0x1fa4:u8{=0,1}," \
    "0x1fa8:ptr[0x50]:bytes,0x1fac:u8{=0,1,0x80},0x1fd8*48/4:f32[-2..2],0x20d8:u8{=0,1},0x20e0*26/4:f32[-2..2]," \
    "0x24ac:u32{=64},0x24b0:ptr[0x1600]:u32{=0},0x24b4:ptr[256]:u32{=0}},"
#define SPEC_WEATHER \
    "0xa53348:ptr[0x180]:{4:ptr[16]:bytes,0x18:f32[0..1],0x1c:f32{=0,0,0.05,0.25,0.75,1},0x20:f32{=0,0,0.1,0.5},0x24*8/4:f32{=0,0.25,0.5,1}," \
    "8:ptr[0x2b8]:{0x2a0:ptr[0x200]:bytes},0xc*2/4:ptr[0x200]:u8{=0}," \
    "0x48:u32,0x4c*7/4:f32{=0,0.5},0x68*26/4:f32[-2..2],0xd8:u8{=0,1},0xdc:u32[0..3],0xe0:u32[1..4],0xe4:u32[1..2],0xe8:u8{=0,0,1}," \
    "0xec:u32{=0,1000},0xf0:u32{=1,500,99999},0xf4*18/4:f32[-0.25..1.25]," \
    "0x140:i32{=0xc,0,1},0x148:u32{=0xb31000},0x14c:u32{=0xb31024},0x154:u8{=0,1}}," \
    "0xa71864:u32[0..12],0xa71800*16/4:f32[0.1..1],0xb31000*9/4:i32[0..3],"
#define SPEC_TRACK \
    "0xa512b4:ptr[0x298]:{0:u32{=0x5f0548},0x1ac:ptr[16]:bytes,0x1dc:u32{=0,0,0,1,4}," \
    "0x1e0:ptr[0x1b0]:{8*5/84:u32[0..0x44],0xc*5/84:u32[0..2],16*5/84:u32[0..2]," \
    "20*5/84:f32{=0.5,2,1e30},24*5/84:f32{=0,0.5,2},28*5/84:f32{=0,0.5,2}}},"
#define SPEC_CAR_COMMON \
    "24:ptr[16]:bytes,0x1c:i32[0..2],0x28:ptr[16]:{0:u32{=0x616c636d,0x616c634d},4:u32{=0x006e6572,0x006e6552}}," \
    "0x168*25/672:u32{=25},0x16c*25/672:u32{=25},0x170*25/672:u32{=25}"
#define SPEC_CARS \
    "0xa53a94:u32{=0,1,3,3,3,3},0xa51fd8*22/4:ptr[0x5000]:{" SPEC_CAR_COMMON "},0xa51fd4*5/4:ptr[0x5000]:{" SPEC_CAR_COMMON "," \
    "32:u8{=0,1},36:u8{=0,1},0x174*25/672:u8{=0,1},0x178*25/672:ptr[0xc0]:u32[0..3],0x1b4*12/4:f32[-1..1]," \
    "0x2d4*25/672:u8{=0,1},0x334*15/4:f32[-1..1],0x374*15/4:f32[-1..1],0x370*2/64:f32{=1},0xd0:i32{=-1,0,1}," \
    "0x4368*400/4:f32[-2..2],0x4a07:u8{=0,1},0x4a30:ptr[64]:{48:u32{=0,0x7f,0xff}},0x4a54:u8[0..5],0x4a58:u32[0..100]," \
    "0x4b60:u8{=0,1},0x4b68*3/4:f32[-9..9]}," \
    "0xa5110c*4/4:i32{=0,1,2,3,-1},0xa955bc*22/4:u32{=0,1,1,1},0xaa1b54:u8{=0,1}," \
    "0xa4f55c:ptr[0x4800]:{0x3c38:u8{=0xff},0x3c44:u32[0..3],0x3c48:u32[0..3],0x3c4c*4/120:u32[0..2]," \
    "0x3c50*4/120:f32[-20..99],0x3cb4*4/120:f32[0..1],0x3cb9*4/120:u8{=0,1},0x3cba*4/120:u8{=0,1}," \
    "0x3cbb*4/120:u8{=0,1},0x3cc1*4/120:u8{=0,1},0x469c:ptr[256]:u32[0..100],0x46a0:u8{=0,1}},"
#define SPEC_STATE \
    ",0xa663cc:u8{=0,1,1},0xa4b860:u8{=1},0xa502c8:ptr[256]:bytes,0xae6620:u32{=640,2048},0xae6624:u32{=480,768}," \
    "0xa51198:ptr[0x1f00]:{8:u32{=0,1},0xc*2/4:i32[0..21],0x1cc0:u32{=16}}," \
    "0xa519e8:ptr[0x140]:{4:ptr[16]:bytes},0xa717a8:ptr[0x2a0]:{0x20c:ptr[256]:bytes},0xa717e0:u32[0..9999999]," \
    "0xa6e21c:u8{=0,0,128,160,192,64},0x64594c:u8{=1,1,2}," \
    "0xa53294*3/4:f32[-1..1],0xa53a54:u8{=0,1,2},0xa53ad0:u8{=0,1}," \
    "0xa4fbc0:f32{=0.2,2},0xa532a0:f32{=0.3,1.2},0xa533f8:f32{=10,4000},0xa53290:f32{=0.3,1.2}," \
    "0xa53a58:nptr[0x30]:{0:ptr[0x60]:bytes,8:u8{=0}," \
    "9:u8{=0,1,2},0xc:ptr[16]:bytes,16:ptr[64]:{0:ptr[32]:{16:u32{=0x4d4c70}}},0x1c:i32{=-1,0,1}}," \
    "0x645954:u8{=0,1,1},0xa4f558:ptr[0x600]:{0x55:u8{=1},0x514:ptr[0x200]:u8{=0}}," \
    "0xa6c0fc:ptr[16]:com=IDirect3DDevice8,0x9fb3e4:ptr[16]:bytes"
// The two pass-settings blocks the frame hands to 0x0049a1a0: the mirrors' and the main view's.
#define SPEC_SETTINGS \
    ",0xa66440*3/4:u32{=1,2,3},0xa6653c*3/4:u32{=1,2,3},0xa6644c*2/0xfc:u32[0..20],0xa66534*2/0xfc:u32{=50,100}"
#define SPEC_CREWS \
    "0xa539bc:ptr[0x660]:{0:u8{=0,1},20:ptr[16]:i32[0..2],24:ptr[16]:u32{=0},0x24*2/4:ptr[0x40]:bytes,0x2c:ptr[0x100]:bytes," \
    "48:i32{=0},52:u32{=0},0x54:i32[-1..8],0xe8:ptr[16]:bytes," \
    "0x184:u8{=0,1},0x188:ptr[0xf0]:u32{=0},0x198:ptr[0x8b50]:bytes,0x224:u32{=0,1},0x650:ptr[256]:u32{=0}}," \
    "0xa539c0:ptr[0x100]:{4:ptr[0x190]:{*bytes,0x183:u8{=0,1,0x80}},0x48:ptr[0xdc8]:u8{=0,1,0x15,0x2a,0x3f,0xff}}," \
    "0xaa0820:ptr[64]:f32,"
#define SPEC_GROUND \
    ",0x9fb0bc:ptr[48]:{0*2/24:u16{=0},2*2/24:u16{=1},4*2/24:u16{=2},6*2/24:u16{=2,4,8,16},8*2/24:f32[-1..1]," \
    "12*2/24:f32[0.5..1],16*2/24:f32[-1..1],20*2/24:f32[-3..3]}"
#define SPEC_FLAGS \
    ",0xa4f5a8:ptr[0x520]:u8{=0},0xa64f3c:ptr[16]:bytes"
#define SPEC_OBJECTS \
    "0xa51f9c:ptr[256]:{4:ptr[16]:bytes,0xc:ptr[256]:{0*8/28:u32[0..640],4*8/28:u32[0..480]," \
    "0xc*8/28:u32{=0x4b,0x4d},16*8/28:i32{=-1},24*8/28:u32[0..3]},20:ptr[64]:u32[0..3]," \
    "24:u32[0..3],64:i32{=-1}}," \
    "0xa4fcc8:ptr[0xd90]:{0:u32{=0,1},76:ptr[16]:bytes,0x98*294/4:u32{=0,1}," \
    "0x530*294/4:i32{=-1,0,1,2,3},0x9c8*294/1:u8{=0,1}," \
    "0xc84*11/4:f32{=0,1,-1.5},0xc9c:i32{=-1,0,1},0xd84:f32[0.01..3]," \
    "0xd88*2/4:ptr[0x2a0]:{0:ptr[32]:{16:u32{=0x4d4c70,0x4d4c90}},0x1b0:i32[0..3],0x1b4:ptr[0xd8]:" \
    "{8*4/52:ptr[32]:{0:ptr[256]:bytes,4:ptr[0x200]:bytes,8:ptr[0x400]:bytes},0xc*4/52:i32[0..3]}," \
    "0x1bc:ptr[0xc0]:bytes,0x1c0:ptr[0x1c8]:f32[-9..9],0x1c4:ptr[64]:i32{=-1},0x1f8:u8{=0,1},0x1fc:i32[0..2]}}," \
    "0xa53358:ptr[0x240]:{0:ptr[0x2a0]:{0x1b0:u32{=0,1},0x1c0:ptr[0x200]+0x100:{0*128/4:f32{=0,1,2.5,-3}}," \
    "0x1c4:ptr[64]:i32{=-1},0x1d0:ptr[0x440]:u8{0x4c,0x43,0x44,0}}," \
    "8:ptr[16]:{0*3/4:ptr[0xb30]:{0x468:i32{=-1},0x470:ptr[16]:com=IDirect3DVertexBuffer8," \
    "0x474:ptr[0x2060]:{8:ptr[16]:com=IDirect3DDevice8}}}}," \
    "0xa513c8:ptr[0x99c0]:{0xc:ptr[16]:bytes,20:ptr[16]:bytes,24:ptr[16]:bytes,0x4a0:i32{=-1}," \
    "0x4d8:u32{=36},0x9948:ptr[0x4000]:bytes,0x994c:u32[0..3],0x15f4:ptr[16]:{0:ptr[256]:bytes}," \
    "0x15f8:u32{=0xa51fd8},0x8b2c*2/4:u32,0x8b34:ptr[16]:com=IDirect3DVertexBuffer8}," \
    "0x9fb3f8*20/4:ptr[256]:bytes," \
    "0xa53a80:ptr[256]:{4:ptr[16]:bytes,8:u32{=0xa51fd8},28*22/8:u8{=0,1}," \
    "0x20*22/8:ptr[256]:{4:u32[0..3],16*3/4:f32[-9..9],0x30:u8{=0,1},52:f32[0..10]},0xcc:u8{=0,1}}," SPEC_CREWS \
    "0xa4f5a0:ptr[16]:layout=didev_004ad3d0,0xa53980:ptr[256]:u32{=0}"
// Every object of the frame holds the one engine (0x00a4dc28), LOD manager and render target manager.
// A full panel redraw (car byte +0x83, bit 5) comes with a single view: in the second view the labels would
// land on the cockpit pointer (0x00a4fcc8 follows the two camera matrices) and the original faults.
#define SPEC_CORR \
    "0x64594c:const_if_nonzero[0x66ff73,1,1],0xa53ad0:const_if_nonzero[0x66ff73,0,1]," \
    "0xa4dc28*+4*+4:copy_always[0xa4dc28],0xa53348*+4:copy_always[0xa4dc28],0xa51f9c*+4:copy_always[0xa4dc28]," \
    "0xa513c8*+0xc:copy_always[0xa4dc28],0xa513c8*+20:copy_always[0xa4f55c]," \
    "0xa513c8*+24:copy_always[0xa51f9c],0xa51fd4#23/4*+24:copy_always[0xa4dc28]," \
    "0xa4fcc8*+76:copy_always[0xa4dc28],0xa53a58*+0xc:copy_always[0xa4dc28],0xa53a80*+4:copy_always[0xa4dc28]," \
    "0xa53a80*+0x20#22/8*+0:copy_always[0xa53a80],0xa519e8*+4:copy_always[0xa4dc28]," \
    "0xa539bc*+0xe8:copy_always[0xa4dc28],0x9fb3e4:copy_always[0xa4dc28],0xa64f3c:copy_always[0xa4dc28]"

GP4_IMPL(0x0049dbb0, ProcessRaceFrame,
    "cdecl() -> void; globals=layout=" SPEC_LAYOUTS "; gfields={" SPEC_FRAME SPEC_BRIDGE SPEC_ENGINE SPEC_WEATHER SPEC_TRACK SPEC_CARS
    SPEC_OBJECTS SPEC_STATE SPEC_GROUND SPEC_FLAGS SPEC_SETTINGS "}; corr={" SPEC_CORR "}; "
    "comfail=off:IDirect3DVertexBuffer8::Lock; maxinsn=20000000; wall=3600")
