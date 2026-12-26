#include <gp4/gp4.h>

// Decides the follow limit; unless that reports carry, copies the limit of the car in ebx.
// Both paths end in the routine at 0x00430335 (clears carry).
// FUNCTION: GP4 0x00430329
void __cdecl FUN_00430329(gp4::Regs* r) {
    gp4::call_regs(0x0042ecbf, *r);
    if (!(r->eflags & 1u)) {
        gp4::call_regs(0x0042f05a, *r);
    }
    gp4::call_regs(0x00430335, *r);
}
GP4_IMPL(0x00430329, FUN_00430329, "regs(eax:u32, ebx:ptr[0x29c]:layout=car_00431ffb+car_004035c3+pos_00405cf8+car_0042b17e+car_0043c677+car_0042ecbf, ecx:u32, edx:u32, esi:ptr[0x29c]:layout=car_00431ffb+car_004035c3+pos_00405cf8+car_0042b17e+car_0043c677+car_0042ecbf, edi:rec[0x8943a0,0x160,0..25], ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf); globals=fuzz:i32+layout=state_00403800+ring_008943a0+records_008943a0+div_00403bb6+side_00601ba6+words_008943a0+state_00431ffb+widths_00852c44+win_0042b10d+ring_00405a12+links_0042b3c8+links_00405a12+step_0042b17e+state_0042fa52+state_0066d8c0+state_0042eee3+state_0042ecbf+state_00426091+state_0042efee+gap_0042a533+gain_004255d4")
