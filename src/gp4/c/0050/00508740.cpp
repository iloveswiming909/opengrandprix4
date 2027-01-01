#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);
typedef uint32_t(__stdcall* GetCurrentThreadId_t)();
typedef void*(__stdcall* GetDC_t)(void* window);
typedef int(__stdcall* GetDeviceCaps_t)(void* dc, int index);
typedef uint32_t(__stdcall* GetSystemPaletteUse_t)(void* dc);
typedef uint32_t(__stdcall* GetSystemPaletteEntries_t)(void* dc, uint32_t start, uint32_t count, void* entries);
typedef int(__stdcall* ReleaseDC_t)(void* window, void* dc);
typedef void*(__stdcall* FindWindowA_t)(const char* className, const char* windowName);
typedef uint32_t(__stdcall* SetErrorMode_t)(uint32_t mode);
typedef void*(__stdcall* CreateSemaphoreA_t)(void* attributes, int initialCount, int maximumCount, const char* name);
typedef int(__stdcall* SystemParametersInfoA_t)(uint32_t action, uint32_t param, void* data, uint32_t winIni);
typedef int(__stdcall* ShowWindow_t)(void* window, int show);
typedef int(__stdcall* PostMessageA_t)(void* window, uint32_t message, uint32_t wParam, int32_t lParam);
typedef void(__stdcall* CoUninitialize_t)();
typedef int(__stdcall* CloseHandle_t)(void* handle);

