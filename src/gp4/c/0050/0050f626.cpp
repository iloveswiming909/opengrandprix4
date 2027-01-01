#include <gp4/gp4.h>

#define g_dwTyreMarks_RefreshCursorMainSegPtr GP4_GLOBAL(uint32_t, 0x0073d248)
#define g_dwTyreMarks_RefreshCursorPitSegPtr GP4_GLOBAL(uint32_t, 0x0073d24c)
#define g_dwTrackSeg_MainLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ecc)
#define g_dwTrackSeg_PitLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ef8)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_abTrackSeg_Main_0x160each GP4_ARRAY(uint8_t, 0x008943a0)
#define g_nTyreMarks_RefreshScanSegsMain GP4_GLOBAL(uint32_t, 0x00948648)
#define g_nTyreMarks_RefreshMaxRebuildsMain GP4_GLOBAL(uint32_t, 0x0094864c)
#define g_nTyreMarks_RefreshScanSegsPit GP4_GLOBAL(uint32_t, 0x00948650)
#define g_nTyreMarks_RefreshMaxRebuildsPit GP4_GLOBAL(uint32_t, 0x00948654)

// Size of one track segment record.
static const uint32_t kSegSize = 0x160;

// Rebuilds the segment in ebx when it has change bits. True when that was the last rebuild
// allowed (edx counts them down).
static bool RebuildIfDirty(gp4::Regs* st) {
    if (reinterpret_cast<const uint8_t*>(st->ebx)[0x9f] == 0) {
        return false;
    }
    gp4::call_regs(0x0050f6b2, *st);    // TyreMarks_RebuildDirtyRowsOfSeg_EBX
    st->edx--;
    return st->edx == 0;
}

static void RefreshMain(gp4::Regs* st) {
    st->eflags &= ~1u;    // CF = 0: the banks of the main track
    gp4::call_regs(0x0050f924, *st);    // TyreMarks_SelectBankPtrsForView_CF
    st->ebx = g_dwTyreMarks_RefreshCursorMainSegPtr;
    st->ecx = g_nTyreMarks_RefreshScanSegsMain;
    st->edx = g_nTyreMarks_RefreshMaxRebuildsMain;
    do {
        if (RebuildIfDirty(st)) {
            return;    // the cursor is not stored: the next scan starts at the old one again
        }
        st->ebx += kSegSize;
        if (st->ebx >= g_dwTrackSeg_MainLastSegPtr) {
            st->ebx = reinterpret_cast<uint32_t>(&g_abTrackSeg_Main_0x160each[0]);
        }
    } while (--st->ecx != 0);
    g_dwTyreMarks_RefreshCursorMainSegPtr = st->ebx;
}

static void RefreshPit(gp4::Regs* st) {
    st->eflags |= 1u;    // CF = 1: the banks of the pit lane
    gp4::call_regs(0x0050f924, *st);    // TyreMarks_SelectBankPtrsForView_CF
    st->ebx = g_dwTyreMarks_RefreshCursorPitSegPtr;
    st->ecx = g_nTyreMarks_RefreshScanSegsPit;
    st->edx = g_nTyreMarks_RefreshMaxRebuildsPit;
    do {
        if (RebuildIfDirty(st)) {
            return;
        }
        st->ebx += kSegSize;
        if (st->ebx >= g_dwTrackSeg_PitLastSegPtr) {
            st->ebx = g_dwTrackSeg_PitFirstSegPtr;
        }
    } while (--st->ecx != 0);
    g_dwTyreMarks_RefreshCursorPitSegPtr = st->ebx;
}

