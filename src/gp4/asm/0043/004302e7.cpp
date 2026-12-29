#include <gp4/gp4.h>
#include <gp4/flags.h>

// Follow limit when the car's steering-like word (+0xea) has magnitude 0x10: if the other car is
// flagged, unlinks it and lists this car; otherwise tries the pass/pair reaction first.
// FUNCTION: GP4 0x004302e7
void __cdecl FUN_004302e7(gp4::Regs* r) {
    uint8_t* const car = reinterpret_cast<uint8_t*>(r->esi);
    uint16_t value = *reinterpret_cast<uint16_t*>(car + 0xea);
    if (static_cast<int16_t>(value) < 0) {
        value = static_cast<uint16_t>(0u - value);
    }
    r->edx = (r->edx & 0xffff0000u) | value;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub16(value, 0x10));
    if (value == 0x10) {
        const uint8_t* const other = reinterpret_cast<const uint8_t*>(r->ebx);
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(static_cast<uint8_t>(other[0xcc] & 0x10)));
        if (other[0xcc] & 0x10) {
            gp4::call_regs(0x0042e322, *r);
            *reinterpret_cast<uint32_t*>(car + 0x118) = 0;
            r->edx = 0x5000;
            gp4::call_regs(0x0042a0fb, *r);
        }
    } else {
        gp4::call_regs(0x0042a354, *r);
        if (!(r->eflags & 1u)) {
            r->eflags |= 1u;
            return;
        }
    }
    gp4::call_regs(0x00430329, *r);
}
GP4_IMPL(0x004302e7, FUN_004302e7, "regs(eax:u32, ecx:u32, edx:u32, ebp:u32, ebx:rec[0x66fef0,0x41c,0..5], esi:rec[0x66fef0,0x41c,0..21], edi:rec[0x8943a0,0x160,0..25]) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf); derive=4; globals=fuzz:i32+layout=pair_0042e8e6+cars_0066fef0+carf_004036ca+carea_0042f6ee+flags_00408f7b+cars_0042dd4b+list_0066fe3c+search_0066d82c+state_004059ef+carx_0042fe2f+state_00426091+gap_0042a533+state_0042efee+flags_00432dcf+state_0041104f+state_0042b740+state_00403800+ring_008943a0+records_008943a0+div_00403bb6+side_00601ba6+words_008943a0+state_00431ffb+widths_00852c44+win_0042b10d+ring_00405a12+links_0042b3c8+links_00405a12+step_0042b17e+segw_0042b3fd+list_0042dfd2+chain_0042dc79+bounds_0042e330+clock_0066d814+link_0042e5bf+walk_0042e06a+walk_0042e191+cursor_006043fc+link_0042a120+state_0042fa52+state_0066d8c0+state_0042eee3+state_0042ecbf+gain_004255d4; gfields={0x0066ffda*22/0x41c:u16{=0x10,0xfff0,0x10,5}}")
