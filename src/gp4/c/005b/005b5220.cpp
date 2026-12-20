#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);
typedef void(__stdcall* Sleep_t)(uint32_t);

// After a lost device was flagged (0x00b2dcf8): waits, pumping messages (0x005086b0) and sleeping
// 500 ms, until TestCooperativeLevel reports 0x88760869, then announces the regain and calls 0x00500ec0(-1).
// FUNCTION: GP4 0x005b5220
void __cdecl FUN_005b5220() {
    if (GP4_GLOBAL(uint8_t, 0x00b2dcf8) == 0) {
        return;
    }
    const OutputDebugStringA_t debugOut = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    GP4_GLOBAL(uint8_t, 0x00b2dcf8) = 0;
    debugOut("\nLost device :: Pausing\n");
    if (GP4_GLOBAL(uint8_t, 0x00b2dd08) == 0) {
        const Sleep_t sleep = GP4_IAT(Sleep_t, 0x005f024c);
        int32_t result;
        do {
            gp4::cdecl_<0x005086b0, int32_t>();
            sleep(500);
            result = GP4_D3D_DEVICE->TestCooperativeLevel();
        } while (result != (int32_t)0x88760869);
    }
    GP4_GLOBAL(uint8_t, 0x00b2dd08) = 0;
    debugOut("\nRegained device :: Unpausing\n");
    gp4::cdecl_<0x00500ec0, int32_t>(-1);
}
GP4_IMPL(0x005b5220, FUN_005b5220, "cdecl() -> void; globals=layout=d3ddev_00b2e808; gfields={0x00b2dcf8:u8{=0,1}, 0x00b2dd08:u8{=0,1}}")
