#include <gp4/gp4.h>

typedef int32_t(__stdcall* GetEffectInfo_t)(void*, void* info, const void* guid);
typedef int(__stdcall* MessageBoxExA_t)(void*, const char* text, const char* caption, uint32_t type, uint16_t language);

struct EffectInfo {  // DIEFFECTINFOA
    uint32_t size;
    uint8_t guid[16];
    uint32_t type, staticParameters, dynamicParameters;
    char name[260];
};
enum { kGetEffectInfo = 0x50 / 4, kCapsSize = 44, kForceFeedback = 0x100, kTypeSpecific = 0x100 };

// Adds `flags` to the effects the joystick can change while they run, if it can for this kind of effect.
static void CheckEffect(int32_t joystick, EffectInfo* info, uint32_t guid, uint32_t flags)
{
    void* const device = GP4_ARRAY(void*, 0x00ae69a4)[joystick];  // g_apDInput_JoyDevices_4
    if (reinterpret_cast<GetEffectInfo_t>((*reinterpret_cast<void***>(device))[kGetEffectInfo])(
            device, info, reinterpret_cast<void*>(guid)) == 0
        && (info->dynamicParameters & kTypeSpecific) != 0) {
        GP4_ARRAY(uint32_t, 0x00ae6ae4)[joystick] |= flags;
    }
}

// Sets force feedback up for a joystick, or says that it has none. Returns 1 when its effect was made.
// FUNCTION: GP4 0x005068c0
uint8_t __stdcall DInput_SetupForceFeedbackForDevice(int32_t joystick)
{
    if ((GP4_GLOBAL(uint32_t, 0x00ae6a1c + joystick * kCapsSize) & kForceFeedback) != 0
        && GP4_GLOBAL(uint8_t, 0x007a8e0c) != 0) {  // g_bFFB_MasterEnable_NoWriter
        EffectInfo info;
        info.size = sizeof(info);
        CheckEffect(joystick, &info, 0x005f63d0, 6);
        CheckEffect(joystick, &info, 0x005f63c0, 0x60);
        CheckEffect(joystick, &info, 0x005f63b0, 0x18);
        return gp4::cdecl_<0x00506750, int>(joystick) != 0;  // DInput_CreateConstantForceEffect
    }
    GP4_IAT(MessageBoxExA_t, 0x005f02f0)(GP4_GLOBAL(void*, 0x00b1c7f0), reinterpret_cast<const char*>(0x0066d070),
                                         reinterpret_cast<const char*>(0x0066d078), 0x30, 9);
    return 0;
}
GP4_IMPL(0x005068c0, DInput_SetupForceFeedbackForDevice, "stdcall(i32[0..1]) -> u8; gfields={0x00ae69a4:ptr[16]:com=IDirectInputDevice8A, 0x00ae69a8:ptr[16]:com=IDirectInputDevice8A, 0x00ae6a1c*2/44:u32{=0x100,0x101,0x1ff,0x5100,0xff}, 0x007a8e0c:u8{=1,1,1,0xff,0}, 0x00ae6ae4*2/4:u32, 0x00b1c7f0:u32}; model=0x506750")
