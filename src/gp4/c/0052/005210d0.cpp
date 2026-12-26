#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bView_Mode GP4_GLOBAL(uint8_t, 0x0066d7a4)
#define g_nReplay_LiveTimeAtEntry GP4_GLOBAL(uint32_t, 0x00679b08)
#define g_nReplaySnap_SelectedCategory GP4_GLOBAL(uint32_t, 0x00679b44)
#define g_anReplaySnap_CatStartIdx GP4_ARRAY(const int32_t, 0x00679b9c)
#define g_dwReplaySnap_SlotSize GP4_GLOBAL(uint32_t, 0x006975c4)
#define g_bSaveFlag_2c28 GP4_GLOBAL(uint8_t, 0x006f2c28)
#define g_dwTrackCam_ModeFlags GP4_GLOBAL(uint32_t, 0x006f3adc)
#define g_dwReplaySnap_PoolBase GP4_GLOBAL(uint32_t, 0x007a8e18)
#define g_nReplaySnap_PeriodicSlotCount GP4_GLOBAL(uint32_t, 0x007a8e1c)
#define g_nHudMsg_FastestLapShowUntil GP4_GLOBAL(uint32_t, 0x00852d44)
#define g_nFlagLamps_NextToggleTime GP4_GLOBAL(uint32_t, 0x00852d4c)
#define g_dwHudMsg_ActiveBits GP4_GLOBAL(uint32_t, 0x00852d64)
#define g_wHudMsg_ClearAllShiftReg GP4_GLOBAL(uint16_t, 0x00852d68)
#define g_nReplayJump_TargetMsBeforeLive GP4_GLOBAL(uint32_t, 0x00852da8)
#define g_nReplayJump_BestDiff GP4_GLOBAL(uint32_t, 0x00852dac)
#define g_nReplayJump_BestSlotIdx GP4_GLOBAL(uint32_t, 0x00852db0)
#define g_nChaseCam_HoldSwingUntilTime GP4_GLOBAL(uint32_t, 0x00852dbc)
#define g_nChaseCam_Unknown85dc0 GP4_GLOBAL(uint32_t, 0x00852dc0)
#define g_nFrameAvg_FrameTimeSum_fx16 GP4_GLOBAL(uint32_t, 0x00932438)
#define g_nFrameAvg_FrameCount GP4_GLOBAL(uint32_t, 0x0093243c)
#define g_nReplay_Unknown934e94 GP4_GLOBAL(uint32_t, 0x00934e94)

// The original reads the third entry (edx = 2) of the lower-bound table 0x679b9c; the compiler would
// fold [edx*4 + base] into an absolute address and hide the table base.
static __declspec(noinline) int32_t tableEntry(const int32_t* base, int32_t index) {
    return base[index];
}

