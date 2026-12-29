#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);
typedef char*(__stdcall* lstrcpyA_t)(char* to, const char* from);
typedef char*(__stdcall* lstrcatA_t)(char* to, const char* from);
typedef uint32_t(__stdcall* GetClassLongA_t)(void* window, int32_t index);

#pragma pack(push, 1)
// The adapter list 0x00504da0 builds: adapters, their devices, and each device's usable modes.
struct DisplayMode_005053a0 {
    uint32_t Width, Height, Format, DepthFormat, Behavior;
};
struct Device_005053a0 {
    uint32_t DeviceType;             // 0x000
    D3DCAPS8 Caps;                   // 0x004
    uint8_t Unknown0d8[0xe8 - 0xd8];
    uint32_t MultiSampleType;        // 0x0e8
    uint32_t Unknown0ec;
    uint32_t NumModes;               // 0x0f0
    DisplayMode_005053a0 Modes[150]; // 0x0f4
};
struct Adapter_005053a0 {
    D3DADAPTER_IDENTIFIER8 Identifier; // 0x000
    uint32_t Index;                    // 0x42c
    uint32_t CurrentDevice;            // 0x430
    uint32_t NumDevices;               // 0x434
    Device_005053a0 Devices[5];        // 0x438
};
#pragma pack(pop)
static_assert(sizeof(Device_005053a0) == 0xcac && sizeof(Adapter_005053a0) == 0x4394, "adapter list layout");

#define g_pD3D GP4_GLOBAL(IDirect3D8*, 0x00a6c100)
#define g_pD3DDevice GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)
#define g_dwD3D_Windowed GP4_GLOBAL(int32_t, 0x00a6fe68)
#define g_dwD3D_MultiSampleCount GP4_GLOBAL(uint32_t, 0x00ae6738)
#define g_adapters GP4_ARRAY(Adapter_005053a0, 0x00abc150)
#define g_currentAdapter GP4_GLOBAL(uint32_t, 0x00ae6710)
#define g_desktopMode GP4_GLOBAL(D3DDISPLAYMODE, 0x00ae6718)
#define g_present GP4_GLOBAL(D3DPRESENT_PARAMETERS, 0x00ae6620)
#define g_clientRect GP4_ARRAY(int32_t, 0x00ae669c)
#define g_hWnd GP4_GLOBAL(void*, 0x00b1c7f0)
#define g_deviceText GP4_ARRAY(char, 0x00ae66b0)
#define DAT_0066b9b0 GP4_GLOBAL(uint32_t, 0x0066b9b0)
#define DAT_009fa9f0 GP4_GLOBAL(uint32_t, 0x009fa9f0)   // lockable back buffer wanted
#define DAT_00a662d8 GP4_GLOBAL(uint32_t, 0x00a662d8)   // presentation interval setting 0..4
#define DAT_00abc13c GP4_GLOBAL(int32_t, 0x00abc13c)    // depth buffer wanted
#define DAT_00abc148 GP4_GLOBAL(uint32_t, 0x00abc148)   // show the device cursor
#define DAT_00ae6684 GP4_GLOBAL(uint32_t, 0x00ae6684)
#define DAT_00ae6694 GP4_GLOBAL(uint32_t, 0x00ae6694)
#define DAT_00ae6518 GP4_GLOBAL(D3DSURFACE_DESC, 0x00ae6518)
#define DAT_00ae6540 GP4_GLOBAL(D3DCAPS8, 0x00ae6540)

static void Log(const char* text) { GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text); }

// The status in eax and, in edx, what the original leaves there (callers can read it).
static __forceinline uint64_t Result(int32_t status, void* edx) {
    return static_cast<uint64_t>(reinterpret_cast<uint32_t>(edx)) << 32 | static_cast<uint32_t>(status);
}

