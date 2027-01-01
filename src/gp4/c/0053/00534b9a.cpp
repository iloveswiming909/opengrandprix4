#include <gp4/gp4.h>

// Only when device B still needs axes calibrated: sets script step 0x47 and runs the menu.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00534b9a
void __cdecl JoyCal_RunScreenForDeviceB(gp4::Regs* r) {
    if ((GP4_GLOBAL(uint32_t, 0x00828164) & 0xfc0u) != 0u) {
        GP4_GLOBAL(uint32_t, 0x00828293) = 0x47u;
        r->esi = 0x00852837u;
        gp4::call_regs(0x0053c8af, *r);
    }
}
GP4_IMPL(0x00534b9a, JoyCal_RunScreenForDeviceB, "regs() -> (); globals=layout=texttable_00835846; gfields={0x00828164:u32{=0,0x40}}; model=0x53c8af")
