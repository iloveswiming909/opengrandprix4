#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#define g_pBackBuffer GP4_GLOBAL(IDirect3DSurface8*, 0x00a6e204)
#define g_pd3dDevice GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)

// Releases the back buffer and the device (logging and releasing again until the count reaches 0
// when a reference is left), clears both globals, and logs "ok" when nothing was left over.
// FUNCTION: GP4 0x005058f0
void __cdecl D3D_Cleanup3DEnvironment() {
    char text[200];
    bool ok = true;
    if (g_pBackBuffer != nullptr) {
        int refs = g_pBackBuffer->Release();
        if (refs != 0) {
            gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0066c440), refs);
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text);
            do {
                refs = g_pBackBuffer->Release();
            } while (refs != 0);
            ok = false;
        }
        g_pBackBuffer = nullptr;
    }
    if (g_pd3dDevice != nullptr) {
        int refs = g_pd3dDevice->Release();
        if (refs != 0) {
            gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0066c3f8), refs);
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text);
            do {
                refs = g_pd3dDevice->Release();
            } while (refs != 0);
            ok = false;
        }
        g_pd3dDevice = nullptr;
    }
    if (ok) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0066c3d0));
    }
}
GP4_IMPL(0x005058f0, D3D_Cleanup3DEnvironment, "cdecl() -> void; gfields={0x00a6c0fc:nptr[16]:com=IDirect3DDevice8, 0x00a6e204:nptr[16]:com=IDirect3DSurface8}")
