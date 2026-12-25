#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* OutputDebugString_t)(const char*);
typedef void(__stdcall* Sleep_t)(uint32_t);

#define DAT_00a6c0fc GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)

// When the device is lost, waits (pumping messages) until it can be reset, then asks for a return to the menus.
// FUNCTION: GP4 0x004a5f90
void __cdecl FUN_004a5f90() {
    const int32_t result = DAT_00a6c0fc->TestCooperativeLevel();
    if (result < 0 && result == static_cast<int32_t>(0x88760868)) {
        const OutputDebugString_t debugString = GP4_IAT(OutputDebugString_t, 0x005f0290);
        debugString(GP4_ARRAY(const char, 0x0064ab60));
        const Sleep_t sleep = GP4_IAT(Sleep_t, 0x005f024c);
        do {
            gp4::cdecl_<0x005086b0, int>();
            sleep(500);
        } while (DAT_00a6c0fc->TestCooperativeLevel() != static_cast<int32_t>(0x88760869));
        debugString(GP4_ARRAY(const char, 0x0064ab40));
        debugString(GP4_ARRAY(const char, 0x0064ab28));
        GP4_GLOBAL(uint8_t, 0x007c2ead) |= 0x10;
        GP4_GLOBAL(uint32_t, 0x00a5b458) = 1;
        GP4_GLOBAL(uint32_t, 0x00a5b45c) = 1;
    }
}
GP4_IMPL(0x004a5f90, FUN_004a5f90, "cdecl() -> void; gfields={0x00a6c0fc:ptr[16]:com=IDirect3DDevice8}; emu=skip:win32 PeekMessageA")
