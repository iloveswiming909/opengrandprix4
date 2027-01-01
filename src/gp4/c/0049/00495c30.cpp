#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);

static __forceinline void* Allocate(uint32_t size)
{
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size);
}

// Creates the render texture manager.
// FUNCTION: GP4 0x00495c30
void __cdecl D3D_InitRenderTextureManager()
{
    gp4::cdecl_<0x0046b080, void>(0x0064a02c);  // InitStep_Enter, "Render texture manager"
    void* const memory = Allocate(0x114);
    uint32_t manager = 0;
    if (memory != 0) manager = gp4::thiscall_<0x0045df90, uint32_t>(memory, GP4_GLOBAL(uint32_t, 0x00a4dc28));  // g_pD3DEngine
    GP4_GLOBAL(uint32_t, 0x00a51f9c) = manager;  // g_renderTextureManager
    gp4::cdecl_<0x0046b110, void>();  // InitStep_Leave
}
GP4_IMPL(0x00495c30, D3D_InitRenderTextureManager, "cdecl() -> void; model=0x46b080+0x45df90+0x46b110; allocfail=1")
