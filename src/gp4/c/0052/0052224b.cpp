#include <gp4/gp4.h>

// Pit LCD input for one frame: moves the cursor, then hands the input to the active sub-screen, or on the main
// screen opens the row under the cursor. eax/ecx/edx are whatever the last step left.
// (after gp4-decomp's note, deoka31)
// The spec keeps the screen index in 0..9 and the cursor row below 5 (a wild index faults in the cursor callee),
// so the two index clamps are untested.
// FUNCTION: GP4 0x0052224b
void __cdecl PitLcd_DispatchScreenInput(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    uint8_t* rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    bool finishInput = true;
    GP4_GLOBAL(uint8_t, 0x00852d9a) = 0;
    if (GP4_GLOBAL(uint8_t, 0x00852d99) == 0xff) {
        GP4_GLOBAL(uint8_t, 0x00852d9a) = 0xff;
        gp4::call_regs(0x00521db6, c);
    } else {
        gp4::call_regs(0x00521b93, c);
        if ((c.eflags & 1u) == 0u) {
            if (GP4_GLOBAL(int8_t, 0x007c2ea9) < 0) {
                gp4::call_regs(0x00522192, c);
            } else {
                if (GP4_GLOBAL(uint8_t, 0x0066d8e4) == 0xff && GP4_GLOBAL(uint8_t, 0x00893cf8) == 0xff &&
                    (GP4_FIELD(uint8_t, rec, 0x8b) & 0x10) != 0) {
                    GP4_FIELD(uint8_t, rec, 0x8b) &= 0xef;
                    GP4_FIELD(uint8_t, rec, 0x88) |= 0x80;
                }
                int action = -1;  // 1 tyres, 2 fuel, 3 freeze toggle
                bool mainScreen = true;
                if (GP4_GLOBAL(uint8_t, 0x0066d8e6) != 0) {
                    uint32_t screen = GP4_GLOBAL(uint32_t, 0x0066d8d8);
                    if (screen >= 10) screen = 9;
                    c.eax = 0x005222cc + screen * 4;
                    switch (screen) {
                    case 0:
                    case 3:
                    case 6:
                        GP4_GLOBAL(uint8_t, 0x0066d8e6) = 0;
                        break;
                    case 1:
                    case 4:
                    case 7:
                        mainScreen = false;
                        action = 2;
                        break;
                    case 2:
                    case 5:
                    case 8:
                        mainScreen = false;
                        action = 1;
                        break;
                    default:
                        mainScreen = false;
                        action = 3;
                        break;
                    }
                }
                if (mainScreen && GP4_GLOBAL(uint8_t, 0x0066d8e4) != 0 && (GP4_FIELD(uint8_t, rec, 0x6f) & 0x10) != 0) {
                    GP4_GLOBAL(uint8_t, 0x0066d8e4) = 0;
                    uint32_t row = GP4_GLOBAL(uint32_t, 0x0066d8e0);
                    if (row >= 5) row = 4;
                    c.eax = 0x0052232c + row * 4;
                    switch (row) {
                    case 0:
                        gp4::call_regs(0x005221fa, c);
                        finishInput = false;
                        break;
                    case 1:
                        gp4::call_regs(0x00521f6e, c);
                        break;
                    case 2:
                        action = 1;
                        break;
                    case 3:
                        action = 2;
                        break;
                    default:
                        action = 3;
                        break;
                    }
                }
                if (action == 1) {
                    gp4::call_regs(0x00521f89, c);
                } else if (action == 2) {
                    gp4::call_regs(0x00521eda, c);
                } else if (action == 3) {
                    GP4_GLOBAL(uint8_t, 0x00852d9a) = 0xff;
                    gp4::call_regs(0x00521db6, c);
                }
            }
        }
    }
    if (finishInput) {
        GP4_GLOBAL(uint8_t, 0x007a93bd) = 0;
    }
    if (GP4_GLOBAL(uint8_t, 0x00852d9a) != 0xff) {
        GP4_GLOBAL(uint8_t, 0x00852d99) = 0;
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x0052224b, PitLcd_DispatchScreenInput, "regs(eax:u32, ecx:u32, edx:u32, esi:ptr[0x1e8]:layout=lvl_00431d1f) -> (eax, ecx, edx); globals=fuzz:i32+layout=clock_0066d814+carbg_0066fef0+state_004059ef+player_0040f8d9+car_0052197e+links_00521d6f+state_004087aa+gain_00408790+sel_00522192+counter_0040f0dd+tbl_0066d94c+levels_006f2cc4+trk_007ad894+circ_007adb50; gfields={0x0066d8d8:u32[0..9],0x0066d8e0:u32[0..5], 0x0066d8e4:u8{0,0xff}, 0x00893cf8:u8{0,0xff}, 0x00852d99:u8{0,0,0xff}, 0x0066d8e6:u8{0,0xff}, 0x007c2ea9:u8{0,0x80,1}}")
