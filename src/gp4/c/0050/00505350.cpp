#include <gp4/gp4.h>

typedef int (__stdcall *GetWindowLongA_t)(void*, int);
typedef int (__stdcall *D3DMethod_t)(void*, int, void*);

// Creates the Direct3D8 object (0x005a4552 = Direct3DCreate8, SDK version 0xdc) into 0x00a6c100; on failure
// reports through 0x005059b0, otherwise fills the adapter display mode at 0x00ae6718 (vtable slot 8) and
// caches the window style (GWL_STYLE) of the main window.
// FUNCTION: GP4 0x00505350
void __cdecl D3D_CreateD3DObject(gp4::Regs* r) {
    void* d3d = (void*)gp4::stdcall_<0x005a4552, uint32_t>(0xdc);
    GP4_GLOBAL(void*, 0x00a6c100) = d3d;
    if (d3d == nullptr) {
        gp4::Regs c = *r;
        const uint32_t args[2] = {0x82000001u, 1};
        gp4::call_regs_cdecl(0x005059b0, c, args);
        r->eax = c.eax;
        r->edx = c.edx;
        return;
    }
    (*(D3DMethod_t**)d3d)[8](d3d, 0, GP4_ARRAY(uint8_t, 0x00ae6718));
    const GetWindowLongA_t getWindowLong = GP4_IAT(GetWindowLongA_t, 0x5f02dc);
    GP4_GLOBAL(int, 0x00ae6538) = getWindowLong(GP4_GLOBAL(void*, 0x00b1c7f0), -0x10);
    r->eax = 0;
}
GP4_IMPL(0x00505350, D3D_CreateD3DObject, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, edx); pop=0; gfields={0x00b1c7f0:u32[1..0x1000]}; emu=skip:win32 GetWindowLongA")
