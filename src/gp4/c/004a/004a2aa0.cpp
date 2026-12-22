#include <gp4/gp4.h>

// Writes a 36-dword global table at 0x00a57f30 with a fixed pattern of
// 1.0f / -1.0f / 0.0f bit patterns (looks like a set of basis matrices).
#define DAT_00a57f30 GP4_GLOBAL(uint32_t, 0x00a57f30)
#define DAT_00a57f34 GP4_GLOBAL(uint32_t, 0x00a57f34)
#define DAT_00a57f38 GP4_GLOBAL(uint32_t, 0x00a57f38)
#define DAT_00a57f3c GP4_GLOBAL(uint32_t, 0x00a57f3c)
#define DAT_00a57f40 GP4_GLOBAL(uint32_t, 0x00a57f40)
#define DAT_00a57f44 GP4_GLOBAL(uint32_t, 0x00a57f44)
#define DAT_00a57f48 GP4_GLOBAL(uint32_t, 0x00a57f48)
#define DAT_00a57f4c GP4_GLOBAL(uint32_t, 0x00a57f4c)
#define DAT_00a57f50 GP4_GLOBAL(uint32_t, 0x00a57f50)
#define DAT_00a57f54 GP4_GLOBAL(uint32_t, 0x00a57f54)
#define DAT_00a57f58 GP4_GLOBAL(uint32_t, 0x00a57f58)
#define DAT_00a57f5c GP4_GLOBAL(uint32_t, 0x00a57f5c)
#define DAT_00a57f60 GP4_GLOBAL(uint32_t, 0x00a57f60)
#define DAT_00a57f64 GP4_GLOBAL(uint32_t, 0x00a57f64)
#define DAT_00a57f68 GP4_GLOBAL(uint32_t, 0x00a57f68)
#define DAT_00a57f6c GP4_GLOBAL(uint32_t, 0x00a57f6c)
#define DAT_00a57f70 GP4_GLOBAL(uint32_t, 0x00a57f70)
#define DAT_00a57f74 GP4_GLOBAL(uint32_t, 0x00a57f74)
#define DAT_00a57f78 GP4_GLOBAL(uint32_t, 0x00a57f78)
#define DAT_00a57f7c GP4_GLOBAL(uint32_t, 0x00a57f7c)
#define DAT_00a57f80 GP4_GLOBAL(uint32_t, 0x00a57f80)
#define DAT_00a57f84 GP4_GLOBAL(uint32_t, 0x00a57f84)
#define DAT_00a57f88 GP4_GLOBAL(uint32_t, 0x00a57f88)
#define DAT_00a57f8c GP4_GLOBAL(uint32_t, 0x00a57f8c)
#define DAT_00a57f90 GP4_GLOBAL(uint32_t, 0x00a57f90)
#define DAT_00a57f94 GP4_GLOBAL(uint32_t, 0x00a57f94)
#define DAT_00a57f98 GP4_GLOBAL(uint32_t, 0x00a57f98)
#define DAT_00a57f9c GP4_GLOBAL(uint32_t, 0x00a57f9c)
#define DAT_00a57fa0 GP4_GLOBAL(uint32_t, 0x00a57fa0)
#define DAT_00a57fa4 GP4_GLOBAL(uint32_t, 0x00a57fa4)
#define DAT_00a57fa8 GP4_GLOBAL(uint32_t, 0x00a57fa8)
#define DAT_00a57fac GP4_GLOBAL(uint32_t, 0x00a57fac)
#define DAT_00a57fb0 GP4_GLOBAL(uint32_t, 0x00a57fb0)
#define DAT_00a57fb4 GP4_GLOBAL(uint32_t, 0x00a57fb4)
#define DAT_00a57fb8 GP4_GLOBAL(uint32_t, 0x00a57fb8)
#define DAT_00a57fbc GP4_GLOBAL(uint32_t, 0x00a57fbc)

// FUNCTION: GP4 0x004a2aa0
void __cdecl FUN_004a2aa0(void)
{
    DAT_00a57f30 = 0x3f800000;
    DAT_00a57f34 = 0;
    DAT_00a57f38 = 0;
    DAT_00a57f3c = 0;
    DAT_00a57f40 = 0x3f800000;
    DAT_00a57f44 = 0;
    DAT_00a57f48 = 0xbf800000;
    DAT_00a57f4c = 0;
    DAT_00a57f50 = 0;
    DAT_00a57f54 = 0;
    DAT_00a57f58 = 0x3f800000;
    DAT_00a57f5c = 0;
    DAT_00a57f60 = 0;
    DAT_00a57f64 = 0x3f800000;
    DAT_00a57f68 = 0;
    DAT_00a57f6c = 0;
    DAT_00a57f70 = 0;
    DAT_00a57f74 = 0xbf800000;
    DAT_00a57f78 = 0;
    DAT_00a57f7c = 0xbf800000;
    DAT_00a57f80 = 0;
    DAT_00a57f84 = 0;
    DAT_00a57f88 = 0;
    DAT_00a57f8c = 0x3f800000;
    DAT_00a57f90 = 0;
    DAT_00a57f94 = 0;
    DAT_00a57f98 = 0x3f800000;
    DAT_00a57f9c = 0;
    DAT_00a57fa0 = 0x3f800000;
    DAT_00a57fa4 = 0;
    DAT_00a57fa8 = 0;
    DAT_00a57fac = 0;
    DAT_00a57fb0 = 0xbf800000;
    DAT_00a57fb4 = 0;
    DAT_00a57fb8 = 0x3f800000;
    DAT_00a57fbc = 0;
}
GP4_IMPL(0x004a2aa0, FUN_004a2aa0, "cdecl() -> void")
