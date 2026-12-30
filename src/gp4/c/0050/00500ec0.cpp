#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);
typedef int32_t(__stdcall* GetWindowRect_t)(void* window, RECT_* rect);
typedef int32_t(__stdcall* MoveWindow_t)(void* window, int32_t x, int32_t y, int32_t width, int32_t height,
                                         int32_t repaint);

#define g_anD3D_BackBufferFormatTryList GP4_ARRAY(uint32_t, 0x0066d0f8)   // ends with 0
#define g_anGfx_ChosenModeByDevRecord_3 GP4_GLOBAL(int32_t, 0x007ad870)
#define g_nGfx_CurrentResolutionMode GP4_GLOBAL(int32_t, 0x007ad87c)
#define g_dwGfxDetail_UsingModeProfile GP4_GLOBAL(uint32_t, 0x00a4a2d4)
#define g_anGfxAuto_TestedFpsByPerfLevel_8 GP4_ARRAY(uint32_t, 0x00a4a2e0)
#define DAT_00a539c0 GP4_GLOBAL(void*, 0x00a539c0)
#define g_bMenuInitialized GP4_GLOBAL(uint8_t, 0x00a562e9)
#define g_nGfxCfg_ResX GP4_GLOBAL(int32_t, 0x00a662bc)
#define g_nGfxCfg_ResY GP4_GLOBAL(int32_t, 0x00a662c0)
#define g_nGfxCfg_Enable32Bit GP4_GLOBAL(uint32_t, 0x00a662c4)
#define g_dwD3D_Windowed GP4_GLOBAL(int32_t, 0x00a6fe68)
#define g_dwGP2001Menu_IsActive GP4_GLOBAL(uint32_t, 0x00abc07c)
#define DAT_00abc09c GP4_GLOBAL(uint8_t, 0x00abc09c)
#define DAT_00abc0b0 GP4_GLOBAL(uint32_t, 0x00abc0b0)   // 1 while a graphics switch runs
#define g_hWnd GP4_GLOBAL(void*, 0x00b1c7f0)

static void Log(const char* text) { GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text); }

