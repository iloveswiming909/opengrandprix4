#include <gp4/gp4.h>

typedef int32_t(__stdcall* Present_t)(void*, const void*, const void*, void*, const void*);
typedef uint32_t(__stdcall* Release_t)(void*);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

enum { kRelease = 2, kPresent = 0x3c / 4, kPathSize = 64, kA8R8G8B8 = 0x16, kWhite = -1 };
#define g_nStep GP4_GLOBAL(uint32_t, 0x00a60718)
#define g_nSteps GP4_GLOBAL(uint32_t, 0x0064ae60)
#define g_nBackground GP4_GLOBAL(int32_t, 0x0064ad04)
#define g_pBar GP4_GLOBAL(void*, 0x00a64c5c)
#define g_dwBarColour GP4_GLOBAL(uint32_t, 0x00a6479c)
#define trackIndex GP4_GLOBAL(int32_t, 0x007ad894)
#define g_pD3DDevice GP4_GLOBAL(void*, 0x00a6c0fc)
#define g_pD3DEngine GP4_GLOBAL(void*, 0x00a4dc28)

struct Viewport {  // D3DVIEWPORT8
    uint32_t x, y, width, height;
    float minZ, maxZ;
};

static void LoadPicture(const char* path, void** texture)
{
    const char* const file = gp4::stdcall_<0x0046b070, const char*>(path);
    gp4::cdecl_<0x00464bb0, void>(g_pD3DDevice, file, -1, -1, 1, 0, static_cast<int>(kA8R8G8B8), 1, 4, 4, 0, 0, 0, texture);
}

static void DrawBackground(void* texture)
{
    gp4::thiscall_<0x0044d5e0, void>(g_pD3DEngine, texture, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, static_cast<int>(kWhite), 0);
}

static void Present()
{
    void* const device = g_pD3DDevice;
    reinterpret_cast<Present_t>((*reinterpret_cast<void***>(device))[kPresent])(device, 0, 0, 0, 0);
}

// Draws the loading screen: the first call the picture of the track, in both buffers, later calls the bar.
// FUNCTION: GP4 0x004aa2c0
int __cdecl D3D_DrawLoadProgress()
{
    gp4::cdecl_<0x005086b0, void>();  // Win_PumpPendingMessages
    const uint32_t step = g_nStep;
    if (step == 0) {
        char path[kPathSize];
        gp4::cdecl_<0x005db088, int>(path, 0x0064b218, trackIndex + 1);  // sprintf "MAPS\\RESOURCES\\Loading\\track%d.bmp"
        if (g_nBackground == 6) g_nBackground = 1;
        else g_nBackground++;
        void* background;
        LoadPicture(path, &background);
        if (background != 0) {
            if (g_pBar == 0) {
                gp4::cdecl_<0x005db088, int>(path, 0x0064b1f8);  // "MAPS\\RESOURCES\\Loading\\Bar.bmp"
                LoadPicture(path, &g_pBar);
            }
            g_dwBarColour = GP4_ARRAY(uint32_t, 0x00a64c18)[trackIndex];
            DrawBackground(background);
            Present();
            DrawBackground(background);
            reinterpret_cast<Release_t>((*reinterpret_cast<void***>(background))[kRelease])(background);
        }
        g_nStep = 1;
        return 1;
    }
    if (g_pBar != 0) {
        const double ratio = static_cast<double>(step) / static_cast<int32_t>(g_nSteps);
        float progress = static_cast<float>(ratio);
        if (ratio > 1.0) {
            progress = 1.0f;
            g_nSteps = step;
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(reinterpret_cast<const char*>(0x0064b190));
        }
        Viewport view;
        view.width = GP4_GLOBAL(uint32_t, 0x00ae6620);
        view.height = GP4_GLOBAL(uint32_t, 0x00ae6624);
        view.x = 0;
        view.y = 0;
        view.minZ = 0.0f;
        view.maxZ = 1.0f;
        gp4::thiscall_<0x0044cad0, void>(g_pD3DEngine, &view);  // D3DEngine_SetViewport
        gp4::thiscall_<0x0044d5e0, void>(g_pD3DEngine, g_pBar, 0.05f, 0.05f, 0.95f, 0.95f, 0.06f, 0.88f,
                                         progress * GP4_GLOBAL(const float, 0x005f0b00) + GP4_GLOBAL(const float, 0x005f09f8), 0.91f,
                                         g_dwBarColour, 0);
        Present();
        g_nStep++;
    }
    return 1;
}
GP4_IMPL(0x004aa2c0, D3D_DrawLoadProgress, "cdecl() -> i32; gfields={0x00a60718:u32{=0,0,1,2,5,9,0x7fffffff}, 0x0064ae60:u32{=0,1,2,7,9}, 0x007ad894:i32[0..16], 0x0064ad04:u32{=1,5,6,7}, 0x00a64c5c:u32{=0,0xa70100}, 0x00a6c0fc:ptr[16]:com=IDirect3DDevice8, 0x00a4dc28:u32, 0x00a64c18*17/4:u32, 0x00a6479c:u32, 0x00ae6620:u32, 0x00ae6624:u32, 0x00a70000:u32{=0xa70010}, 0x00a70018:u32{=0x0046b070}}; model=0x5086b0+0x464bb0+0x44d5e0+0x44cad0")