// Selects the periodic replay snapshot row nearest to g_nReplayJump_TargetMsBeforeLive and, when the
// chosen row is tagged 3, resets the live state and restores it. pushal/popal give back every
// register; CF reports whether a row was selected (the other flags are the last writer's).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp)
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x005210d0
void __cdecl ReplaySnap_LoadPeriodicNearestToTarget_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    g_nReplaySnap_SelectedCategory = 2u;
    c.esi = g_dwReplaySnap_PoolBase;
    c.edx = 2u;
    c.eax = static_cast<uint32_t>(tableEntry(g_anReplaySnap_CatStartIdx, 2));
    c.ebp = c.eax;
    {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(c.eax)) *
                                static_cast<int32_t>(g_dwReplaySnap_SlotSize);
        c.eax = static_cast<uint32_t>(product);
        c.edx = static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32);
    }
    c.esi += c.eax;
    g_nReplayJump_BestDiff = 0x7fffffffu;
    g_nReplayJump_BestSlotIdx = 0xffffffffu;
    c.ecx = g_nReplaySnap_PeriodicSlotCount;

    for (;;) {
        c.eax = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(c.esi));
        if (c.eax != 1u && c.eax != 2u) {
            c.edx = GP4_FIELD(uint32_t, c.esi, 4);
            c.edx -= g_nReplay_LiveTimeAtEntry;
            if (static_cast<int32_t>(c.edx) < 0) {
                c.edx = 0u - c.edx;
            }
            c.edx -= g_nReplayJump_TargetMsBeforeLive;
            if (static_cast<int32_t>(c.edx) < 0) {
                c.edx = 0u - c.edx;
            }
            if (static_cast<int32_t>(c.edx) <= static_cast<int32_t>(g_nReplayJump_BestDiff)) {
                g_nReplayJump_BestDiff = c.edx;
                g_nReplayJump_BestSlotIdx = c.ebp;
            }
        }
        c.ebp += 1u;
        c.esi += g_dwReplaySnap_SlotSize;
        c.ecx -= 1u;
        if (c.ecx == 0u) {
            break;
        }
    }

    c.esi = g_dwReplaySnap_PoolBase;
    c.eax = g_nReplayJump_BestSlotIdx;
    c.ebp = c.eax;
    if (c.eax == 0xffffffffu) {
        r->eflags = gp4::flags::merge(r->eflags,
            gp4::flags::sub32(c.eax, 0xffffffffu) | gp4::flags::CF);
        return;
    }
    {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(c.eax)) *
                                static_cast<int32_t>(g_dwReplaySnap_SlotSize);
        c.eax = static_cast<uint32_t>(product);
        c.edx = static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32);
    }
    c.esi += c.eax;
    c.eax = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(c.esi));
    if (c.eax != 3u) {
        r->eflags = gp4::flags::merge(r->eflags,
            gp4::flags::sub32(c.eax, 3u) | gp4::flags::CF);
        return;
    }
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 3u));
    gp4::call_regs(0x005188bc, c);

    c.eax = c.ebp;
    g_nFrameAvg_FrameCount = 0u;
    g_nFrameAvg_FrameTimeSum_fx16 = 0u;
    g_dwHudMsg_ActiveBits = 0u;
    g_wHudMsg_ClearAllShiftReg = 0x6000u;
    g_nChaseCam_HoldSwingUntilTime = 0u;
    g_nChaseCam_Unknown85dc0 = 0u;
    g_nHudMsg_FastestLapShowUntil = 0u;
    g_nFlagLamps_NextToggleTime = 0u;
    g_nReplay_Unknown934e94 = 0u;
    g_bSaveFlag_2c28 = 0u;

    gp4::call_regs(0x00520b65, c);
    gp4::call_regs(0x005240e6, c);

    g_dwTrackCam_ModeFlags |= 4u;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(g_dwTrackCam_ModeFlags));

    gp4::call_regs(0x00525270, c);
    gp4::call_regs(0x00553941, c);
    gp4::call_regs(0x0050ea5b, c);
    gp4::call_regs(0x00518479, c);

    const uint32_t viewMode = g_bView_Mode;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(viewMode));
    if (viewMode == 0u) {
        gp4::call_regs(0x00514dcf, c);
    }

    c.eax = 1u;
    gp4::call_regs(0x00510309, c);

    r->eflags = gp4::flags::merge(r->eflags, c.eflags & ~gp4::flags::CF);
}
GP4_IMPL(0x005210d0, ReplaySnap_LoadPeriodicNearestToTarget_CF, "regs(edi:u32) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=slot_00520b1b+copy_0063b814+links_0066fef0+ptrs_0066d818+ring_008943a0+records_008943a0+segw_00441e25+words_008943a0+ptr_0086850c+idx_00520b65+rows_00520c5b; gfields={0x00645950:u32{=0,1}, 0x0065e428:u32{=1,2,3,16}, 0x007ad869:u8{=0,0xff}, 0x00866ecc:u32{=0x00894500,0x00894660,0x008947c0,0x00894920,0x00894a80}, 0x00891500:u32{=0x00894660,0x00894920}, 0x00866ef8:u32{=0x00894a80,0x00894be0,0x00894ea0}, 0x00891504:u32{=0x008943a0}, 0x0089441a*9/352:u16[0..3], 0x009e21ba:u16{=0,4,0xffff}, 0x006975ec*5/4:ptr[0x10100]:bytes, 0x009e239c:u16{=0,4,0xffff}, 0x009e23a0:u16{=0,4,0xffff}, 0x0073d198:i32[-300..300], 0x0066d8d0:i32[0..64], 0x00675a88*4/10:u16[0..40], 0x00675a8a*4/10:u16[0..40], 0x00679d3c*16/8:u32, 0x00679d42:u16{=0}, 0x00679d4a:u16{=0,2}, 0x00679d52:u16{=0,3}, 0x00679d5a:u16{=0,4}, 0x00679d62:u16{=0}, 0x0073d45c*2112/4:u32, 0x00948658*128/4:u32, 0x0066d7a4:u8{=0,1}, 0x00679d2c:u32{=0}, 0x006f2c28:u8{=0,0xff}, 0x00852d68:u16{=0,0x6000}, 0x0088f6e1:u8{=0,1}, 0x007ad868:u8{=0,1}, 0x00b1d3dc:u32{=0}}")
