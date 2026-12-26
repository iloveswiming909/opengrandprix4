#include <gp4/gp4.h>

#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define DAT_00a6c0f8 GP4_GLOBAL(int32_t, 0x00a6c0f8)
#define DAT_00a51fd0 GP4_GLOBAL(uint32_t, 0x00a51fd0)
#define DAT_00a717f8 GP4_GLOBAL(int32_t, 0x00a717f8)
#define DAT_00a71860 GP4_GLOBAL(int32_t, 0x00a71860)
#define g_nWeatherTargetLevel GP4_GLOBAL(uint32_t, 0x00a71864)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

static int32_t ConvertCoord(uint32_t value) {
    const uint32_t sum = value + (uint32_t)(((int32_t)value >> 31) & 0xffff);
    int32_t result = (int32_t)sum >> 16;
    result += 0xeb;
    if (result < 0) {
        result += 0x200;
    }
    return result;
}

// FUNCTION: GP4 0x004c8d40
int __cdecl UpdateHWCloudSurface() {
    const OutputDebugStringA_t outputDebugString = GP4_IAT(OutputDebugStringA_t, 0x5f0290);
    const int32_t x = ConvertCoord(g_dwBridgeVar_878);
    const int32_t y = ConvertCoord(g_dwBridgeVar_87C);
    DAT_00a71860 = x;
    DAT_00a717f8 = y;
    if (x >= 0x200) {
        outputDebugString(GP4_ARRAY(const char, 0x0066013c));
    }
    if (y >= 0x200) {
        outputDebugString(GP4_ARRAY(const char, 0x0066013c));
    }
    gp4::thiscall_<0x00483ee0, int32_t>((void*)(uintptr_t)DAT_00a51fd0, DAT_00a71860, DAT_00a717f8);
    g_nWeatherTargetLevel = (uint32_t)(DAT_00a6c0f8 < 5 ? 0 : (int32_t)g_dwBridgeVar_880);
    return 1;
}
GP4_IMPL(0x004c8d40, UpdateHWCloudSurface, "cdecl() -> i32; gfields={0x00a69878:u32, 0x00a6987c:u32, 0x00a69880:u32, 0x00a6c0f8:i32, 0x00a51fd0:ptr[0x40500]:{0x8c:u32{=0}}}")
