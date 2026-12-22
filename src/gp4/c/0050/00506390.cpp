#include <gp4/gp4.h>

#pragma pack(push, 1)
// EnumDevices callback argument (a DIDEVICEINSTANCEA-like record). The original reads the
// 16-byte instance GUID at +4 and the NUL-terminated instance name at +0x28.
struct EnumDeviceInstance {
    uint32_t dwSize;             // 0x00
    uint8_t guidInstance[16];    // 0x04
    uint8_t pad14[0x14];         // 0x14
    char tszInstanceName[260];   // 0x28
};
#pragma pack(pop)

struct Guid16 { uint8_t b[16]; };

#define g_dwDInput_JoyDeviceCount GP4_GLOBAL(uint32_t, 0x00ae6af8)   // device slot count
#define g_abDInput_JoyNameHasThrustmaster_4 GP4_ARRAY(uint8_t, 0x00ae6968)     // per-slot: name matched a Thrustmaster string
#define g_abDInput_JoyInstanceGuids_4x16 GP4_ARRAY(uint8_t, 0x00ae69c0)     // per-slot 16-byte instance GUID records
#define g_abDInput_JoyIsThrustmasterFF_4 GP4_ARRAY(uint8_t, 0x00ae6a14)     // per-slot byte, cleared here
#define STR_ThrustMaster GP4_ARRAY(const char, 0x0066cfb8)
#define STR_Thrustmaster GP4_ARRAY(const char, 0x0066cfc8)

// Stores the enumerated device's instance GUID and flags Thrustmaster wheels by name.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_abDInput_JoyInstanceGuids_4x16, g_abDInput_JoyIsThrustmasterFF_4, g_abDInput_JoyNameHasThrustmaster_4, g_dwDInput_JoyDeviceCount.
// FUNCTION: GP4 0x00506390
int __stdcall DirectInput_EnumDevicesCallback(EnumDeviceInstance* inst, void* pvRef) {
    if (g_dwDInput_JoyDeviceCount >= 4)
        return 0;
    uint32_t slot = g_dwDInput_JoyDeviceCount;
    *(Guid16*)(g_abDInput_JoyInstanceGuids_4x16 + slot * 16) = *(const Guid16*)inst->guidInstance;
    int t1 = gp4::cdecl_<0x005db400, int>(inst->tszInstanceName, STR_Thrustmaster);
    int t2 = gp4::cdecl_<0x005db400, int>(inst->tszInstanceName, STR_ThrustMaster);
    g_abDInput_JoyNameHasThrustmaster_4[slot] = (t1 == 0 && t2 == 0) ? 0 : 1;
    g_abDInput_JoyIsThrustmasterFF_4[slot] = 0;
    g_dwDInput_JoyDeviceCount = slot + 1;
    return 1;
}
GP4_IMPL(0x00506390, DirectInput_EnumDevicesCallback, "stdcall(ptr[0x128]:{0x4*4/4:i32, 0x28:u32{=0x75726854,0x58415443}, 0x2c:u32{=0x616d7473}, 0x30:u32{=0x72657473}}, i32) -> i32; gfields={0x00ae6af8:u32[0..5]}")
