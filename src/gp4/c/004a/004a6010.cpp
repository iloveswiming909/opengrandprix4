#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);
typedef void(__stdcall* Sleep_t)(uint32_t);

static __declspec(noinline) void sleepMs(uint32_t ms) { GP4_IAT(Sleep_t, 0x005f024c)(ms); }

// Presents the device; when it is lost (D3DERR_DEVICELOST) waits, resetting the cooperative state every 500 ms,
// until it is D3DERR_DEVICENOTRESET, then flags a return to the menus.
// FUNCTION: GP4 0x004a6010
int __cdecl FUN_004a6010() {
    gp4::cdecl_<0x005086b0, int>();
    IDirect3DDevice8* dev = GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc);
    int hr = dev->TestCooperativeLevel();
    if (hr >= 0) {
        GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)->Present(nullptr, nullptr, nullptr, nullptr);
        gp4::cdecl_<0x004ab9d0, void>();
        return 0;
    }
    if (hr == static_cast<int>(0x88760868)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("\nLost device :: Pausing\n");
        do {
            gp4::cdecl_<0x005086b0, int>();
            sleepMs(500);
            hr = GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)->TestCooperativeLevel();
        } while (hr != static_cast<int>(0x88760869));
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("\nRegained device :: Unpausing\n");
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("Returning to menus!!!\n");
        GP4_GLOBAL(uint8_t, 0x007c2ead) |= 0x10;
        GP4_GLOBAL(uint32_t, 0x00a5b458) = 1;
        GP4_GLOBAL(uint32_t, 0x00a5b45c) = 1;
    }
    gp4::cdecl_<0x004ab9d0, void>();
    return 0;
}
GP4_IMPL(0x004a6010, FUN_004a6010, "cdecl() -> i32; globals=fuzz:i32; gfields={0x00a6c0fc:ptr[16]:com=IDirect3DDevice8}; emu=skip:win32 PeekMessageA")
