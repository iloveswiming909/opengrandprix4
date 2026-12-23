#include <gp4/gp4.h>

#define g_nAccelTime_NumPositionRows GP4_GLOBAL(uint32_t, 0x008174a0)
#define g_bMenu_TeamPanelActive GP4_GLOBAL(uint8_t, 0x0082fd5e)

// Shows the Accel Time qualifying positions screen: at most ten rows from the number of qualifying
// results, title 0x268. Registers thread through the callees; eax and the flags are those of the last one.
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x00527abf
void __cdecl AccelTime_ShowQualiPositionsScreen(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x00548e9a, c);
    if (c.eax > 10u) {
        c.eax = 10u;
    }
    g_nAccelTime_NumPositionRows = c.eax;
    c.eax = 0x2d4u;
    gp4::call_regs(0x00527f80, c);
    g_bMenu_TeamPanelActive = 0;
    gp4::call_regs(0x005284fc, c);
    g_bMenu_TeamPanelActive = 0xff;
    gp4::cdecl_<0x00500060, int>();
    c.esi = 0x268u;
    gp4::call_regs(0x00527b1e, c);
    gp4::call_regs(0x00549d12, c);
    gp4::call_regs(0x00549d81, c);
    *r = c;
}
GP4_IMPL(0x00527abf, AccelTime_ShowQualiPositionsScreen, "regs(edx:u32) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=drv_005117d3+tabs_0043ced2+scan_00548e9a+keys_0052848b+frames_008174f8+mode_007aafd3+flag_007ab020+cell_0053ae38+drv22_0052d402+script_0054d798+textout_0054d211+script_all_00835846; gfields={0x00abc07c:u32{=0,1},0x007ad894:u32[0..3], 0x00835b12:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x0083595e*3/4:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x008361ea:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x0083620a:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x00836fc2:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x00838236*4/4:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x008383ce*4/4:ptr[64]:u8{=0,0x20,0x41,0x42}, 0x0083862e*4/4:ptr[64]:u8{=0,0x20,0x41,0x42}}")
