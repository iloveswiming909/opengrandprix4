#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#define g_pD3D GP4_GLOBAL(void*, 0x00a6c100)
#define g_dwD3D_UseHwTnL GP4_GLOBAL(uint32_t, 0x0066b9ac)
#define g_anD3D_BackBufferFormatTryList GP4_ARRAY(uint32_t, 0x0066d0f8)   // ends with 0
#define DAT_0065f065 GP4_GLOBAL(uint8_t, 0x0065f065)   // 0 for a 555 back buffer
#define DAT_00a662d4 GP4_GLOBAL(uint8_t, 0x00a662d4)
#define DAT_00a70a05 GP4_GLOBAL(uint8_t, 0x00a70a05)   // 1 for a 24 or 32 bit back buffer
#define DAT_00ae6628 GP4_GLOBAL(uint32_t, 0x00ae6628)  // back buffer format of the present parameters

// Tries the back buffer formats in order; returns the index of the first one that works, or of the final 0.
static __forceinline int TryFormats(uint32_t width, uint32_t height, uint32_t useHwTnl, uint32_t deviceType) {
    int i = 0;
    while (g_anD3D_BackBufferFormatTryList[i] != 0) {
        if (gp4::cdecl_<0x005053a0, int>(width, height, g_anD3D_BackBufferFormatTryList[i], useHwTnl, deviceType) >= 0)
            break;
        i++;
    }
    return i;
}

// The height is passed by reference: the original writes the fallback height into its caller's argument slot.
static __declspec(noinline) int InitEnvironment(uint32_t width, uint32_t* height) {
    const uint32_t useHwTnl = g_dwD3D_UseHwTnL;
    int i = 0;
    if (DAT_00a662d4 == 0) {
        i = TryFormats(width, *height, useHwTnl, 1);
        if (g_anD3D_BackBufferFormatTryList[i] == 0) {
            width = 640;
            *height = 480;
            i = TryFormats(640, 480, useHwTnl, 1);
        }
    }
    if (g_anD3D_BackBufferFormatTryList[i] == 0) {
        width = 640;
        *height = 480;
        i = TryFormats(640, 480, useHwTnl, 2);
    }
    if (g_anD3D_BackBufferFormatTryList[i] == 0) {
        gp4::cdecl_<0x005058f0, void>();
        gp4::cdecl_<0x005052e0, int>();
        gp4::cdecl_<0x005059b0, int>(0, 1);
        return 0;
    }

    gp4::cdecl_<0x0044a000, void>(g_pD3D, g_anD3D_BackBufferFormatTryList[i]);
    gp4::cdecl_<0x00478950, int>();
    const uint32_t format = g_anD3D_BackBufferFormatTryList[i];
    DAT_0065f065 = 1;
    if (format == 0x18) DAT_0065f065 = 0;

    const OutputDebugStringA_t log = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    const uint32_t backBuffer = DAT_00ae6628;
    DAT_00a70a05 = 0;
    if (backBuffer == 0x14 || backBuffer == 0x15 || backBuffer == 0x16) {
        DAT_00a70a05 = 1;
        log(GP4_ARRAY(const char, 0x0066d410));
    } else if (backBuffer == 0x17) {
        DAT_0065f065 = 1;
        log(GP4_ARRAY(const char, 0x0066d464));
    } else if (backBuffer == 0x18) {
        DAT_0065f065 = 0;
        log(GP4_ARRAY(const char, 0x0066d438));
    }
    if (gp4::cdecl_<0x004a60c0, int>() < 0) {
        log(GP4_ARRAY(const char, 0x0066d3dc));
        gp4::cdecl_<0x005058f0, void>();
        gp4::cdecl_<0x005052e0, int>();
        return 0;
    }
    log(GP4_ARRAY(const char, 0x0066d3ac));
    gp4::cdecl_<0x00505be0, int>(width, *height, DAT_00ae6628);
    gp4::cdecl_<0x00505b60, int>();
    return 1;
}

