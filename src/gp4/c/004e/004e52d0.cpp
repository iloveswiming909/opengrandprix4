#include <gp4/gp4.h>

// FUNCTION: GP4 0x004e52d0
int32_t __cdecl FUN_004e52d0() {
    GP4_GLOBAL(uint32_t, 0x00a9548c) = 500;
    GP4_GLOBAL(uint32_t, 0x00a95494) = 750;
    GP4_GLOBAL(uint32_t, 0x00a9549c) = 500;
    GP4_GLOBAL(uint32_t, 0x00a954a4) = 500;
    GP4_GLOBAL(uint32_t, 0x00a954ac) = 500;
    GP4_GLOBAL(uint32_t, 0x00a954b4) = 750;
    GP4_GLOBAL(uint32_t, 0x00a954bc) = 500;

    for (uint32_t i = 0; i < 0x16; ++i) {
        GP4_ARRAY(uint32_t, 0x00a955bc)[i] = 0;
    }

    GP4_GLOBAL(uint32_t, 0x00a95460) = 0x3e051eb8;
    GP4_GLOBAL(uint32_t, 0x00a95464) = 300;
    GP4_GLOBAL(uint32_t, 0x00a95468) = 0x3e19999a;
    GP4_GLOBAL(uint32_t, 0x00a9546c) = 450;
    GP4_GLOBAL(uint32_t, 0x00a95470) = 0;
    GP4_GLOBAL(uint32_t, 0x00a95474) = 200;
    GP4_GLOBAL(uint32_t, 0x00a95478) = 0;
    GP4_GLOBAL(uint32_t, 0x00a9547c) = 250;
    GP4_GLOBAL(uint32_t, 0x00a95480) = 0x3df5c28f;
    GP4_GLOBAL(uint32_t, 0x00a95484) = 350;
    GP4_GLOBAL(uint32_t, 0x00a95488) = 0x3e0f5c29;
    GP4_GLOBAL(uint32_t, 0x00a95490) = 0;
    GP4_GLOBAL(uint32_t, 0x00a95498) = 0;
    GP4_GLOBAL(uint32_t, 0x00a954a0) = 0x3df5c28f;
    GP4_GLOBAL(uint32_t, 0x00a954a8) = 0x3e0f5c29;
    GP4_GLOBAL(uint32_t, 0x00a954b0) = 0x3d4ccccd;
    GP4_GLOBAL(uint32_t, 0x00a954b8) = 0x3d8f5c29;
    GP4_GLOBAL(uint32_t, 0x00a954c0) = 0x3e051eb8;
    GP4_GLOBAL(uint32_t, 0x00a954c4) = 300;
    GP4_GLOBAL(uint32_t, 0x00a954c8) = 0x3e19999a;
    GP4_GLOBAL(uint32_t, 0x00a954cc) = 70;
    GP4_GLOBAL(uint32_t, 0x00a954d0) = 0;
    GP4_GLOBAL(uint32_t, 0x00a954d4) = 250;

    return 0;
}
GP4_IMPL(0x004e52d0, FUN_004e52d0, "cdecl() -> i32")