// Rebuilds the tyre mark rows of changed segments a few at a time: goes round the main track and
// the pit lane from their cursors, looks at a limited number of segments and stops at a limited
// number of rebuilds. Every general register is preserved (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): the g_* above.
// FUNCTION: GP4 0x0050f626
void __cdecl TyreMarks_RefreshDirtySegs_MainAndPit(gp4::Regs* r) {
    gp4::Regs st = *r;
    RefreshMain(&st);
    RefreshPit(&st);
}
GP4_IMPL(0x0050f626, TyreMarks_RefreshDirtySegs_MainAndPit, "regs(ecx:u32, edx:u32) -> (ecx, edx); comfail=off; wall=1800; gfields={0x0073d248:u32{=0x008943a0,0x00894500,0x00894a80,0x00895160,0x008956e0,0x00895840}, 0x0073d24c:u32{=0x008959a0,0x00895b00,0x00895dc0,0x008961e0,0x00896340}, 0x00948648:u32{=1,2,5,16}, 0x0094864c:u32{=1,1,2}, 0x00948650:u32{=1,2,5,8}, 0x00948654:u32{=1,1,2}, 0x00645950:u32{=0,1,1,2}, 0x00a53ad0:u32{=0,0,0,1}, 0x0073d1d8:u32{=0,1,0xf,0x10,0x11,0x100,0x1ff}, 0x007ad894:u32{=0,9}, 0x008943a0*4096/2:i16[-3000..3000], 0x008963a0*128/2:i16[-3000..3000], 0x008943a4*24/0x160:i16[-60..60], 0x008943a8*24/0x160:i16[-60..60], 0x0089441a*24/0x160:u16[0..32], 0x00894438*24/0x160:u32{=0}, 0x00894428*24/0x160:u16{=0,1,5,0xffff}, 0x0089442a*24/0x160:u16{=0,1,0x10,0x11,0x20,0x100,0x1ff,0xffff}, 0x0089443c*24/0x160:u16{=0,1,5,0x1f,0xffff}, 0x008944d8*24/0x160:u16{=0,1,5,0x1f,0xffff}, 0x008944de*24/0x160:u16{=0,1,0x10,0x11,0x20,0x100,0x1ff,0xffff}, 0x0089443f*24/0x160:u8{=0,0,0,0,0,0,0,0,1,2,3,4,5,6,7,8,0xf,0xff}, 0x00891504:u32{=0x008943a0}, 0x00866ecc:u32{=0x008959a0}, 0x00866ec4:u32{=0x1600}, 0x00891500:u32{=0x008959a0}, 0x00866ef8:u32{=0x008964a0}, 0x0073d20c:u32{=0x0073d85c}, 0x0073d210:u32{=0x0073dc9c}, 0x0073d198:i32[-300..300], 0x0073d45c*528/4:u32, 0x0094ac00*256/4:u32, 0x0094b000*4096/1:u8, 0x009e21b6:u16{=0xffff}, 0x009e21ba:u16{=0xffff}, 0x009e21c2:u16{=0xffff}, 0x009e2398:u16{=0xffff}, 0x009e239a:u16{=0xffff}, 0x009e239c:u16{=0xffff}, 0x009e239e:u16{=0xffff},0x009e23a0:u16{=0xffff}, 0x009e23a2:u16{=0xffff}, 0x0066d8d0:u32{=0,1,0x1f40,0x2000,0x270e,0x270f,0x2710}, 0x00675a88*48/10:u16{=0,0,0x1388,0x2000,0x270e}, 0x00675a8a*48/10:u16{=0x1388,0x2000,0x270e}, 0x00948658*128/4:u32, 0x007ad869:u8{=0,0xff}, 0x0064594c:i32{=1,1,2}, 0x0065d7e8*894/4:i32[0..7], 0x0065e428:u32{=2,3,10,16}, 0x00a64f24:u8{=0,1}, 0x00a64f25:u8{=0,1}, 0x00a64f26:u8{=0,1}, 0x00a60718*26/4:u32{=0x20000000,0x20001000}, 0x00a64798*26/4:u32{=0x20000000,0x20001000}, 0x00a4dc28:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0x400]:{0x38*12/0x4c:ptr[16]:com=IDirect3DTexture8, 0x14*12/0x4c:u32{=0x1a,0}}}}}")
