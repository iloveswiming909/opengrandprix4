#include <gp4/gp4.h>

// Only when device A still needs axes calibrated: resets the script step and runs the menu.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00534b79
void __cdecl JoyCal_RunScreenForDeviceA(gp4::Regs* r) {
    if ((GP4_GLOBAL(uint32_t, 0x00828164) & 0x3fu) != 0u) {
        GP4_GLOBAL(uint32_t, 0x00828293) = 0u;
        r->esi = 0x00852837u;
        gp4::call_regs(0x0053c8af, *r);
    }
}
GP4_IMPL(0x00534b79, JoyCal_RunScreenForDeviceA, "regs() -> (eax, edx); globals=layout=texttable_00835846; gfields={0x00828164:u32{=0,1,0x40}}; model=0x53c8af")
