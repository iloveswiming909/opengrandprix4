#include <gp4/gp4.h>
#include <gp4/dinput8.h>

#define g_apDInput_JoyEffects_4x10 GP4_ARRAY(uint32_t, 0x00ae68b8)
#define g_abFFB_RawForceEffectGuid GP4_ARRAY(uint32_t, 0x00ae6958)
#define g_abFFB_DiEffectParams_0x38 GP4_ARRAY(uint32_t, 0x00ae696c)
#define g_apDInput_JoyDevices_4 GP4_ARRAY(void*, 0x00ae69a4)
#define g_abDInput_JoyHasSlider_4 GP4_ARRAY(uint8_t, 0x00ae6ac8)
#define g_anDInput_JoyFFAxisCount_4 GP4_ARRAY(uint32_t, 0x00ae6acc)
#define g_nFFB_ConstantForceMagnitude GP4_ARRAY(uint32_t, 0x00ae6af4)
#define DAT_005f6280 GP4_ARRAY(const uint32_t, 0x005f6280)
#define DAT_005f63e0 GP4_ARRAY(const uint32_t, 0x005f63e0)
#define DAT_0066c9b0 GP4_ARRAY(uint32_t, 0x0066c9b0)
#define DAT_00ae689c GP4_ARRAY(uint32_t, 0x00ae689c)
#define DAT_00ae69b4 GP4_ARRAY(uint32_t, 0x00ae69b4)

typedef long(__stdcall* EnumObjects_t)(void* self, void* callback, void* context, uint32_t flags);
typedef long(__stdcall* CreateEffect_t)(void* self, const void* guid, const void* params, void* effect, void* outer);
typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

// Creates the constant force effect of joystick `joy`: counts its force-feedback axes, fills the shared
// DIEFFECT and creates the effect with the raw force GUID, or the constant force GUID if the raw one is null.
// Returns 1 on success, 0 if the effect could not be created.
// FUNCTION: GP4 0x00506750
int __cdecl DInput_CreateConstantForceEffect(int joy) {
    g_anDInput_JoyFFAxisCount_4[joy] = 0;
    g_abDInput_JoyHasSlider_4[joy] = 0;
    void* device = g_apDInput_JoyDevices_4[joy];
    if (reinterpret_cast<EnumObjects_t>((*reinterpret_cast<void***>(device))[4])(
            device, reinterpret_cast<void*>(0x005066e0), &joy, 3) < 0) {
        g_anDInput_JoyFFAxisCount_4[joy] = 0;
    }

    for (int i = 0; i < 6; ++i) {
        DAT_00ae689c[i] = 0;
    }
    g_abFFB_DiEffectParams_0x38[2] = 0xffffffff;
    g_abFFB_DiEffectParams_0x38[5] = 0xffffffff;
    const uint32_t axes = g_anDInput_JoyFFAxisCount_4[joy];
    int same = 0;
    while (same < 4 && g_abFFB_RawForceEffectGuid[same] == DAT_005f6280[same]) {
        ++same;
    }
    g_abFFB_DiEffectParams_0x38[11] = 4;
    g_abFFB_DiEffectParams_0x38[0] = 0x38;
    g_abFFB_DiEffectParams_0x38[1] = 0x12;
    g_abFFB_DiEffectParams_0x38[3] = 0;
    g_abFFB_DiEffectParams_0x38[4] = 10000;
    g_abFFB_DiEffectParams_0x38[6] = 0;
    g_abFFB_DiEffectParams_0x38[10] = 0;
    g_abFFB_DiEffectParams_0x38[9] = reinterpret_cast<uint32_t>(DAT_00ae69b4);
    g_abFFB_DiEffectParams_0x38[7] = axes;
    g_abFFB_DiEffectParams_0x38[8] = reinterpret_cast<uint32_t>(DAT_0066c9b0);
    DAT_00ae69b4[0] = 1;
    DAT_00ae69b4[1] = 1;
    g_abFFB_DiEffectParams_0x38[12] = reinterpret_cast<uint32_t>(g_nFFB_ConstantForceMagnitude);

    const OutputDebugStringA_t debugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    long result;
    if (same != 4) {
        debugString("Using raw force\n");
        void* dev = g_apDInput_JoyDevices_4[joy];
        result = reinterpret_cast<CreateEffect_t>((*reinterpret_cast<void***>(dev))[18])(
            dev, g_abFFB_RawForceEffectGuid, g_abFFB_DiEffectParams_0x38,
            &g_apDInput_JoyEffects_4x10[joy * 10], 0);
    } else {
        debugString("Using Constant force\n");
        void* dev = g_apDInput_JoyDevices_4[joy];
        result = reinterpret_cast<CreateEffect_t>((*reinterpret_cast<void***>(dev))[18])(
            dev, DAT_005f63e0, g_abFFB_DiEffectParams_0x38, &g_apDInput_JoyEffects_4x10[joy * 10], 0);
    }
    if (result < 0) {
        g_apDInput_JoyEffects_4x10[joy * 10] = 0;
        debugString("Could not create constant force effect\n");
        return 0;
    }
    return 1;
}
GP4_IMPL(0x00506750, DInput_CreateConstantForceEffect,
         "cdecl(u32[0..3]) -> i32; gfields={0x00ae69a4*4/4:ptr[16]:com=IDirectInputDevice8A, 0x00ae6958*4/4:u32{=0,0,0,1}}")
