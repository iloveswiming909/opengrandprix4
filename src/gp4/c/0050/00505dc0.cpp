#include <gp4/gp4.h>
#include <gp4/dinput8.h>

#pragma pack(push, 1)
struct Guid16 { uint32_t d[4]; };
struct JoyCaps { uint32_t dwSize; uint32_t dwFlags; uint8_t rest[0x24]; };
struct JoyEffectRow { IDirectInputEffect* slot[10]; };
struct PropDword { uint32_t dwSize, dwHeaderSize, dwObj, dwHow, dwData; };
#pragma pack(pop)

typedef void(__stdcall* DebugString_t)(const char*);
typedef int(__stdcall* Foreground_t)(void*);

#define g_pDI GP4_GLOBAL(IDirectInput8A*, 0x00ae6898)
#define g_joyCount GP4_GLOBAL(uint32_t, 0x00ae6af8)
#define g_joyDevices GP4_ARRAY(IDirectInputDevice8A*, 0x00ae69a4)
#define g_joyEffects GP4_ARRAY(JoyEffectRow, 0x00ae68b8)
#define g_joyGuids GP4_ARRAY(Guid16, 0x00ae69c0)
#define g_joyCaps GP4_ARRAY(JoyCaps, 0x00ae6a18)
#define g_prop GP4_GLOBAL(PropDword, 0x00ae6a00)
#define g_ffbEnable GP4_GLOBAL(uint8_t, 0x007a8e0c)
#define g_hWnd GP4_GLOBAL(void*, 0x00b1c7f0)
#define DebugOut GP4_IAT(DebugString_t, 0x005f0290)

static __forceinline void CloseDInput() {
    if (g_pDI != 0) {
        DebugOut("Closing DINPUT\n");
        if (g_joyCount != 0) {
            for (uint32_t i = 0; i < g_joyCount; i++) {
                if (g_joyDevices[i] != 0) {
                    g_joyDevices[i]->Acquire();
                    for (int j = 0; j < 10; j++) {
                        if (g_joyEffects[i].slot[j] != 0) {
                            g_joyEffects[i].slot[j]->Stop();
                            g_joyEffects[i].slot[j]->Release();
                            g_joyEffects[i].slot[j] = 0;
                        }
                    }
                    g_joyDevices[i]->Unacquire();
                    g_joyDevices[i]->Release();
                    g_joyDevices[i] = 0;
                }
            }
        }
        g_pDI->Release();
        g_pDI = 0;
    }
}

