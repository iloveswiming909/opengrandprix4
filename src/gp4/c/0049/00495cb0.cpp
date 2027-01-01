#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

#define g_pD3DEngine            GP4_GLOBAL(uint32_t, 0x00a4dc28)
#define g_cockpit               GP4_GLOBAL(uint32_t, 0x00a4fcc8)
#define g_pFontManager          GP4_GLOBAL(uint32_t, 0x00a502e4)
#define g_renderTextureManager  GP4_GLOBAL(uint32_t, 0x00a51f9c)
#define DAT_00ae6620            GP4_GLOBAL(uint32_t, 0x00ae6620)
#define DAT_00ae6624            GP4_GLOBAL(uint32_t, 0x00ae6624)

// FUNCTION: GP4 0x00495cb0
void __cdecl D3D_LoadCockpit() {
    gp4::cdecl_<0x0046b080, int32_t>((int)GP4_ARRAY(const char, 0x0064a044));
    void* memory = GP4_IAT(HeapAlloc_t, 0x5f02a8)(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, 0xd90);
    uint32_t cockpit = 0;
    if (memory != 0) {
        cockpit = gp4::thiscall_<0x0046f460, uint32_t>(memory, g_pD3DEngine, g_renderTextureManager, g_pFontManager);
    }
    g_cockpit = cockpit;
    gp4::thiscall_<0x00470d80, void>((void*)cockpit, DAT_00ae6620, DAT_00ae6624);
    gp4::thiscall_<0x00470c50, void>((void*)g_cockpit);
    gp4::thiscall_<0x0046f850, void>((void*)g_cockpit, g_pD3DEngine);
    gp4::cdecl_<0x0046b110, void>();
}
GP4_IMPL(0x00495cb0, D3D_LoadCockpit, "cdecl() -> void; model=0x46b080+0x46f460+0x470d80+0x470c50+0x46f850+0x46b110; allocfail=1")
