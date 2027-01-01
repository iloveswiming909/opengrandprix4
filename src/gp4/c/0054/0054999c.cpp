#include <gp4/gp4.h>

// Prints the Lap Chart (after gp4-decomp's note, deoka31). All registers are saved and restored
// (pushal/popal); the callees receive the caller's registers.
// FUNCTION: GP4 0x0054999c
void __cdecl LapChartPrint_PrintChart(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    gp4::call_regs(0x0054acd3, c);
    if ((c.eflags & 1u) == 0u) {
        return;
    }
    gp4_call_regs_stdcall1(0x00544911, &c, 1u);
    if ((c.eflags & 1u) != 0u) {
        return;
    }
    c.esi = 0x5ea;
    gp4::call_regs(0x00545efe, c);
    gp4::call_regs(0x00545afa, c);
    gp4::call_regs(0x00545b4e, c);
    gp4::call_regs(0x005499eb, c);
    gp4::call_regs(0x00549b70, c);
    gp4::call_regs(0x00549a63, c);
    gp4::call_regs(0x00549beb, c);
    c.ecx = 0x16 + 0xa;
    gp4::call_regs(0x00544993, c);
    gp4::call_regs(0x0054ad3c, c);
}
GP4_IMPL(0x0054999c, LapChartPrint_PrintChart, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx); globals=fuzz:i32+layout=script_all_00835846; gfields={0x007ab53c:u8{=0,1}, 0x0083157c:u32{=0,1}, 0x00a562e9:u8{=0}, 0x00b1bb40:u32{=0,1}, 0x00ae6b64:u32{=0,1}}; model=0x544911+0x544993+0x545afa+0x545b4e+0x5499eb+0x549a63+0x549b70+0x549beb+0x54acd3+0x54ad3c+0x545efe")
