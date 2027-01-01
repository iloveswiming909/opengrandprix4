#include <gp4/gp4.h>
#include <gp4/d3d8.h>

extern "C" unsigned int __cdecl __readeflags(void);
extern "C" void __cdecl __writeeflags(unsigned int flags);
extern "C" void __cpuid(int info[4], int leaf);

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);
typedef void(__stdcall* GlobalMemoryStatus_t)(void* status);
typedef int(__stdcall* CoInitializeEx_t)(void* reserved, uint32_t flags);
typedef int(__stdcall* GetWindowRect_t)(void* window, int32_t* rect);
typedef int(__stdcall* MoveWindow_t)(void* window, int x, int y, int width, int height, int repaint);

#define g_dwD3D_UseHwTnL GP4_GLOBAL(uint32_t, 0x0066b9ac)
#define g_bGfxCfg_FileLoadedOk GP4_GLOBAL(uint8_t, 0x0066d0d8)
#define g_anD3D_BackBufferFormatTryList GP4_ARRAY(uint32_t, 0x0066d0f8)
#define DAT_0066d108 GP4_GLOBAL(uint32_t, 0x0066d108)
#define g_bCmdLine_DPlayEnabled GP4_GLOBAL(uint8_t, 0x0081d428)
#define g_bCmdLine_DInputEnabled GP4_GLOBAL(uint8_t, 0x0081d429)
#define g_dwCpu_HasMMX GP4_GLOBAL(uint32_t, 0x00a64f30)
#define g_nGfxCfg_ResX GP4_GLOBAL(int32_t, 0x00a662bc)
#define g_nGfxCfg_ResY GP4_GLOBAL(int32_t, 0x00a662c0)
#define g_nGfxCfg_Enable32Bit GP4_GLOBAL(uint32_t, 0x00a662c4)
#define g_pD3D GP4_GLOBAL(IDirect3D8*, 0x00a6c100)
#define g_dwD3D_Windowed GP4_GLOBAL(uint32_t, 0x00a6fe68)

static __forceinline void SetBackBufferFormats(bool prefer32Bit) {
    if (prefer32Bit) {
        g_anD3D_BackBufferFormatTryList[0] = 0x16;
        g_anD3D_BackBufferFormatTryList[1] = 0x14;
        g_anD3D_BackBufferFormatTryList[2] = 0x17;
        g_anD3D_BackBufferFormatTryList[3] = 0x18;
    } else {
        g_anD3D_BackBufferFormatTryList[0] = 0x17;
        g_anD3D_BackBufferFormatTryList[1] = 0x18;
        g_anD3D_BackBufferFormatTryList[2] = 0x16;
        g_anD3D_BackBufferFormatTryList[3] = 0x14;
    }
}