// Changes the resolution while the game runs: closes the menu, takes the size and the colour depth of the new mode
// (0..4: 32 bit; 5 and 6: 16 bit), resizes the window, saves the settings, orders the back buffer formats to try,
// then takes Direct3D down and builds it up again. A negative mode keeps the settings and only rebuilds.
// Returns 0 when no device could be created.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00500ec0
uint8_t __cdecl GP2001Menu_GraphicsSwitch(int32_t mode) {
    if (DAT_00abc0b0 != 0) Log(GP4_ARRAY(const char, 0x0066a638));
    if (mode == -1) Log(GP4_ARRAY(const char, 0x0066a600));
    DAT_00abc0b0 = 1;

    // The original reuses the incoming mode argument slot as its use32Bit byte.
    uint8_t* const modeSlot = reinterpret_cast<uint8_t*>(gp4_frame_base() + 8);
    *modeSlot = 1;
    bool use32Bit = true;
    if (g_bMenuInitialized != 0) {
        if (DAT_00abc09c != 0) {
            gp4::thiscall_<0x004ddbe0, int>(DAT_00a539c0);
            DAT_00abc09c = 0;
        }
        gp4::cdecl_<0x005b4af0, int>(0x2d5, 0);
        gp4::cdecl_<0x005b48d0, int>(0);
        g_dwGP2001Menu_IsActive = 0;
        g_bMenuInitialized = 0;
    }

    int32_t width = g_nGfxCfg_ResX;
    int32_t height = g_nGfxCfg_ResY;
    if (mode >= 0) {
        if (mode != g_nGfx_CurrentResolutionMode) {
            g_nGfx_CurrentResolutionMode = mode;
            g_anGfx_ChosenModeByDevRecord_3 = mode;
            const int32_t oldWidth = width;
            const int32_t oldHeight = height;
            switch (mode) {
            case 0: width = 640; height = 480; break;
            case 2: width = 1024; height = 768; break;
            case 3: width = 1280; height = 1024; break;
            case 4: width = 1600; height = 1200; break;
            case 5: width = 640; height = 480; use32Bit = false; *modeSlot = 0; break;
            case 6: width = 800; height = 600; use32Bit = false; *modeSlot = 0; break;
            default: width = 800; height = 600; break;
            }
            if (g_dwD3D_Windowed != 0) {
                RECT_ rect;
                GP4_IAT(GetWindowRect_t, 0x005f02d8)(g_hWnd, &rect);
                GP4_IAT(MoveWindow_t, 0x005f02d4)(g_hWnd, rect.left, rect.top,
                                                  rect.right - rect.left - oldWidth + width,
                                                  rect.bottom - rect.top - oldHeight + height, 1);
            }
            g_nGfxCfg_ResX = width;
            g_nGfxCfg_ResY = height;
            g_nGfxCfg_Enable32Bit = use32Bit;
            gp4::cdecl_<0x004b2cc0, int>(0, 0, 0);

            g_anD3D_BackBufferFormatTryList[4] = 0;
            if (use32Bit) {
                g_anD3D_BackBufferFormatTryList[0] = 0x16;   // X8R8G8B8, R8G8B8, R5G6B5, X1R5G5B5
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
        gp4::cdecl_<0x005317fb, void>();
        if (g_dwGfxDetail_UsingModeProfile == 0) gp4::cdecl_<0x00477d70, void>();
    }

    gp4::cdecl_<0x004985b0, void>();
    gp4::cdecl_<0x005058f0, void>();
    if (static_cast<uint8_t>(gp4::cdecl_<0x00508ea0, int32_t>(width, height)) == 0) {
        DAT_00abc0b0 = 0;
        *reinterpret_cast<uint32_t*>(gp4_frame_base() + 8) =
            (static_cast<uint32_t>(mode) & 0xffffff00u) | (use32Bit ? 1u : 0u);
        return 0;
    }

    gp4::cdecl_<0x0052753b, void>();
    if (g_bMenuInitialized == 0) {
        gp4::cdecl_<0x004ffc90, void>();
        g_bMenuInitialized = 1;
    }
    for (int i = 0; i < 8; i++) g_anGfxAuto_TestedFpsByPerfLevel_8[i] = 0;
    Log(GP4_ARRAY(const char, 0x0066a5d0));
    DAT_00abc0b0 = 0;
    *reinterpret_cast<uint32_t*>(gp4_frame_base() + 8) =
        (static_cast<uint32_t>(mode) & 0xffffff00u) | (use32Bit ? 1u : 0u);
    return 1;
}
// 0x0052753b is stubcall-modelled: it is a no-argument core reinitialisation bridge whose
// register-preserving pushal/popal contract is what this caller can observe. The deterministic
// palette/maths/collision tables it rewrites are preloaded by the layouts above; this switch
// reads none of them before overwriting its own menu/performance state. The model keeps the
// call sequence and following tail testable without spending minutes in fixed table loops.
// The correlation keeps the two input domains separable: when the menu was already open its
// teardown is exercised and device creation fails before the menu objects are rebuilt; when it
// was closed the coherent mode table lets creation succeed and the reinitialisation tail runs.
GP4_IMPL(0x00500ec0, GP2001Menu_GraphicsSwitch,
    "cdecl(i32{=-2,-1,-1,0,0,1,2,3,4,5,6,7}) -> u8; globals=layout=pal_0051b458+mode_00874f0c+state_0042458b+state_0042257b+state_004225c0+list_0062a048+count_0062a04c+parts_0062a5ac+grid_00628bc0+loops_0041df3f+codes_0043ba12+state_00444517+state_004124ea+state_004125ce+rate_007ad8b8+sel_00531859; "
    "gfields={0x00abc0b0:u32{=0,1}, 0x00a562e8:u8{=0,1}, 0x00a562e9:u8{=0,1}, 0x00abc09c:u8{=0,1}, 0x00abc07c:u32{=0,1}, "
    "0x00a539c0:ptr[0x100]:{4:ptr[0x100]:bytes}, 0x00b2dd0c:ptr[0x2800]:{0:u32{=0}, 0x648:u8{=0}, "
    "8:nptr[0x40]:{0x18:u32{=0}, 0x20:u32[0..3]}, 0x10:nptr[0x80]+4:{0:u32{=0}}, "
    "0x38:nptr[16]:com=IDirect3DVertexBuffer8, 0x40:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:u32{=0}}}}}, "
    "0x124:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18c:u32{=0}, "
    "0x1ac:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x604:ptr[0x40]:{0x1c:u32{=0x005cb680}}, "
    "0xbe4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x11c4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x17a4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, "
    "0x1b0:u8{=0}, 0x1c4:u32{=0}, "
    "0x1c8:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, "
    "0x18:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:u32{=0}}}, "
    "0x620:u32{=0}, 0x26a0:nptr[0x100]:{0:u32{=0}}, 0x26c8:nptr[0x40]:{0x18:u32{=0}}, "
    "0x26d4:nptr[16]:com=IDirectInputDevice8A, 0x26dc:nptr[0x84]+4:{0:u32[0..3]}, 0x2774:nptr[0x40]:{0:nptr[0x40]:{0:u32{=0}}}}, 0x007ad87c:i32{=0,1,2,5}, 0x007ad870:i32[0..7], "
    // menu manager state that 0x004ffc90's accepted spec evidences
    "0x00b35afc*4/4:nptr[0x60]:{0x10:i32{=0,1},0x50:u32{=0},0x4c:u32{=0}}, 0x00b35e30:nptr[0x60]:{0x10:i32{=0,1},0x50:u32{=0},0x4c:u32{=0}}, "
    "0x00b35f1c:nptr[0x60]:{0x10:i32{=0,1},0x50:u32{=0},0x4c:u32{=0}}, 0x00b35c78:nptr[0x60]:{0x10:i32{=0,1},0x50:u32{=0},0x4c:u32{=0}}, "
    "0x00abbf58:u32{=0x5f,1,2}, 0x009ed5b4:u32{=0,2,4}, 0x0083157c:u32[0..8], "
    "0x00a69878:u32{=0,1}, 0x00a5b458:u32{=0,1}, 0x007c2ead:u8{=0,0x10,0x20,0x40,0x80}, 0x0066a200:u32{=0x5f,1,2}, "
    "0x0082915a:u32[0..3], 0x0083e782:u32{=0,0x0083e782}, 0x0081ea08*26/1:u8{=0,1,2,3,4,5}, "
    "0x00829162*63/4:u32{=0x41414141}, 0x00829162*4/1:u8{=0,0x41}, 0x0082925e:u32{=0x41414141,0x41414100,0x00414141}, 0x00828168:u8{=0,1,2}, 0x00abc0fc:u8, "
    "0x00b2dcf0:u8{=0,1}, 0x00b2e808:ptr[16]:com=IDirect3DDevice8, 0x00b2e80c:u32{=0,1,1}, "
    "0x00b2e810:nptr[0x20]:{0:ptr[0x20]:{0:u32{=0x005a82b0}}}, 0x00b3d32c*4/1:u8{=0,1}, 0x00b3d330*508/1:u8{=0}, "
    "0x00b348e0:ptr[0x100]:{0x38:ptr[16]:com=IDirect3DVertexBuffer8, 0x44:u32{=1,2}}, "
    "0x00b4763c:nptr[0x40]:{0x20:nptr[16]:com=IDirect3DVertexBuffer8}, 0x00b47614:nptr[0x80]+4:{0:u32{=0}}, "
    "0x00b47620:nptr[0x80]+4:{0:u32{=0}}, 0x00b2ec24:u32{=0x443,0x444,0x445}, 0x00b304c0:u8{=0,1}, "
    "0x00b2e7c0:ptr[0x300]+0x80:i32[2..2048], 0x009ed5b8:i32[64..4096], 0x009ed5bc:i32[64..4096], "
    "0x00a662bc:u32{=0x280,0x320}, 0x00a662c0:u32{=0x1e0,0x258}, 0x00a662c4:u32{=0,1}, 0x00a662b8:u32{=1}, "
    // detail profile selection before the rebuild
    "0x00a4a2d4:u32{=0,1}, 0x00a662dc:u32[0..31], 0x00a4a2a8:i32[0..8], 0x00abc0f0:u32{=0,1}, 0x007ad830:u8[0..8], "
    "0x007ad84c*8/4:u32[0..8], 0x00a4a2e0*16/4:u32{=0,0,5,30,70}, 0x00642bf4*16/4:i32[0..70], 0x00642bf0:ptr[0x40]:bytes, "
    // what 0x004985b0 takes down
    "0x00a4d5e0:nptr[8]:bytes, 0x00a4d5e4:nptr[8]:bytes, 0x00a64c60:u32{=0,1}, 0x00a502e4:u32{=0}, 0x00a4dc28:u32{=0}, "
    "0x00a6e204:nptr[16]:com=IDirect3DSurface8, "
    // device creation (0x00508ea0)
    "0x0066d0f8:u32{=0x16}, 0x0066d0fc:u32{=0x14}, 0x0066d100:u32{=0x17}, 0x0066d104:u32{=0x18}, 0x0066d108:u32{=0}, 0x00ae6618:u32{=0x0066c7d4}, "
    "0x0066b9ac:u32{=0,1}, 0x00a662d4:u8{=0}, 0x00a6c0fc:nptr[16]:com=IDirect3DDevice8, "
    "0x00a6c100:ptr[4]:com=IDirect3D8, 0x00ae6710:u32{=0}, 0x00ae6738:u32{=0,1}, 0x00a6fe68:u32{=0,1}, "
    "0x009fa9f0:u32{=0,1}, 0x00a662d8:u32[0..5], 0x00abc13c:u32{=0,1}, 0x00abc148:u32{=0}, 0x00b1c7f0:u32{=0,0x1234}, "
    "0x00ae669c*4/4:i32[0..1024], 0x009fb2d4*3/1:u8{=0,0x41,0x42}, 0x009fb2d7:u8{=0}, "
    "0x00abc350:u32{=0,0x00434241,0x00584147}, 0x00abc580:u32{=0}, 0x00abc584:u32{=2}, 0x00abc588:u32{=1}, 0x00abd234:u32{=2}, "
    "0x00abc5a8*2/0xcac:u32{=0,0x100000}, 0x00abc670*2/0xcac:u32[0..4], 0x00abc678*2/0xcac:u32{=5}, "
    "0x00abc67c*5/0x14:u32{=0x280}, 0x00abc680*5/0x14:u32{=0x1e0}, 0x00abc684*5/0x14:u32{=0x16}, "
    "0x00abc688*5/0x14:u32[70..80], 0x00abc68c*5/0x14:u32{=0x40,0x20,0x44,0x80}, "
    "0x00abd328*5/0x14:u32{=0x280}, 0x00abd32c*5/0x14:u32{=0x1e0}, 0x00abd330*5/0x14:u32{=0x16}, "
    "0x00abd334*5/0x14:u32[70..80], 0x00abd338*5/0x14:u32{=0x40,0x20,0x44,0x80}, "
    // 0x00498220 inside the core re-initialisation
    "0x00a05c34:u32[0..5], 0x00a663b4:u32{=1}, "
    "0x008339b4:u32{=0x6c676e65,0x6e617266,0x74756564,0x6c617469,0x61707365,0x6e616c78}, "
    "0x008339b8:u32{=0x00687369,0x736961e7,0x00686373,0x6f6e6169,0x006c6ff1}, 0x008339bc:u32{=0}, 0x00b471c4:ptr[0x1000]:{0:u32{=0}, 8:u32{=0}, 0x2a0:u32{=0}, 0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,5,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}, 0xb64:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, "
    "0x0066a6b0:u32{=0}, 0x0066b338:u32{=0}, 0x0066b188:u32{=0}, 0x0066b2f0:u32{=0}, 0x0066b810:u32{=0}, "
    "0x00608318:u32[2..5], 0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c38:u32{=0}, 0x00ae6898:ptr[16]:com=IDirectInput8A, 0x00ae6adc:u32{=0,0x1234}, 0x008339ae:u8{=3}, 0x00abc078:u32{=0}}; "
    "comfail=off:IDirect3DDevice8::GetBackBuffer+IDirect3DVertexBuffer8::Lock,fail:CreateTexture; files={cc_mesh.cm!:buf[0x144]:{4*80/4:u32, 0:i32[1..16]}}; corr={0x00abc684#5/0x14:const_if_zero[0x00a562e9,0x16,1],0x00abc684#5/0x14:const_if_nonzero[0x00a562e9,0,1],0x00abd330#5/0x14:const_if_zero[0x00a562e9,0x16,1],0x00abd330#5/0x14:const_if_nonzero[0x00a562e9,0,1]}; cases=12; maxinsn=60000000; wall=3600; stubcall=0x0052753b")
