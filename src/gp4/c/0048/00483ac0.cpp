#include <gp4/gp4.h>
#include <gp4/d3d8.h>

const uint32_t kFormatR5G6B5 = 0x17;

#pragma pack(push, 1)
struct FractalCloud_00483ac0 {
    uint8_t Unknown00[4];
    char BaseName04[0x40];
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);
typedef int(__stdcall* SetRect_t)(RECT_*, int, int, int, int);

#define g_pD3DDevice GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)

// Loads the cloud bitmap "<base name><index + 1>.bmp" (two digits) and copies it into the top level of
// `target`. Returns false when the file cannot be loaded; a failed copy is only reported.
// Fetching the surfaces and the level description never fails in the spec: the original does not check the results.
// FUNCTION: GP4 0x00483ac0
int32_t __fastcall FractalCloud_getBmpSurface(FractalCloud_00483ac0* self, void* /*edx*/, IDirect3DTexture8* target,
                                              int32_t index) {
    char path[100];
    gp4::cdecl_<0x005db088, int>(path, GP4_ARRAY(const char, 0x00643aa4), self->BaseName04, index + 1);

    IDirect3DTexture8* bitmap;
    const int32_t file = gp4::stdcall_<0x0046b070, int32_t>(path);
    if (gp4::cdecl_<0x00464bb0, int32_t>(g_pD3DDevice, file, -1, -1, 1, 0, kFormatR5G6B5, 1, 4, 4, 0, 0, 0,
                                         &bitmap) < 0) {
        // "FractalCloud::getBmpSurface() - GP4D3DXCreateTextureFromFile..."
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00643a58));
        return 0;
    }

    IDirect3DSurface8* source;
    IDirect3DSurface8* destination;
    bitmap->GetSurfaceLevel(0, &source);
    target->GetSurfaceLevel(0, &destination);
    D3DSURFACE_DESC desc;
    bitmap->GetLevelDesc(0, &desc);
    RECT_ rect;
    GP4_IAT(SetRect_t, 0x005f02c4)(&rect, 0, 0, desc.Width, desc.Height);
    POINT_ origin = {0, 0};
    if (g_pD3DDevice->CopyRects(source, &rect, 1, destination, &origin) < 0)
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00643a20));    // "DrawTestSurface() - ..."
    bitmap->Release();
    source->Release();
    destination->Release();
    return 1;
}
GP4_IMPL(0x00483ac0, FractalCloud_getBmpSurface,
         "thiscall(ptr[0x60]:{0:u32, 4*12/1:u8{=0x41,0x62,0x5f,0x30,0x5c}, 7*20/3:u8{0x41,0}}, ptr[16]:com=IDirect3DTexture8, i32{0,1,8,9,98,99,-1,-2}) -> i32; "
         "gfields={0x00a6c0fc:ptr[16]:com=IDirect3DDevice8}; "
         "files={*.bmp:buf[0x1012]:{*bytes, 0:u32{=0x00020000}, 4:u32{=0}, 8:u32{=0}, 0xc:u16{=16,32}, 0xe:u16{=8,16,32}, 0x10:u16{=0x2820}}}; "
         "comfail=off:IDirect3DTexture8::GetSurfaceLevel+IDirect3DTexture8::GetLevelDesc; maxinsn=64000000; wall=1800")