// Creates the DirectInput 8 object, enumerates the joysticks and sets up each device
// (data format, cooperative level, axis properties and force feedback).
// FUNCTION: GP4 0x00505dc0
uint8_t __cdecl DInput_Init() {
    Guid16 guidA = GP4_GLOBAL(Guid16, 0x005f6280);
    GP4_GLOBAL(Guid16, 0x00ae6958) = guidA;
    GP4_GLOBAL(Guid16, 0x00ae6748) = guidA;

    if (gp4::stdcall_<0x005a45d0, int>(GP4_GLOBAL(void*, 0x00b1c888), 0x800,
                                       (void*)GP4_ARRAY(uint8_t, 0x005f6480), &g_pDI, 0) < 0) {
        return 0;
    }
    int hr = g_pDI->EnumDevices(4, (void*)0x00506390, 0, 1);
    if (hr < 0) {
        CloseDInput();
        return 0;
    }
    if (g_joyCount == 0) {
        DebugOut("No joysticks found\n");
        return 0;
    }
    for (uint32_t n = 0; n < g_joyCount; n++) {
        g_joyCaps[n].dwSize = 0x2c;
        if (g_pDI->CreateDevice((const GUID_*)&g_joyGuids[n], &g_joyDevices[n], 0) < 0 ||
            (hr = g_joyDevices[n]->GetCapabilities(&g_joyCaps[n])) < 0) {
            CloseDInput();
            return 0;
        }
    }

    g_prop.dwSize = 0x14;
    g_prop.dwHeaderSize = 0x10;
    g_prop.dwObj = 0;
    g_prop.dwHow = 0;
    g_prop.dwData = 1;

    for (uint32_t i = 0; i < g_joyCount; i++) {
        if (g_joyDevices[i]->SetDataFormat((void*)GP4_ARRAY(uint8_t, 0x005f6264)) < 0) {
            return 0;
        }
        if (g_joyDevices[i]->SetCooperativeLevel(g_hWnd, 5) < 0) {
            return 0;
        }
        if (i == 0 && (g_joyCaps[0].dwFlags & 0x100) && g_ffbEnable) {
            const DebugString_t debugOut = DebugOut;
            GP4_GLOBAL(uint8_t, 0x007a8e0d) = 0xff;
            debugOut("Supported FF Effects for this stick...\n");
            g_joyDevices[0]->EnumEffects((void*)0x00506a70, 0, 0);
            debugOut("End of list\n");
            g_prop.dwObj = 0;
            g_prop.dwHow = 0;
            g_prop.dwData = 0;
            g_joyDevices[0]->SetProperty((const GUID_*)9, &g_prop);
        }
        const DebugString_t debugOut = DebugOut;
        if (g_joyCaps[i].dwFlags & 8) {
            debugOut("Device has Polled Data Format\n");
        }
        if (g_joyCaps[i].dwFlags & 2) {
            debugOut("Device is Polled Device\n");
        }
        debugOut((g_joyCaps[i].dwFlags & 0x800) ? "Device supports Saturation\n"
                                                : "Device doesn't support Saturation\n");
        debugOut((g_joyCaps[i].dwFlags & 0x1000) ? "Device supports Pos Neg Coeffieicents\n"
                                                 : "Device doesn't support Pos/Neg Coefficients\n");
        debugOut((g_joyCaps[i].dwFlags & 0x2000) ? "Device supports Pos Neg Saturation\n"
                                                 : "Device doesn't support Pos Neg Saturation\n");
        debugOut((g_joyCaps[i].dwFlags & 0x4000) ? "Device supports deadband\n"
                                                 : "Device doesn't support deadband\n");
        GP4_IAT(Foreground_t, 0x005f02ec)(g_hWnd);

        g_prop.dwObj = 0;
        g_prop.dwHow = 0;
        g_prop.dwData = 1;
        hr = g_joyDevices[i]->SetProperty((const GUID_*)0xa, &g_prop);
        if (hr < 0) {
            return 0;
        }
        if ((g_joyCaps[i].dwFlags & 0x100) && g_ffbEnable) {
            gp4::stdcall_<0x005068c0, int>(i);
        }
        if (g_ffbEnable) {
            hr = g_joyDevices[i]->Acquire();
            if (hr < 0) {
                hr = 0;
            }
            if (g_ffbEnable && (g_joyCaps[i].dwFlags & 0x100)) {
                if (i == 0) {
                    GP4_GLOBAL(uint8_t, 0x007a97a0) = 0xff;
                } else if (i == 1) {
                    GP4_GLOBAL(uint8_t, 0x007a97a1) = 0xff;
                }
                for (int j = 0; j < 10; j++) {
                    if (g_joyEffects[i].slot[j] != 0) {
                        if (g_joyEffects[i].slot[j]->Download() >= 0) {
                            g_joyEffects[i].slot[j]->Start(1, 0);
                        }
                    }
                }
            }
        }
    }
    if (hr < 0) {
        return 0;
    }
    GP4_GLOBAL(IDirectInputDevice8A*, 0x00ae6adc) = g_joyDevices[0];
    return 1;
}
GP4_IMPL(0x00505dc0, DInput_Init, "cdecl() -> u8; gfields={0x00ae6af8:u32[0..2], 0x007a8e0c:u8{=0,255}, 0x00ae69a4*4/4:nptr[16]:com=IDirectInputDevice8A, 0x00ae68b8*40/4:nptr[16]:com=IDirectInputEffect, 0x00ae6898:ptr[16]:com=IDirectInput8A, 0x00ae6a1c:u32, 0x00ae6a48:u32, 0x00b1c7f0:u32, 0x00b1c888:u32}; emu=skip:win32 SetForegroundWindow")
