#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#define g_pD3DDevice GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)
#define g_dwD3D_Windowed GP4_GLOBAL(uint32_t, 0x00a6fe68)
#define g_Viewport GP4_GLOBAL(D3DVIEWPORT8, 0x00a6c108)

typedef void (__stdcall* OutputDebugStringA_t)(const char*);

// Sets the viewport to the client (windowed) or screen size and applies the default render and texture
// stage states. Returns 0 if SetViewport fails, else 1.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00504a50
int32_t __cdecl D3D_InitialiseGameFromMenus() {
    const OutputDebugStringA_t debugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    debugString(GP4_ARRAY(const char, 0x0066c124));
    gp4::cdecl_<0x004ac180, void>();

    uint32_t width, height;
    if (g_dwD3D_Windowed != 0) {
        width = GP4_GLOBAL(uint32_t, 0x00ae66a4) - GP4_GLOBAL(uint32_t, 0x00ae669c);
        height = GP4_GLOBAL(uint32_t, 0x00ae66a8) - GP4_GLOBAL(uint32_t, 0x00ae66a0);
    } else {
        width = GP4_GLOBAL(uint32_t, 0x00ae6620);
        height = GP4_GLOBAL(uint32_t, 0x00ae6624);
    }
    g_Viewport.Width = width;
    g_Viewport.Height = height;
    g_Viewport.MinZ = 0.0f;
    g_Viewport.MaxZ = 1.0f;

    if (g_pD3DDevice->SetViewport(&g_Viewport) < 0) {
        debugString(GP4_ARRAY(const char, 0x0066c0cc));
        return 0;
    }
    g_pD3DDevice->SetRenderState(0x88, 1);
    gp4::cdecl_<0x004b2000, void>(0);
    gp4::cdecl_<0x004b1ee0, void>(4);
    gp4::cdecl_<0x004b1f10, void>(2);
    gp4::cdecl_<0x004b1f40, void>(0);
    gp4::cdecl_<0x004b1f70, void>(2);
    gp4::cdecl_<0x004b1fa0, void>(2);
    gp4::cdecl_<0x004b1fd0, void>(0);
    gp4::cdecl_<0x004b2150, void>(1);
    gp4::cdecl_<0x004b2030, void>(1);
    gp4::cdecl_<0x004b2060, void>(2);
    gp4::cdecl_<0x004b2090, void>(1);
    gp4::cdecl_<0x004b20c0, void>(1);
    gp4::cdecl_<0x004b20f0, void>(2);
    gp4::cdecl_<0x004b2120, void>(1);
    gp4::cdecl_<0x004b2280, void>();
    gp4::cdecl_<0x004b2180, void>(0);
    g_pD3DDevice->SetRenderState(0x16, 3);
    gp4::cdecl_<0x005ae990, void>();
    if (GP4_GLOBAL(uint8_t, 0x00a70a03) != 0) {
        GP4_GLOBAL(uint32_t, 0x00a66280) = 1;
        gp4::cdecl_<0x004b2180, void>(0);
    }
    gp4::cdecl_<0x004abc00, void>();
    gp4::cdecl_<0x004ac170, void>();
    gp4::cdecl_<0x004a60c0, void>();
    debugString(GP4_ARRAY(const char, 0x0066c100));
    return 1;
}
GP4_IMPL(0x00504a50, D3D_InitialiseGameFromMenus, "cdecl() -> i32; globals=fuzz:i32; gfields={0x00a6c0fc:ptr[4]:com=IDirect3DDevice8, 0x00a70a03:u8{=0,1}, 0x00a6fe68:u32{=0,1}}")
