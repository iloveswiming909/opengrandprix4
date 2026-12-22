#include <gp4/gp4.h>

#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int32_t, 0x0065e428)
#define g_dwTyreMarks_MainWindowCentreSegPtr GP4_GLOBAL(uint32_t, 0x0073d1c0)
#define g_dwTyreMarks_PitWindowCentrePos GP4_GLOBAL(uint32_t, 0x0073d1c4)
#define g_dwTyreMarks_SegRecordsMainEndPtr GP4_GLOBAL(uint32_t, 0x0073d20c)
#define g_dwTyreMarks_SegRecordsPitEndPtr GP4_GLOBAL(uint32_t, 0x0073d210)
#define g_bTyreMarks_BankIsPitLane GP4_GLOBAL(uint8_t, 0x0073d241)
#define g_dwTyreMarks_RefreshCursorMainSegPtr GP4_GLOBAL(uint32_t, 0x0073d248)
#define g_dwTyreMarks_RefreshCursorPitSegPtr GP4_GLOBAL(uint32_t, 0x0073d24c)
#define g_bGfx_D3DModeFlag_AlwaysFF GP4_GLOBAL(uint8_t, 0x007ad869)
#define g_dwTrackSeg_MainLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ecc)
#define g_dwTrackSeg_PitLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ef8)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_dwTrackSeg_MainFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891504)
#define g_abTyreMarks_RenderGroupValid_Main GP4_ARRAY(uint8_t, 0x00a676c0)
#define g_abTyreMarks_RenderGroupValid_PitA GP4_ARRAY(uint8_t, 0x00a6782c)
#define g_abTyreMarks_RenderGroupValid_PitB GP4_ARRAY(uint8_t, 0x00a6784c)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)

// Rebuilds one segment's tyre-mark record: resets the current view's near and middle rows,
// marks its render group invalid and runs the record rebuild.
// Returns the address of the record's 0x40-byte slot.
static __forceinline uint32_t RebuildSegment(const gp4::Regs* r, uint32_t seg) {
    uint8_t* p = reinterpret_cast<uint8_t*>(seg);
    const uint32_t slot = *reinterpret_cast<uint16_t*>(p + 0x7a);
    *reinterpret_cast<uint16_t*>(p + 0x88) = 0xffff;
    if (currentView == 1) {
        *reinterpret_cast<uint16_t*>(p + 0x9c) = 0xffff;
    } else {
        *reinterpret_cast<uint16_t*>(p + 0x138) = 0xffff;
    }
    if (seg >= g_dwTrackSeg_PitFirstSegPtr) {
        const int32_t group = static_cast<int32_t>((seg - g_dwTrackSeg_PitFirstSegPtr) / 0x160u)
                              / g_nTrackRender_SegsPerGroup;
        g_abTyreMarks_RenderGroupValid_PitA[group] = 0;
        g_abTyreMarks_RenderGroupValid_PitB[group] = 0;
    } else {
        const int32_t group = static_cast<int32_t>((seg - g_dwTrackSeg_MainFirstSegPtr) / 0x160u)
                              / g_nTrackRender_SegsPerGroup;
        g_abTyreMarks_RenderGroupValid_Main[group] = 0;
    }
    const uint32_t record = 0x0073d45cu + (slot << 6);
    gp4::Regs c = *r;
    c.ebx = seg;
    c.edi = record;
    gp4::call_regs(0x0050e4c4, c);
    return record;
}

// Rebuilds all tyre-mark segment records (main track, then pit lane), stores the record end
// pointers and resets the refresh cursors and window centres (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050ea5b
void __cdecl TyreMarks_RebuildAllSegRecordsAndResetWindows(gp4::Regs* r) {
    g_bTyreMarks_BankIsPitLane = 0;
    uint32_t seg = 0x008943a0u;
    g_dwTyreMarks_RefreshCursorMainSegPtr = seg;
    uint32_t record;
    do {
        record = RebuildSegment(r, seg);
        seg += 0x160;
    } while (seg != g_dwTrackSeg_MainLastSegPtr);
    g_dwTyreMarks_SegRecordsMainEndPtr = record + 0x40;

    g_bTyreMarks_BankIsPitLane = 0xff;
    seg = g_dwTrackSeg_PitFirstSegPtr;
    g_dwTyreMarks_RefreshCursorPitSegPtr = seg;
    do {
        record = RebuildSegment(r, seg);
        seg += 0x160;
    } while (seg != g_dwTrackSeg_PitLastSegPtr);
    g_dwTyreMarks_SegRecordsPitEndPtr = record + 0x40;

    g_dwTyreMarks_MainWindowCentreSegPtr = 0xffffffffu;
    g_dwTyreMarks_PitWindowCentrePos = 0xffffffffu;
    if (g_bGfx_D3DModeFlag_AlwaysFF != 0) {
        g_dwBridgeVar_878 = 0x007738dc;
        g_dwBridgeVar_87C = 0x00783adc;
        g_dwBridgeVar_880 = 0x00787cdc;
        gp4::cdecl_<0x004a9f60, int>();
    }
}
GP4_IMPL(0x0050ea5b, TyreMarks_RebuildAllSegRecordsAndResetWindows, "regs() -> (); globals=fuzz:i32; gfields={0x00645950:u32{=0,1}, 0x0065e428:u32{=1,2,3,16}, 0x007ad869:u8{=0,0xff}, 0x00866ecc:u32{=0x00894500,0x00894660,0x008947c0,0x00894920,0x00894a80}, 0x00891500:u32{=0x00894660,0x00894920}, 0x00866ef8:u32{=0x00894a80,0x00894be0,0x00894ea0}, 0x00891504:u32{=0x008943a0}, 0x0089441a*9/352:u16[0..3], 0x009e21ba:u16{=0,4,0xffff}, 0x006975ec*5/4:ptr[0x10100]:bytes, 0x009e239c:u16{=0,4,0xffff}, 0x009e23a0:u16{=0,4,0xffff}, 0x0073d198:i32[-300..300], 0x0066d8d0:i32[0..64], 0x00675a88*4/10:u16[0..40], 0x00675a8a*4/10:u16[0..40], 0x00679d3c*16/8:u32, 0x00679d42:u16{=0}, 0x00679d4a:u16{=0,2}, 0x00679d52:u16{=0,3}, 0x00679d5a:u16{=0,4}, 0x00679d62:u16{=0}, 0x0073d45c*2112/4:u32, 0x00948658*128/4:u32}")