// Creates the Direct3D device for a mode of the current adapter's `deviceType` device: finds the device and the
// mode, picks the highest multisample type the surface formats support, fills the present parameters, creates the
// device and describes it in the text at 0x00ae66b0. Returns -1 when nothing matches, else the last HRESULT.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005053a0
uint64_t __cdecl D3D_Initialize3DEnvironment(uint32_t width, uint32_t height, uint32_t format, uint32_t useHwTnl,
                                            uint32_t deviceType) {
    char text[128];
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0066c3a4), width, height, useHwTnl);
    Log(text);

    Adapter_005053a0* adapter = &g_adapters[g_currentAdapter];
    DAT_0066b9b0 = adapter->CurrentDevice;
    Device_005053a0* device = &adapter->Devices[DAT_0066b9b0];
    const uint32_t numDevices = adapter->NumDevices;
    uint32_t i;
    for (i = 0; i < numDevices; i++) {
        device = &adapter->Devices[i];
        if (device->DeviceType == deviceType) break;
    }
    if (i == numDevices) {
        return Result(-1, numDevices == 0 ? static_cast<void*>(adapter) : &adapter->Devices[numDevices]);
    }

    DisplayMode_005053a0* mode = device->Modes;
    const uint32_t numModes = device->NumModes;
    for (i = 0; i < numModes; i++, mode++) {
        if (mode->Width == width && mode->Height == height && mode->Format == format) break;
    }
    if (i >= numModes) {
        Log(GP4_ARRAY(const char, 0x0066c358));
        return Result(-1, nullptr);
    }
    Log(GP4_ARRAY(const char, 0x0066c300));

    int32_t hr = g_pD3D->GetAdapterDisplayMode(g_currentAdapter, &g_desktopMode);
    if (hr < 0) return Result(hr, nullptr);

    uint32_t* present = reinterpret_cast<uint32_t*>(&g_present);
    for (int k = 0; k < 13; k++) present[k] = 0;
    g_present.Flags = 0;

    if (g_dwD3D_MultiSampleCount != 0) {
        uint32_t formats[5];
        formats[2] = 0x16;
        formats[3] = 0x17;
        formats[4] = 0;
        do {
            formats[0] = mode->Format;
            formats[1] = 0x14;
            if (g_dwD3D_Windowed != 0) {
                formats[1] = 0;
                formats[0] = g_desktopMode.Format;
            }
            for (int8_t f = 0; formats[f] != 0; f++) {
                const int32_t check = g_pD3D->CheckDeviceMultiSampleType(
                    g_currentAdapter, device->DeviceType, formats[f], g_dwD3D_Windowed, g_dwD3D_MultiSampleCount);
                if (check >= 0) {
                    g_present.Flags = 0;
                    g_present.SwapEffect = 1;
                    device->MultiSampleType = g_dwD3D_MultiSampleCount;
                    goto chosen;
                }
                if (check == (int32_t)0x8876086c) {
                    Log(GP4_ARRAY(const char, 0x0066c2c8));
                } else if (check == (int32_t)0x8876086a) {
                    Log(GP4_ARRAY(const char, 0x0066c280));
                } else if (check == (int32_t)0x8876086b) {
                    Log(GP4_ARRAY(const char, 0x0066c254));
                }
            }
            g_dwD3D_MultiSampleCount = g_dwD3D_MultiSampleCount - 1;
        } while (g_dwD3D_MultiSampleCount != 0);
    }

