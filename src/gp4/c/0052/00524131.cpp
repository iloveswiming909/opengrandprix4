#include <gp4/gp4.h>

// Starting a replay from live play: resets the display state, remembers the live time, saves the live state
// and loads a replay snapshot according to the rewind keys. All registers are preserved (pushal/popal).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00524131
void __cdecl Replay_StartFromLive_BackupLiveState(gp4::Regs* r) {
    GP4_GLOBAL(uint8_t, 0x00679b4e) = 0;
    GP4_GLOBAL(uint32_t, 0x00865c14) = 0;
    GP4_GLOBAL(uint8_t, 0x00852d8c) = 0x80;
    GP4_GLOBAL(uint32_t, 0x00852d64) = 0;
    GP4_GLOBAL(uint16_t, 0x00852d68) = 0x6000;
    GP4_GLOBAL(uint32_t, 0x00852dbc) = 0;
    GP4_GLOBAL(uint32_t, 0x00852dc0) = 0;
    GP4_GLOBAL(uint32_t, 0x00852d44) = 0;
    GP4_GLOBAL(uint32_t, 0x00852d4c) = 0;
    GP4_GLOBAL(uint32_t, 0x00934e94) = 0;
    GP4_GLOBAL(uint8_t, 0x006f2c28) = 0;
    GP4_GLOBAL(uint32_t, 0x00679b08) = GP4_GLOBAL(uint32_t, 0x0066d814);

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.edx = 3;
    c.eax = GP4_ARRAY(uint32_t, 0x00679b9c)[3];
    gp4::call_regs(0x00520b1b, c);
    gp4::call_regs(0x00520cf4, c);
    if (GP4_GLOBAL(uint8_t, 0x00852d8e) != 0) {
        if (GP4_GLOBAL(uint8_t, 0x00852da0) != 0 || GP4_GLOBAL(uint8_t, 0x00852d9f) != 0) {
            gp4::call_regs(0x00520f3e, c);
            return;
        }
        if (GP4_GLOBAL(uint8_t, 0x00852da2) == 0) {
            gp4::call_regs(0x0052109b, c);
            return;
        }
    }
    gp4::call_regs(0x00520be3, c);
    gp4::call_regs(0x00525270, c);
}
GP4_IMPL(0x00524131, Replay_StartFromLive_BackupLiveState, "regs(eax:u32, ecx:u32, edx:u32, edi:ptr[0x100]:bytes) -> (eax, ecx, edx); globals=fuzz:i32+layout=slot_00520b1b+copy_0063b814+links_0066fef0+ptrs_0066d818+ring_008943a0+records_008943a0+segw_00441e25+words_008943a0+ptr_0086850c+idx_00520b65+idx_00520be3+rows_00520584+readout_00515187+glyph_0051d329+carbg_0066fef0+order_00418f8f+state_0040f898+engine_00413606+state_00404ed0+state_00404f33+drive_004054e6+lanes_00429fcd+state_0041242f+disp_005141b8+h4_005223fe+bits_005174cb+links_00521d6f+events_00514152+times_00513f45+carno_0066ff6c+cars_004362a9+due_0066ffb0+pair_00514584+state_00432a8b+player_0040f8d9; gfields={0x006975c4:u32{=0x3000}, 0x007a8e18:ptr[0x10000]:{*bytes, 0:u32{=0,1,3,3}, 4:u32[9000..9900], 0x3000:u32{=0,2,3,3}, 0x3004:u32[9000..9900], 0x6000:u32{=1,3}, 0x6004:u32[9000..9900], 0x9000:u32{=0,3}, 0x9004:u32[9000..9900], 0xc000:u32{=0,3}, 0xc004:u32[9000..9900]}, 0x007a8e1c:u32{=1,2}, 0x0066d814:u32{=10000}, 0x00866e94:u32{=400,1000}, 0x00852da0:u8{=0,0,1}, 0x0066d7a4:u8{=0,1}, 0x00679d2c:u32{=0,0x0066fef0,0x0067030c}, 0x00645950:u32{=0,1}, 0x0065e428:u32{=1,2,3,16}, 0x007ad869:u8{=0,0xff}, 0x00866ecc:u32{=0x00894500,0x00894660,0x008947c0}, 0x00891500:u32{=0x00894660,0x00894920}, 0x00866ef8:u32{=0x00894a80,0x00894be0}, 0x00891504:u32{=0x008943a0}, 0x0089441a*9/352:u16[0..3], 0x009e21ba:u16{=0,4,0xffff}, 0x006975ec*5/4:ptr[0x10100]:bytes, 0x009e239c:u16{=0,4,0xffff}, 0x009e23a0:u16{=0,4,0xffff}, 0x0073d198:i32[-300..300], 0x0066d8d0:i32[0..64], 0x00675a88*4/10:u16[0..40], 0x00675a8a*4/10:u16[0..40], 0x00679d3c*16/8:u32, 0x00679d42:u16{=0}, 0x00679d4a:u16{=0,2}, 0x00679d52:u16{=0,3}, 0x00679d5a:u16{=0,4}, 0x00679d62:u16{=0}, 0x0073d45c*2112/4:u32, 0x00948658*128/4:u32, 0x007c2e82:u8{=0,1}, 0x00852d8e:u8{=0,1}, 0x00852d9f:u8{=0,0,1}, 0x00852da2:u8{=0,1}}")
