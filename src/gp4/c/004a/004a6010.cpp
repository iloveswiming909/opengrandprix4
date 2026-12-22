#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#define DAT_00a5b458 GP4_GLOBAL(uint32_t, 0x00a5b458)
#define DAT_00a5b45c GP4_GLOBAL(uint32_t, 0x00a5b45c)
#define g_bSession_ExitReasonBits GP4_GLOBAL(uint8_t, 0x007c2ead)
#define g_pD3DDevice GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)

typedef void(__stdcall* OutputDebugStringAFn)(const char*);
typedef void(__stdcall* SleepFn)(uint32_t);

// FUNCTION: GP4 0x004a6010
// Presents the D3D device; on lost device waits until reset, logs messages, and requests return to menus.
// (after gp4-decomp's note, deoka31)
int __cdecl Display_Present(void) {
    gp4::cdecl_<0x005086b0, int>();

    IDirect3DDevice8* dev = g_pD3DDevice;
    int hr = static_cast<int>(dev->TestCooperativeLevel());
    if (hr >= 0) {
        dev->Present(nullptr, nullptr, nullptr, nullptr);
        gp4::cdecl_<0x004ab9d0, void>();
        return 0;
    }

    if (hr == (int)0x88760868) {
        OutputDebugStringAFn out = GP4_IAT(OutputDebugStringAFn, 0x5f0290);
        SleepFn sleep = GP4_IAT(SleepFn, 0x5f024c);
        out(GP4_ARRAY(const char, 0x0064ab60));

        do {
            gp4::cdecl_<0x005086b0, int>();
            sleep(500);
            dev = g_pD3DDevice;
            hr = static_cast<int>(dev->TestCooperativeLevel());
        } while (hr != (int)0x88760869);

        out(GP4_ARRAY(const char, 0x0064ab40));
        out(GP4_ARRAY(const char, 0x0064ab28));
        g_bSession_ExitReasonBits = (uint8_t)(g_bSession_ExitReasonBits | 0x10);
        DAT_00a5b458 = 1;
        DAT_00a5b45c = 1;
    }

    gp4::cdecl_<0x004ab9d0, void>();
    return 0;
}
GP4_IMPL(0x004a6010, Display_Present, "cdecl() -> i32; gfields={0x00a6c0fc:ptr[4]:com=IDirect3DDevice8}")