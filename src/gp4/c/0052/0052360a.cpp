#include <gp4/gp4.h>

static __forceinline uint32_t Elapsed(gp4::Regs& c) {
    gp4::call_regs(0x0054e6af, c);
    c.eax >>= 8;
    return c.eax;
}

// Replay pacing: F5/F6 rewind to an older periodic snapshot and wait, F4 slow motion waits, then the jump
// keys (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052360a
void __cdecl Replay_PaceRewindSlowMotionAndJumps(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    bool rewound = false;
    if (GP4_GLOBAL(uint8_t, 0x00852d9f) != 0) {
        c.eax = GP4_GLOBAL(uint32_t, 0x00852db4);
        if (static_cast<int32_t>(c.eax) <= GP4_GLOBAL(int32_t, 0x0066d814)) {
            GP4_GLOBAL(uint32_t, 0x00679b44) = 2;
            gp4::call_regs(0x00520f3e, c);
            rewound = (c.eflags & 1u) != 0;
            if (!rewound) {
                while (static_cast<int32_t>(Elapsed(c)) < 0x18) {
                }
            }
        }
    }
    if (!rewound && GP4_GLOBAL(uint8_t, 0x00852da0) != 0) {
        c.eax = GP4_GLOBAL(uint32_t, 0x00852db4);
        if (static_cast<int32_t>(c.eax) <= GP4_GLOBAL(int32_t, 0x0066d814)) {
            GP4_GLOBAL(uint32_t, 0x00679b44) = 2;
            gp4::call_regs(0x00520f3e, c);
            rewound = (c.eflags & 1u) != 0;
        }
        if (!rewound) {
            int32_t wait;
            do {
                Elapsed(c);
                c.ebx = static_cast<uint32_t>(static_cast<uint8_t>(0x10 - GP4_GLOBAL(uint8_t, 0x00852db8))) << 1;
                wait = static_cast<int32_t>(c.ebx);
            } while (static_cast<int32_t>(c.eax) < wait);
        }
    }
    if (GP4_GLOBAL(uint8_t, 0x00852da3) != 0) {
        while (static_cast<int32_t>(Elapsed(c)) < 0x1c) {
        }
    }
    gp4::call_regs(0x00520e71, c);
    *r = c;
}
GP4_IMPL(0x0052360a, Replay_PaceRewindSlowMotionAndJumps, "regs(eax:u32, ecx:u32, edx:u32, edi:ptr[0x100]:bytes) -> (ecx, edx); globals=fuzz:i32+layout=slot_00520b1b+copy_0063b814+links_0066fef0+ptrs_0066d818+ring_008943a0+records_008943a0+segw_00441e25+words_008943a0+ptr_0086850c+idx_00520b65+readout_00515187+glyph_0051d329+carbg_0066fef0+order_00418f8f+state_0040f898+engine_00413606+state_00404ed0+state_00404f33+drive_004054e6+lanes_00429fcd+state_0041242f+disp_005141b8+h4_005223fe+bits_005174cb+links_00521d6f+events_00514152+times_00513f45+carno_0066ff6c+cars_004362a9+due_0066ffb0+pair_00514584+state_00432a8b+player_0040f8d9; gfields={0x006975c4:u32{=0x3000}, 0x007a8e18:ptr[0x10000]:{*bytes, 0:u32{=0,1,3,3}, 4:u32[9000..9900], 0x3000:u32{=0,2,3,3}, 0x3004:u32[9000..9900], 0x6000:u32{=1,3}, 0x6004:u32[9000..9900], 0x9000:u32{=0,3}, 0x9004:u32[9000..9900], 0xc000:u32{=0,3}, 0xc004:u32[9000..9900]}, 0x007a8e1c:u32{=1,2}, 0x0066d814:u32{=10000}, 0x00866e94:u32{=400,1000}, 0x00852da0:u8{=0,1}, 0x0066d7a4:u8{=0,1}, 0x00679d2c:u32{=0,0x0066fef0,0x0067030c}, 0x00645950:u32{=0,1}, 0x0065e428:u32{=1,2,3,16}, 0x007ad869:u8{=0,0xff}, 0x00866ecc:u32{=0x00894500,0x00894660,0x008947c0}, 0x00891500:u32{=0x00894660,0x00894920}, 0x00866ef8:u32{=0x00894a80,0x00894be0}, 0x00891504:u32{=0x008943a0}, 0x0089441a*9/352:u16[0..3], 0x009e21ba:u16{=0,4,0xffff}, 0x006975ec*5/4:ptr[0x10100]:bytes, 0x009e239c:u16{=0,4,0xffff}, 0x009e23a0:u16{=0,4,0xffff}, 0x0073d198:i32[-300..300], 0x0066d8d0:i32[0..64], 0x00675a88*4/10:u16[0..40], 0x00675a8a*4/10:u16[0..40], 0x00679d3c*16/8:u32, 0x00679d42:u16{=0}, 0x00679d4a:u16{=0,2}, 0x00679d52:u16{=0,3}, 0x00679d5a:u16{=0,4}, 0x00679d62:u16{=0}, 0x0073d45c*2112/4:u32, 0x00948658*128/4:u32, 0x007c2e82:u8{=0,1}, 0x00852d8c:u8{=0,1}, 0x00852d9c:u8{=1,1,2}, 0x00852d9b:u8{=1,1,0,2}, 0x00679b08:u32{=0,2000,10000,30000}, 0x00852d9f:u8{=0,1}, 0x00852da3:u8{=0,1}, 0x00852db4:u32{=0,9999,10000,20000}, 0x00852db8:u8{=0,4,15,16}}")