// Start-up of the game's Windows side: applies the graphics options, lower-cases and parses the command line,
// starts the timer, detects MMX, creates Direct3D, picks a default resolution when no configuration file was
// loaded, then initialises the display and the input devices. Returns 1 on success.
// The original keeps the 32-bit display choice in the low byte of its command line argument's stack slot.
static __declspec(noinline) int32_t Win95_StartupBody(int32_t instance, int32_t commandLine, uint8_t* choiceSlot) {
    char message[0x80];
    int32_t rect[4];
    int32_t resX = g_nGfxCfg_ResX;
    int32_t resY = g_nGfxCfg_ResY;

    GP4_GLOBAL(uint32_t, 0x00ae6738) = GP4_GLOBAL(uint32_t, 0x00a662d0);
    g_dwD3D_Windowed = GP4_GLOBAL(uint32_t, 0x00a662cc) != 0;
    GP4_GLOBAL(uint8_t, 0x007ad869) = 0xff;
    DAT_0066d108 = 0;
    SetBackBufferFormats(g_nGfxCfg_Enable32Bit != 0);

    const char* source = (const char*)commandLine;
    if (source != 0) {
        uint8_t* destination = GP4_ARRAY(uint8_t, 0x0081d390);
        int remaining = 0x80;
        uint8_t character;
        do {
            character = *source++;
            if (character == 0) {
                break;
            }
            gp4::Regs regs = {};
            regs.eax = character;
            gp4::call_regs(0x0054d755, regs);
            *destination++ = (uint8_t)regs.eax;
        } while (--remaining != 0);
        *destination = 0;
    }

    if (gp4::cdecl_<0x0052b15c, int>() == 0) {
        return 0;
    }
    if (gp4::cdecl_<0x0050a0c0, int>() == 0) {
        return 0;
    }

    if (g_bCmdLine_DPlayEnabled != 0) {
        if (GP4_IAT(CoInitializeEx_t, 0x005f0400)(0, 0) == 0) {
            gp4::cdecl_<0x00506ad0, int>();
            gp4::cdecl_<0x005074e0, int>();
        }
    }

    uint32_t mmx = 0;
    const uint32_t oldFlags = __readeflags();
    __writeeflags(oldFlags ^ 0x200000);
    if (__readeflags() != oldFlags) {
        int cpuInfo[4];
        __cpuid(cpuInfo, 1);
        mmx = (cpuInfo[3] & 0x800000) != 0;
    }
    g_dwCpu_HasMMX = mmx;

    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(g_dwCpu_HasMMX != 0 ? GP4_ARRAY(const char, 0x0066d39c)
                                                                 : GP4_ARRAY(const char, 0x0066d388));
    GP4_IAT(GlobalMemoryStatus_t, 0x005f0200)(GP4_ARRAY(uint8_t, 0x00b1c890));
    if (gp4::cdecl_<0x00505350, int>(instance) < 0) {
        return 0;
    }

    gp4::cdecl_<0x004497d0, int>(g_pD3D);
    g_dwD3D_UseHwTnL = GP4_GLOBAL(uint32_t, 0x009fa948) & GP4_GLOBAL(uint32_t, 0x00a662c8);
    const int result = gp4::cdecl_<0x00504da0, int>();
    if (result < 0) {
        if (g_pD3D != 0) {
            g_pD3D->Release();
            g_pD3D = 0;
        }
        gp4::cdecl_<0x005059b0, int>(result, 1);
        return 0;
    }

    GP4_GLOBAL(uint8_t, 0x00a70a05) = 1;
    if (GP4_GLOBAL(uint32_t, 0x00a662b8) == 0) {
        gp4::cdecl_<0x00477cf0, int>();
        gp4::cdecl_<0x00478120, int>();
        gp4::cdecl_<0x004b2cc0, int>(0, 0, 0);
    }
    gp4::cdecl_<0x005db088, int>(message, GP4_ARRAY(const char, 0x0066d36c), resX, resY);
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(message);

    if (g_bGfxCfg_FileLoadedOk == 0) {
        int32_t width;
        int32_t height;
        uint8_t use32Bit = 1;
        *choiceSlot = use32Bit;
        switch (GP4_GLOBAL(uint32_t, 0x00a4a2ac)) {
        case 0:
            width = 640;
            height = 480;
            break;
        case 2:
            width = 1024;
            height = 768;
            break;
        case 3:
            width = 1280;
            height = 1024;
            break;
        case 4:
            width = 1600;
            height = 1200;
            break;
        case 5:
            use32Bit = 0;
            width = 640;
            height = 480;
            *choiceSlot = use32Bit;
            break;
        case 6:
            use32Bit = 0;
            *choiceSlot = use32Bit;
        default:
            width = 800;
            height = 600;
            break;
        }

        if (g_dwD3D_Windowed != 0) {
            GP4_IAT(GetWindowRect_t, 0x005f02d8)(GP4_GLOBAL(void*, 0x00b1c7f0), rect);
            GP4_IAT(MoveWindow_t, 0x005f02d4)(GP4_GLOBAL(void*, 0x00b1c7f0), rect[0], rect[1],
                                              rect[2] - rect[0] - resX + width,
                                              rect[3] - rect[1] - resY + height, 1);
        }
        resX = width;
        resY = height;
        g_nGfxCfg_ResX = width;
        g_nGfxCfg_ResY = height;
        g_nGfxCfg_Enable32Bit = *choiceSlot;
        gp4::cdecl_<0x004b2cc0, int>(0, 0, 0);
        DAT_0066d108 = 0;
        SetBackBufferFormats(use32Bit != 0);
    }

    gp4::cdecl_<0x005db088, int>(message, GP4_ARRAY(const char, 0x0066d34c), resX, resY);
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(message);
    if (gp4::cdecl_<0x00508ea0, uint8_t>(resX, resY) == 0) {
        return 0;
    }
    gp4::cdecl_<0x0054cd93, int>();
    if (g_bCmdLine_DInputEnabled != 0) {
        gp4::cdecl_<0x00505dc0, int>();
        return 1;
    }
    gp4::cdecl_<0x00507990, int>();
    return 1;
}
// FUNCTION: GP4 0x00508a90
void __cdecl Win95_Startup(gp4::Regs* r) {
    uint32_t slot = GP4_REGS_ARG(1, uint32_t);
    r->eax = static_cast<uint32_t>(Win95_StartupBody(GP4_REGS_ARG(0, int32_t), GP4_REGS_ARG(1, int32_t),
                                                     reinterpret_cast<uint8_t*>(&slot)));
    GP4_WRITE_REGS_ARG(1, uint32_t, slot);
}
GP4_IMPL(0x00508a90, Win95_Startup, "regs(arg0:i32, arg1:i32{=0xb1c8da}) -> (eax); globals=fuzz:i32; gfields={0x0066d0d8:u8{=0,1}, 0x0081d428:u8{=0,1}, 0x0081d429:u8{=0,1}, 0x00a4a2ac:u32[0..7], 0x00a662b8:u32{=0,1}, 0x00a662c4:u32{=0,1}, 0x00a662cc:u32{=0,1}, 0x00a6c100:ptr[4]:com=IDirect3D8}; model=0x52b15c+0x50a0c0+0x506ad0+0x5074e0+0x505350+0x4497d0+0x504da0+0x5059b0+0x477cf0+0x478120+0x4b2cc0+0x508ea0+0x54cd93+0x505dc0+0x507990")