// Creates the Direct3D environment: the hardware device at the wanted size, then at 640x480, then the reference
// device at 640x480, each with every back buffer format of the list. Records what the card can do and what kind of
// back buffer it got. Returns 1, or 0 after an error message when no device could be created.
// Name: provisional, from the earlier names table.
// FUNCTION: GP4 0x00508ea0
int32_t __cdecl win95_InitD3DEnvironment(uint32_t width, uint32_t height) {
    return InitEnvironment(width, &height);
}
GP4_IMPL(0x00508ea0, win95_InitD3DEnvironment,
    "cdecl(u32{=0x280,0x320}, u32{=0x1e0,0x258}) -> i32; "
    "gfields={0x0066d0f8:u32{=0x14,0x15,0x16,0x17,0x18,0x18,0}, 0x0066d0fc:u32{=0x16,0x17,0x18,0}, 0x0066d100:u32{=0}, "
    "0x0066b9ac:u32{=0,1}, 0x00a662d4:u8{=0,0,0,1}, 0x00ae6618:u32{=0x0066c7d4}, 0x00a6e204:ptr[4]:com=IDirect3DSurface8, 0x00ae6628:u32{=0x14,0x15,0x16,0x17,0x18,0}, 0x00a6c0fc:ptr[4]:com=IDirect3DDevice8, "
    "0x00a6c100:ptr[4]:com=IDirect3D8, 0x00ae6710:u32{=0}, 0x00ae6738:u32{=0,1}, 0x00a6fe68:u32{=0,1}, "
    "0x009fa9f0:u32{=0,1}, 0x00a662d8:u32[0..5], 0x00abc13c:u32{=0,1}, 0x00abc148:u32{=0}, 0x00b1c7f0:u32{=0,0x1234}, "
    "0x00ae669c*4/4:i32[0..1024], 0x009fb2d4*4/1:u8{=0,0x41,0x42}, 0x009fb2d8:u8{=0}, "
    "0x00abc350:u32{=0,0x00434241,0x00584147}, 0x00abc580:u32{=0,1}, 0x00abc584:u32{=0,1,2,2}, "
    "0x00abc588:u32{=1,1,1,2}, 0x00abd234:u32{=2,2,1}, 0x00abc5a8*2/0xcac:u32{=0,0x100000}, "
    "0x00abc670*2/0xcac:u32[0..4], 0x00abc678*2/0xcac:u32{=0,12,12,12}, "
    "0x00abc67c*12/0x14:u32{=0x280,0x280,0x320}, 0x00abc680*12/0x14:u32{=0x1e0,0x1e0,0x258}, "
    "0x00abc684*12/0x14:u32{=0x14,0x15,0x16,0x17,0x18}, 0x00abc688*12/0x14:u32[70..80], "
    "0x00abc68c*12/0x14:u32{=0x40,0x20,0x44,0x80}, "
    "0x00abd328*12/0x14:u32{=0x280,0x280,0x320}, 0x00abd32c*12/0x14:u32{=0x1e0,0x1e0,0x258}, "
    "0x00abd330*12/0x14:u32{=0x14,0x15,0x16,0x17,0x18}, 0x00abd334*12/0x14:u32[70..80], "
    "0x00abd338*12/0x14:u32{=0x40,0x20,0x44,0x80}, "
    "0x00ae673c:u32[0..4], 0x0066bac0*5/0x200:u8[0x41..0x5a], 0x0066bac1*5/0x200:u8[0x20..0x7a], "
    "0x0066bac2*5/0x200:u8[0x30..0x39], 0x0066bac3*5/0x200:u8{=0,0x20,0x41}, 0x0066bac4*5/0x200:u8{=0}, "
    "0x008339ae:u8{=0,1,2}, 0x00a662c8:i32, 0x00a66328*11/4:i32, 0x00a66390:i32, 0x00a663bc:i32, 0x00a66468:i32, "
    "0x00a66474:i32, 0x00a664b4:i32, 0x00a664e0:i32, 0x00a66564:i32, 0x00a665b0:i32, 0x00a66660:i32}; "
    "comfail=off:IDirect3DDevice8::GetBackBuffer")
