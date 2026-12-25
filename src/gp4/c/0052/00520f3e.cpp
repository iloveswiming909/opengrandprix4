#include <gp4/gp4.h>

// One rewind step (F5/F6): restores the first periodic snapshot whose age is 250 ms to 250 ms + one interval
// (state 3), and schedules the next step. CF = 1: nothing restored. The fallback compares the slot index with 3
// instead of its state, as the original does (after gp4-decomp's note, deoka31).
// Name: provisional.
// FUNCTION: GP4 0x00520f3e
void __cdecl ReplaySnap_RewindToOlderPeriodicSnapshot_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    GP4_GLOBAL(uint32_t, 0x00679b44) = 2;
    uint32_t index = GP4_ARRAY(uint32_t, 0x00679b9c)[2];
    uint32_t slot = GP4_GLOBAL(uint32_t, 0x007a8e18) + index * GP4_GLOBAL(uint32_t, 0x006975c4);
    uint32_t count = GP4_GLOBAL(uint32_t, 0x007a8e1c);
    uint32_t state;
    int32_t older = 0;
    bool found = false;
    do {
        state = *reinterpret_cast<const uint32_t*>(slot);
        if (state != 1 && state != 2) {
            int32_t age = static_cast<int32_t>(
                0u - (*reinterpret_cast<const uint32_t*>(slot + 4) - GP4_GLOBAL(uint32_t, 0x0066d814)));
            if (age >= 0xfa) {
                older = static_cast<int32_t>(static_cast<uint32_t>(age) - 0xfa);
                if (older < GP4_GLOBAL(int32_t, 0x00866e94)) {
                    found = true;
                    break;
                }
            }
        }
        ++index;
        slot += GP4_GLOBAL(uint32_t, 0x006975c4);
    } while (--count != 0);

    if (!found) {
        int32_t next = GP4_ARRAY(int32_t, 0x00679b34)[2];
        if (next > GP4_ARRAY(int32_t, 0x00679b24)[2]) {
            next = GP4_ARRAY(int32_t, 0x00679b9c)[2];
        }
        state = static_cast<uint32_t>(next);
        index = state;
        older = 0;
    }

    if (state != 3) {
        r->eflags |= 1u;
        return;
    }

    GP4_GLOBAL(uint32_t, 0x0093243c) = 0;
    GP4_GLOBAL(uint32_t, 0x00932438) = 0;
    GP4_GLOBAL(uint32_t, 0x00852d64) = 0;
    GP4_GLOBAL(uint16_t, 0x00852d68) = 0x6000;
    GP4_GLOBAL(uint32_t, 0x00852dbc) = 0;
    GP4_GLOBAL(uint32_t, 0x00852dc0) = 0;
    GP4_GLOBAL(uint32_t, 0x00852d44) = 0;
    GP4_GLOBAL(uint32_t, 0x00852d4c) = 0;
    GP4_GLOBAL(uint32_t, 0x00934e94) = 0;
    GP4_GLOBAL(uint8_t, 0x006f2c28) = 0;

    c.eax = index;
    c.ecx = count;
    c.edx = static_cast<uint32_t>(older);
    c.esi = slot;
    c.ebp = index;
    gp4::call_regs(0x00520b65, c);
    gp4::call_regs(0x005240e6, c);
    GP4_GLOBAL(uint32_t, 0x006f3adc) |= 4u;
    gp4::call_regs(0x00525270, c);
    gp4::call_regs(0x00553941, c);
    gp4::call_regs(0x0050ea5b, c);
    if (GP4_GLOBAL(uint8_t, 0x0066d7a4) == 0) {
        gp4::call_regs(0x00514dcf, c);
    }
    c.eax = 1;
    gp4::call_regs(0x00510309, c);

    uint32_t step = GP4_GLOBAL(uint32_t, 0x00866e94);
    if (GP4_GLOBAL(uint8_t, 0x00852da0) != 0) {
        step >>= 2;
    }
    step >>= 1;
    uint32_t quotient = static_cast<uint32_t>(older) / step;
    GP4_GLOBAL(uint8_t, 0x00852db8) = static_cast<uint8_t>(quotient);
    GP4_GLOBAL(uint32_t, 0x00852db4) = quotient * step + GP4_GLOBAL(uint32_t, 0x0066d814);
    r->eflags &= ~1u;
}
GP4_IMPL(0x00520f3e, ReplaySnap_RewindToOlderPeriodicSnapshot_CF, "regs(ecx:u32, edx:u32, edi:ptr[0x100]:bytes) -> (ecx, edx, cf); globals=fuzz:i32+layout=slot_00520b1b+copy_0063b814+links_0066fef0+ptrs_0066d818+ring_008943a0+records_008943a0+segw_00441e25+words_008943a0+ptr_0086850c+idx_00520b65+readout_00515187+glyph_0051d329+carbg_0066fef0+order_00418f8f+state_0040f898+engine_00413606+state_00404ed0+state_00404f33+drive_004054e6+lanes_00429fcd+state_0041242f+disp_005141b8+h4_005223fe+bits_005174cb+links_00521d6f+events_00514152+times_00513f45+carno_0066ff6c+cars_004362a9+due_0066ffb0+pair_00514584+state_00432a8b+player_0040f8d9; gfields={0x006975c4:u32{=0x3000}, 0x007a8e18:ptr[0x10000]:{*bytes, 0:u32{=0,1,3,3}, 4:u32[9000..9900], 0x3000:u32{=0,2,3,3}, 0x3004:u32[9000..9900], 0x6000:u32{=1,3}, 0x6004:u32[9000..9900], 0x9000:u32{=0,3}, 0x9004:u32[9000..9900], 0xc000:u32{=0,3}, 0xc004:u32[9000..9900]}, 0x007a8e1c:u32{=1,2}, 0x0066d814:u32{=10000}, 0x00866e94:u32{=400,1000}, 0x00852da0:u8{=0,1}, 0x0066d7a4:u8{=0,1}, 0x00679d2c:u32{=0,0x0066fef0,0x0067030c}, 0x00645950:u32{=0,1}, 0x0065e428:u32{=1,2,3,16}, 0x007ad869:u8{=0,0xff}, 0x00866ecc:u32{=0x00894500,0x00894660,0x008947c0}, 0x00891500:u32{=0x00894660,0x00894920}, 0x00866ef8:u32{=0x00894a80,0x00894be0}, 0x00891504:u32{=0x008943a0}, 0x0089441a*9/352:u16[0..3], 0x009e21ba:u16{=0,4,0xffff}, 0x006975ec*5/4:ptr[0x10100]:bytes, 0x009e239c:u16{=0,4,0xffff}, 0x009e23a0:u16{=0,4,0xffff}, 0x0073d198:i32[-300..300], 0x0066d8d0:i32[0..64], 0x00675a88*4/10:u16[0..40], 0x00675a8a*4/10:u16[0..40], 0x00679d3c*16/8:u32, 0x00679d42:u16{=0}, 0x00679d4a:u16{=0,2}, 0x00679d52:u16{=0,3}, 0x00679d5a:u16{=0,4}, 0x00679d62:u16{=0}, 0x0073d45c*2112/4:u32, 0x00948658*128/4:u32}")