chosen:
    if (DAT_009fa9f0 != 0) g_present.Flags |= 1;
    const int32_t windowed = g_dwD3D_Windowed;
    g_present.BackBufferCount = 1;
    g_present.Windowed = windowed;
    g_present.MultiSampleType = device->MultiSampleType;
    g_present.EnableAutoDepthStencil = DAT_00abc13c;
    g_present.SwapEffect = 1;
    g_present.hDeviceWindow = g_hWnd;
    g_present.AutoDepthStencilFormat = mode->DepthFormat;
    if (windowed != 0) {
        g_present.BackBufferWidth = g_clientRect[2] - g_clientRect[0];
        g_present.BackBufferHeight = g_clientRect[3] - g_clientRect[1];
        g_present.BackBufferFormat = g_desktopMode.Format;
        g_present.FullScreen_RefreshRateInHz = 0;
        g_present.FullScreen_PresentationInterval = 0;
    } else {
        g_present.BackBufferWidth = mode->Width;
        g_present.BackBufferHeight = mode->Height;
        g_present.BackBufferFormat = mode->Format;
        g_present.FullScreen_RefreshRateInHz = 0;
        uint32_t interval;
        switch (DAT_00a662d8) {
        case 0: interval = 0x80000000u; break;
        case 1: interval = 1; break;
        case 2: interval = 2; break;
        case 3: interval = 4; break;
        case 4: interval = 8; break;
        default: interval = 0; break;
        }
        g_present.FullScreen_PresentationInterval = interval;
    }

    uint32_t behavior = mode->Behavior;
    if ((behavior & 0x40) != 0 && (device->Caps.DevCaps & 0x100000) != 0) {
        behavior |= 0x10;
        Log(GP4_ARRAY(const char, 0x0066c244));
    }
    if ((behavior & 4) != 0) Log(GP4_ARRAY(const char, 0x0066c230));

    DAT_00ae6694 = behavior;
    DAT_00ae6684 = device->DeviceType;
    hr = g_pD3D->CreateDevice(g_currentAdapter, device->DeviceType, g_hWnd, behavior, &g_present, &g_pD3DDevice);
    if (hr < 0) return Result(hr, nullptr);

    if (g_dwD3D_MultiSampleCount != 0) {
        g_pD3DDevice->SetRenderState(0xa1, 1);
        Log(GP4_ARRAY(const char, 0x0066c21c));
    }
    if (device->DeviceType == 1 && (mode->Behavior & 0x40) != 0) {
        g_pD3DDevice->SetRenderState(0x99, 0);
    } else {
        g_pD3DDevice->SetRenderState(0x99, 1);
    }
    g_pD3DDevice->GetDeviceCaps(&DAT_00ae6540);

    GP4_IAT(lstrcpyA_t, 0x005f023c)(g_deviceText, GP4_ARRAY(const char, 0x009fb2d4));
    const lstrcatA_t lstrcat_ = GP4_IAT(lstrcatA_t, 0x005f0240);
    if (device->DeviceType == 2) {
        lstrcat_(g_deviceText, GP4_ARRAY(const char, 0x0066c0c4));
    } else if (device->DeviceType == 1) {
        lstrcat_(g_deviceText, GP4_ARRAY(const char, 0x0066c0c8));
    } else if (device->DeviceType == 3) {
        lstrcat_(g_deviceText, GP4_ARRAY(const char, 0x0066c218));
    }
    if (device->DeviceType == 1) {
        if ((mode->Behavior & 0x40) != 0) {
            lstrcat_(g_deviceText, GP4_ARRAY(const char, 0x0066c20c));
        } else if ((mode->Behavior & 0x20) != 0) {
            lstrcat_(g_deviceText, GP4_ARRAY(const char, 0x0066c200));
        }
        lstrcat_(g_deviceText, GP4_ARRAY(const char, 0x0066c1fc));
        lstrcat_(g_deviceText, adapter->Identifier.Description);
    }
    Log(GP4_ARRAY(const char, 0x0066c1e4));
    Log(g_deviceText);
    Log(GP4_ARRAY(const char, 0x0063e31c));

    IDirect3DSurface8* backBuffer;
    g_pD3DDevice->GetBackBuffer(0, 0, &backBuffer);
    backBuffer->GetDesc(&DAT_00ae6518);
    backBuffer->Release();
    g_pD3DDevice->ShowCursor(0);
    if (DAT_00abc148 != 0 && g_dwD3D_Windowed == 0) {
        const uint32_t cursor = GP4_IAT(GetClassLongA_t, 0x005f02e0)(g_hWnd, -12);
        gp4::cdecl_<0x0050a360, int>(g_pD3DDevice, cursor);
        g_pD3DDevice->ShowCursor(1);
    }
    return Result(hr, nullptr);
}
GP4_IMPL(0x005053a0, D3D_Initialize3DEnvironment,
    "cdecl(u32{=0x280,0x320}, u32{=0x1e0,0x258}, u32{=0x16,0x17}, u32{=0,1}, u32{=1,2,3}) -> i32; "
    "gfields={0x00a6c100:ptr[4]:com=IDirect3D8, 0x00ae6710:u32{=0,1}, 0x00ae6738:u32{=0,1,2,4}, 0x00a6fe68:u32{=0,1}, "
    "0x009fa9f0:u32{=0,1}, 0x00a662d8:u32[0..5], 0x00abc13c:u32{=0,1}, 0x00abc148:u32{=0}, 0x00b1c7f0:u32{=0,0x1234}, "
    "0x00ae669c*4/4:i32[0..1024], 0x009fb2d4*4/1:u8{=0,0x41,0x42}, 0x009fb2d8:u8{=0}, "
    "0x00abc350:u32{=0,0x00434241,0x00584147}, 0x00ac06e4:u32{=0,0x00434241,0x00584147}, "
    "0x00abc580:u32[0..4], 0x00ac0914:u32[0..4], 0x00abc584:u32{=0,2,3,3,3}, 0x00ac0918:u32{=0,2,3,3,3}, "
    "0x00abc588*3/0xcac:u32{=1,1,2,3}, 0x00ac091c*3/0xcac:u32{=1,1,2,3}, "
    "0x00abc5a8*3/0xcac:u32{=0,0x100000,0x100010}, 0x00ac093c*3/0xcac:u32{=0,0x100000,0x100010}, "
    "0x00abc670*3/0xcac:u32[0..4], 0x00ac0a04*3/0xcac:u32[0..4], "
    "0x00abc678*3/0xcac:u32{=0,3,12,12,12}, 0x00ac0a0c*3/0xcac:u32{=0,3,12,12,12}, "
    "0x00abc67c*12/0x14:u32{=0x280,0x320}, 0x00abc680*12/0x14:u32{=0x1e0,0x258}, 0x00abc684*12/0x14:u32{=0x16,0x17}, "
    "0x00abc688*12/0x14:u32[70..80], 0x00abc68c*12/0x14:u32{=0x40,0x20,0x44,0x24,0x80}, "
    "0x00abd328*12/0x14:u32{=0x280,0x320}, 0x00abd32c*12/0x14:u32{=0x1e0,0x258}, 0x00abd330*12/0x14:u32{=0x16,0x17}, "
    "0x00abd334*12/0x14:u32[70..80], 0x00abd338*12/0x14:u32{=0x40,0x20,0x44,0x24,0x80}, "
    "0x00abdfd4*12/0x14:u32{=0x280,0x320}, 0x00abdfd8*12/0x14:u32{=0x1e0,0x258}, 0x00abdfdc*12/0x14:u32{=0x16,0x17}, "
    "0x00abdfe0*12/0x14:u32[70..80], 0x00abdfe4*12/0x14:u32{=0x40,0x20,0x44,0x24,0x80}, "
    "0x00ac0a10*12/0x14:u32{=0x280,0x320}, 0x00ac0a14*12/0x14:u32{=0x1e0,0x258}, 0x00ac0a18*12/0x14:u32{=0x16,0x17}, "
    "0x00ac0a1c*12/0x14:u32[70..80], 0x00ac0a20*12/0x14:u32{=0x40,0x20,0x44,0x24,0x80}, "
    "0x00ac16bc*12/0x14:u32{=0x280,0x320}, 0x00ac16c0*12/0x14:u32{=0x1e0,0x258}, 0x00ac16c4*12/0x14:u32{=0x16,0x17}, "
    "0x00ac16c8*12/0x14:u32[70..80], 0x00ac16cc*12/0x14:u32{=0x40,0x20,0x44,0x24,0x80}, "
    "0x00ac2368*12/0x14:u32{=0x280,0x320}, 0x00ac236c*12/0x14:u32{=0x1e0,0x258}, 0x00ac2370*12/0x14:u32{=0x16,0x17}, "
    "0x00ac2374*12/0x14:u32[70..80], 0x00ac2378*12/0x14:u32{=0x40,0x20,0x44,0x24,0x80}}; "
    "comfail=off:IDirect3DDevice8::GetBackBuffer")
