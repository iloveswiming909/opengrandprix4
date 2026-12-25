#include <gp4/gp4.h>

typedef uint32_t (__stdcall* JoyGetNumDevs_t)();
typedef uint32_t (__stdcall* JoyGetPosEx_t)(uint32_t id, void* info);
typedef uint32_t (__stdcall* JoyGetDevCaps_t)(uint32_t id, void* caps, uint32_t size);

#define g_nWinMMJoy_NumDevs_NoReader GP4_GLOBAL(int32_t, 0x00b1bf14)
#define g_nWinMMJoy_UsedCount_Max2 GP4_GLOBAL(int32_t, 0x00b1bf10)

// Counts the joysticks (at most 2 used) and reads the capabilities of each one that answers
// joyGetPosEx with success or 0xa7 (unplugged).
// FUNCTION: GP4 0x00507990
int __cdecl Joy_Enumerate() {
    int count = (int)GP4_IAT(JoyGetNumDevs_t, 0x005f037c)();
    g_nWinMMJoy_NumDevs_NoReader = count;
    if (count >= 2) count = 2;
    g_nWinMMJoy_UsedCount_Max2 = count;
    if (count > 0) {
        const JoyGetPosEx_t getPos = GP4_IAT(JoyGetPosEx_t, 0x005f0380);
        uint8_t* caps = GP4_ARRAY(uint8_t, 0x00b1bb80);
        uint8_t* info = GP4_ARRAY(uint8_t, 0x00b1bea8);
        int id = 0;
        do {
            *(uint32_t*)info = 0x34;
            const uint32_t res = getPos(id, info);
            if (res == 0 || res == 0xa7) {
                GP4_IAT(JoyGetDevCaps_t, 0x005f038c)(id, caps, 0x194);
            }
            ++id;
            info += 0x34;
            caps += 0x194;
        } while (id < g_nWinMMJoy_UsedCount_Max2);
    }
    return 0;
}
GP4_IMPL(0x00507990, Joy_Enumerate, "cdecl() -> void; emu=skip:win32 joyGetNumDevs+joyGetPosEx+joyGetDevCapsA")