// Program entry point: notes the display palette and whether the installer or another copy is running, saves
// the system's screen-saver and power settings and switches them off, loads the graphics configuration,
// creates the main window, initialises files and texts, runs the game (menu loop until close down), then
// releases the subsystems and restores the settings. Returns 0 on every path.
// FUNCTION: GP4 0x00508740
int32_t __stdcall WinMain(int32_t instance, int32_t previousInstance, int32_t commandLine, int32_t showCommand) {
    uint8_t paletteEntries[0x400];

    gp4::cdecl_<0x005ae990, void>();
    gp4::cdecl_<0x005db109, int>((int)GP4_ARRAY(uint8_t, 0x00b1bfd8), 0x800);
    const OutputDebugStringA_t outputDebugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    outputDebugString(GP4_ARRAY(const char, 0x0066d338));
    GP4_GLOBAL(uint32_t, 0x00b1c7e8) = GP4_IAT(GetCurrentThreadId_t, 0x005f0204)();

    void* dc = GP4_IAT(GetDC_t, 0x005f0358)(0);
    GP4_IAT(GetDeviceCaps_t, 0x005f0060)(dc, 0x18);
    if (GP4_IAT(GetSystemPaletteUse_t, 0x005f0038)(dc) == 1) {
        GP4_IAT(GetSystemPaletteEntries_t, 0x005f003c)(dc, 0, 0x100, paletteEntries);
    }
    GP4_IAT(ReleaseDC_t, 0x005f035c)(0, dc);

    const FindWindowA_t findWindow = GP4_IAT(FindWindowA_t, 0x005f0360);
    if (findWindow(GP4_ARRAY(const char, 0x0066d304), GP4_ARRAY(const char, 0x0066d318)) != 0) {
        GP4_GLOBAL(uint8_t, 0x00b1c8d9) = 1;
    }
    if (findWindow(GP4_ARRAY(const char, 0x0066d0dc), GP4_ARRAY(const char, 0x0066d0e8)) != 0) {
        GP4_GLOBAL(uint8_t, 0x00b1c8d8) = 1;
    }

    GP4_IAT(SetErrorMode_t, 0x005f020c)(1);
    void* semaphore = GP4_IAT(CreateSemaphoreA_t, 0x005f0210)(0, 1, 1, GP4_ARRAY(const char, 0x0066d2ec));
    GP4_GLOBAL(void*, 0x00b1c8b0) = semaphore;
    if (semaphore == 0) {
        return 0;
    }

    const SystemParametersInfoA_t systemParametersInfo = GP4_IAT(SystemParametersInfoA_t, 0x005f0364);
    systemParametersInfo(0x10, 0, GP4_ARRAY(uint8_t, 0x00b1c8b4), 0);
    systemParametersInfo(0x54, 0, GP4_ARRAY(uint8_t, 0x00b1c8b5), 0);
    systemParametersInfo(0x53, 0, GP4_ARRAY(uint8_t, 0x00b1c7ec), 0);
    systemParametersInfo(0x11, 0, 0, 0);
    systemParametersInfo(0x56, 0, 0, 0);
    systemParametersInfo(0x55, 0, 0, 0);

    uint8_t loaded = gp4::cdecl_<0x004b2a80, uint8_t>(0, 0);
    if (loaded == 0) {
        GP4_GLOBAL(uint8_t, 0x0066d0d8) = loaded;
        gp4::cdecl_<0x004b22c0, int>(0);
        gp4::cdecl_<0x004b2cc0, int>(0, 0, 0);
    }
    GP4_GLOBAL(uint32_t, 0x00a6fe68) = GP4_GLOBAL(int32_t, 0x00a662cc) != 0;
    GP4_GLOBAL(uint32_t, 0x00ae6738) = GP4_GLOBAL(uint32_t, 0x00a662d0);

    if (gp4::cdecl_<0x005090a0, int>(instance, commandLine, showCommand, GP4_ARRAY(const char, 0x0066d0dc),
                                     GP4_ARRAY(const char, 0x0066d0e8), GP4_GLOBAL(int32_t, 0x00a662bc),
                                     GP4_GLOBAL(int32_t, 0x00a662c0)) == 0) {
        return 0;
    }
    gp4::cdecl_<0x0054c8e2, void>();
    if (gp4::cdecl_<0x0054bdcb, int>() == 0) {
        return 0;
    }
    if (gp4::cdecl_<0x0054c2a3, int>() == 0) {
        return 0;
    }
    if (gp4::cdecl_<0x0054c936, int>() == 0) {
        return 0;
    }
    if (gp4::cdecl_<0x00537192, int>() == 0) {
        return 0;
    }
    if (GP4_GLOBAL(uint8_t, 0x00b1c8d8) != 0) {
        gp4::cdecl_<0x0054c1ed, int>();
        return 0;
    }
    if (GP4_GLOBAL(uint8_t, 0x00b1c8d9) != 0) {
        gp4::cdecl_<0x0054c1fd, int>();
        return 0;
    }

    gp4::cdecl_<0x0050a1a0, uint8_t>();
    GP4_IAT(ShowWindow_t, 0x005f0304)(GP4_GLOBAL(void*, 0x00b1c7f0), 1);
    GP4_GLOBAL(int32_t, 0x00b1c888) = instance;
    gp4::cdecl_<0x0046b480, void>();
    outputDebugString(GP4_ARRAY(const char, 0x0066d2c8));
    if (gp4::cdecl_<0x00508a90, int>(GP4_GLOBAL(int32_t, 0x00b1c888), (int)GP4_ARRAY(uint8_t, 0x00b1c8da), 0) == 0) {
        outputDebugString(GP4_ARRAY(const char, 0x0066d288));
        GP4_IAT(PostMessageA_t, 0x005f02bc)(GP4_GLOBAL(void*, 0x00b1c7f0), 2, 0, 0);
        outputDebugString(GP4_ARRAY(const char, 0x0066d25c));
    }
    outputDebugString(GP4_ARRAY(const char, 0x0066d234));
    GP4_GLOBAL(uint32_t, 0x00b1c8b8) = GP4_IAT(GetCurrentThreadId_t, 0x005f0204)();
    gp4::cdecl_<0x0053740d, int>();
    outputDebugString(GP4_ARRAY(const char, 0x0066d20c));
    outputDebugString(GP4_ARRAY(const char, 0x0066d1e8));
    gp4::cdecl_<0x0050a130, void>();
    outputDebugString(GP4_ARRAY(const char, 0x0066d1c8));
    gp4::cdecl_<0x004aa250, void>();
    gp4::cdecl_<0x004985b0, int>();
    gp4::cdecl_<0x004a60c0, int>();
    gp4::cdecl_<0x005058f0, void>();
    gp4::cdecl_<0x005052e0, void>();
    gp4::cdecl_<0x005062d0, void>();
    gp4::cdecl_<0x00506c20, int>();
    gp4::cdecl_<0x00509fd0, void>();
    GP4_IAT(CoUninitialize_t, 0x005f03fc)();
    outputDebugString(GP4_ARRAY(const char, 0x0066d18c));

    if (GP4_GLOBAL(void*, 0x00b1c8b0) != 0) {
        GP4_IAT(CloseHandle_t, 0x005f0224)(GP4_GLOBAL(void*, 0x00b1c8b0));
        GP4_GLOBAL(void*, 0x00b1c8b0) = 0;
    }
    if (GP4_GLOBAL(uint8_t, 0x00b1c8b4) != 0) {
        systemParametersInfo(0x11, 1, 0, 0);
    }
    if (GP4_GLOBAL(uint8_t, 0x00b1c8b5) != 0) {
        systemParametersInfo(0x56, 1, 0, 0);
    }
    if (GP4_GLOBAL(uint8_t, 0x00b1c7ec) != 0) {
        systemParametersInfo(0x55, 1, 0, 0);
    }
    outputDebugString(GP4_ARRAY(const char, 0x0066d160));
    gp4::cdecl_<0x0046b490, void>();
    outputDebugString(GP4_ARRAY(const char, 0x0066d138));
    return 0;
}
GP4_IMPL(0x00508740, WinMain, "stdcall(i32, i32, i32, i32) -> i32; model=0x5ae990+0x4b2a80+0x4b22c0+0x4b2cc0+0x5090a0+0x54c8e2+0x54bdcb+0x54c2a3+0x54c936+0x537192+0x54c1ed+0x54c1fd+0x50a1a0+0x46b480+0x508a90+0x53740d+0x50a130+0x4aa250+0x4985b0+0x4a60c0+0x5058f0+0x5052e0+0x5062d0+0x506c20+0x509fd0+0x46b490; gfields={0x00b1c8d8:u8{=0}, 0x00b1c8d9:u8{=0}}")
