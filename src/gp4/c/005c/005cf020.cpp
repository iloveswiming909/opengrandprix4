#include <gp4/gp4.h>

#define DAT_005fa134 GP4_GLOBAL(float, 0x005fa134)

// Unpacks a 0xAARRGGBB colour into float channels (scaled by DAT_005fa134): R/G/B/A land at +0x30..+0x3c
// (byte0 first), and the colour block is copied to +0x00 and +0x20.
// FUNCTION: GP4 0x005cf020
void __cdecl MenuStyle_UnpackColor(gp4::Regs* r, float* p, uint32_t color) {
    p[0xe] = (float)(color & 0xff) * DAT_005fa134;
    p[0xd] = (float)((color >> 8) & 0xff) * DAT_005fa134;
    p[4] = 0.0f;
    p[5] = 0.0f;
    p[6] = 0.0f;
    p[0x10] = 0.0f;
    p[7] = 1.0f;
    p[0xc] = (float)((color >> 16) & 0xff) * DAT_005fa134;
    p[0xf] = (float)(color >> 24) * DAT_005fa134;
    p[0] = p[0xc];
    p[1] = p[0xd];
    p[2] = p[0xe];
    p[3] = p[0xf];
    p[8] = p[0xc];
    p[9] = p[0xd];
    p[10] = p[0xe];
    p[0xb] = p[0xf];
    r->eax = (uint32_t)(uintptr_t)(p + 8);
    r->ecx = *(uint32_t*)&p[0xf];
    r->edx = *(uint32_t*)&p[0xe];
}
GP4_IMPL(0x005cf020, MenuStyle_UnpackColor, "regs(arg0:ptr[0x100]:bytes, arg1:u32) -> (eax, ecx, edx); pop=8")
