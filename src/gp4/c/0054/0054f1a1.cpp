#include <gp4/gp4.h>
#include <gp4/flags.h>

// gfields pin: empties the 0x66b2d8 record table so callee FUN_00503040 returns without
// reaching its external PeekMessageA path (leaves that callee's record branch untested).
// Menu/state-machine step: saves trackIndex into 0x838e9c, runs a setup pass, then loops on a
// byte selector from Menu_RunLoop (clamped to 0..3; jump table at 0x54f1f4: cases 0/1 exit,
// case 2 refreshes via 0x53c8af and re-asks, case 3 reloads the track record and repeats the
// whole setup). On exit: if byte 0x81e4f8 == 1, restores trackIndex from the saved copy.
// pushal/popal around the cdecl FUN_00503040 call discards its result and preserves all regs.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nTrackMap_ViewIndex.
// FUNCTION: GP4 0x0054f1a1
void __cdecl TrackSelect_RunMenuLoopWithTrackMap(gp4::Regs* r) {
    GP4_GLOBAL(uint32_t, 0x00838e9c) = GP4_GLOBAL(uint32_t, 0x007ad894);
    gp4::call_regs(0x0054f5e9, *r);
    r->eax = 0x2ff;
    gp4::call_regs(0x00527f80, *r);
restart:
    (void)gp4::cdecl_<0x00503040, int>();
    gp4::call_regs(0x0054f54b, *r);
    gp4::call_regs(0x0054f169, *r);
    r->eax &= 0xffffff00u;              // mov al, 0
    r->esi = 0x008429b0;
    gp4::call_regs(0x0054faff, *r);
    for (;;) {
        gp4::call_regs(0x0053d350, *r);
        uint32_t sel = r->eax & 0xffu;
        if (sel >= 4) sel = 3;
        if (sel < 2) break;             // cases 0 and 1 -> exit block
        if (sel == 2) {                 // case 2: esi = 0x842f40, refresh, re-ask
            r->esi = 0x00842f40;
            gp4::call_regs(0x0053c8af, *r);
            continue;
        }
        // case 3: pick record trackIndex*4 + g_nTrackMap_ViewIndex + 0x27a, then restart setup
        gp4::call_regs(0x0054fb87, *r);
        r->eax = GP4_GLOBAL(uint32_t, 0x007ad894) * 4u
               + GP4_GLOBAL(uint32_t, 0x00838e94) + 0x27au;
        gp4::call_regs(0x00527f80, *r);
        r->esi = 0x00842e56;
        gp4::call_regs(0x0053c8af, *r);
        r->eax = 0x2ff;
        gp4::call_regs(0x00527f80, *r);
        goto restart;
    }
    gp4::call_regs(0x0054fb87, *r);
    gp4::call_regs(0x0054f604, *r);
    const uint32_t flag = GP4_GLOBAL(uint8_t, 0x0081e4f8);
    r->eax = flag;
    if (flag == 1) {                    // cmp eax,1 ; je restores trackIndex
        r->ebx = GP4_GLOBAL(uint32_t, 0x00838e9c);
        GP4_GLOBAL(uint32_t, 0x007ad894) = r->ebx;
    }
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(flag, 1u));
}
GP4_IMPL(0x0054f1a1, TrackSelect_RunMenuLoopWithTrackMap, "regs() -> (eax, cf, pf, af, zf, sf, of); globals=layout=trk_007ad894; gfields={0x0066b2d8:u32{=0}}; model=0x53c8af+0x53d350+0x54faff+0x54fb87")
