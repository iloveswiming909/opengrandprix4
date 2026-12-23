#include <gp4/gp4.h>

#define g_nGfx_MinFrameTime_fx16 GP4_GLOBAL(uint32_t, 0x007a8dca)
#define g_nGfx_MaxFrameTime_fx16 GP4_GLOBAL(uint32_t, 0x007a8dce)
#define g_nGfxCalib_MeasuredFrameTime_fx16 GP4_GLOBAL(uint32_t, 0x007a8df0)

// "Test Results" box: recommends the frame rate of the measured frame time clamped to the
// limits; on "Use" (box result 0) it stores the rate at +0x18 of the active detail profile.
// All registers are saved and restored (pushal/popal). (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x0053077a
void __cdecl GfxCalib_ShowRecommendedFrameRateBox(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = 0x30d;
    gp4::call_regs(0x00527f80, c);
    c.edi = 0x00823300u;
    c.esi = 0x9e9;
    gp4::call_regs(0x0054d798, c);

    uint32_t frameTime = g_nGfxCalib_MeasuredFrameTime_fx16;
    if (frameTime < g_nGfx_MinFrameTime_fx16) {
        frameTime = g_nGfx_MinFrameTime_fx16;
    }
    if (frameTime > g_nGfx_MaxFrameTime_fx16) {
        frameTime = g_nGfx_MaxFrameTime_fx16;
    }
    c.ecx = frameTime;
    c.eax = frameTime;
    gp4::call_regs(0x004126bc, c);
    c.ebx &= 0xffff00ffu;
    c.edx = 1;
    gp4::call_regs(0x0054dad5, c);
    c.esi = 0x9ea;
    gp4::call_regs(0x0054d798, c);
    c.esi = 0x008270aau;
    gp4::call_regs(0x0053c8c8, c);

    if (c.eax == 0) {
        gp4::call_regs(0x00531803, c);
        c.eax = g_nGfxCalib_MeasuredFrameTime_fx16;
        if (c.eax < g_nGfx_MinFrameTime_fx16) {
            c.eax = g_nGfx_MinFrameTime_fx16;
        }
        if (c.eax > g_nGfx_MaxFrameTime_fx16) {
            c.eax = g_nGfx_MaxFrameTime_fx16;
        }
        gp4::call_regs(0x004126bc, c);
        GP4_FIELD(uint32_t, c.ebx, 0x18) = c.eax;
    }
}
GP4_IMPL(0x0053077a, GfxCalib_ShowRecommendedFrameRateBox, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp); globals=fuzz:i32+layout=script_all_00835846+sel_00531859; gfields={0x00a562e9:u8{=0}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x008270ae:u32{=0xffffffff,0,1}, 0x008270b6:u32[0..0x3ff], 0x008270ba:u32[0..0x3ff]}")
