#include <gp4/gp4.h>
#include <gp4/d3d8.h>

// Probes which texture formats the HAL device supports for the given adapter format
// (IDirect3D8::CheckDeviceFormat, adapter 0, D3DDEVTYPE_HAL, D3DRTYPE_TEXTURE) and stores
// one flag per format.
#define g_TexFmtR8G8B8   GP4_GLOBAL(uint32_t, 0x009fa990)
#define g_TexFmtA8R8G8B8 GP4_GLOBAL(uint32_t, 0x009fa994)
#define g_TexFmtX8R8G8B8 GP4_GLOBAL(uint32_t, 0x009fa998)
#define g_TexFmtR5G6B5   GP4_GLOBAL(uint32_t, 0x009fa99c)
#define g_TexFmtX1R5G5B5 GP4_GLOBAL(uint32_t, 0x009fa9a0)
#define g_TexFmtA1R5G5B5 GP4_GLOBAL(uint32_t, 0x009fa9a4)
#define g_TexFmtA4R4G4B4 GP4_GLOBAL(uint32_t, 0x009fa9a8)
#define g_TexFmtR3G3B2   GP4_GLOBAL(uint32_t, 0x009fa9ac)
#define g_TexFmtA8       GP4_GLOBAL(uint32_t, 0x009fa9b0)
#define g_TexFmtA8R3G3B2 GP4_GLOBAL(uint32_t, 0x009fa9b4)
#define g_TexFmtX4R4G4B4 GP4_GLOBAL(uint32_t, 0x009fa9b8)
#define g_TexFmtA2B10G10R10 GP4_GLOBAL(uint32_t, 0x009fa9bc)
#define g_TexFmtG16R16   GP4_GLOBAL(uint32_t, 0x009fa9c0)
#define g_TexFmtA8P8     GP4_GLOBAL(uint32_t, 0x009fa9c4)
#define g_TexFmtP8       GP4_GLOBAL(uint32_t, 0x009fa9c8)
#define g_TexFmtDXT1     GP4_GLOBAL(uint32_t, 0x009fa9cc)
#define g_TexFmtDXT2     GP4_GLOBAL(uint32_t, 0x009fa9d0)
#define g_TexFmtDXT3     GP4_GLOBAL(uint32_t, 0x009fa9d4)
#define g_TexFmtDXT4     GP4_GLOBAL(uint32_t, 0x009fa9d8)
#define g_TexFmtDXT5     GP4_GLOBAL(uint32_t, 0x009fa9dc)

// FUNCTION: GP4 0x0044a000
void __cdecl FUN_0044a000(IDirect3D8* d3d, uint32_t adapterFormat) {
    g_TexFmtR8G8B8   = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x14) >= 0;
    g_TexFmtA8R8G8B8 = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x15) >= 0;
    g_TexFmtX8R8G8B8 = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x16) >= 0;
    g_TexFmtR5G6B5   = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x17) >= 0;
    g_TexFmtX1R5G5B5 = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x18) >= 0;
    g_TexFmtA1R5G5B5 = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x19) >= 0;
    g_TexFmtA4R4G4B4 = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x1a) >= 0;
    g_TexFmtR3G3B2   = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x1b) >= 0;
    g_TexFmtA8       = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x1c) >= 0;
    g_TexFmtA8R3G3B2 = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x1d) >= 0;
    g_TexFmtX4R4G4B4 = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x1e) >= 0;
    g_TexFmtA2B10G10R10 = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x1f) >= 0;
    g_TexFmtG16R16   = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x22) >= 0;
    g_TexFmtA8P8     = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x28) >= 0;
    g_TexFmtP8       = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x29) >= 0;
    g_TexFmtDXT1     = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x31545844) >= 0;
    g_TexFmtDXT2     = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x32545844) >= 0;
    g_TexFmtDXT3     = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x33545844) >= 0;
    g_TexFmtDXT4     = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x34545844) >= 0;
    g_TexFmtDXT5     = d3d->CheckDeviceFormat(0, 1, adapterFormat, 0, 3, 0x35545844) >= 0;
}
GP4_IMPL(0x0044a000, FUN_0044a000, "cdecl(ptr[16]:com=IDirect3D8, u32{22,23,24,25}) -> void")
