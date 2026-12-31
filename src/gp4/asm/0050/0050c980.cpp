#include <gp4/gp4.h>

#define g_nView_Count GP4_GLOBAL(int32_t, 0x0064594c)
#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int32_t, 0x0065e428)
#define g_bGfx_D3DModeFlag_AlwaysFF GP4_GLOBAL(uint8_t, 0x007ad869)
#define g_dwTrackSeg_MainLastSegOffsetFromBase GP4_GLOBAL(uint32_t, 0x00866ec4)
#define g_dwTrackSeg_MainLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ecc)
#define g_dwTrackSeg_PitLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ef8)
#define g_anChaseCam_PivotOffsetWorld_3 GP4_GLOBAL(int32_t, 0x008754ac)
#define DAT_008754b4 GP4_GLOBAL(int32_t, 0x008754b4)
#define g_bGameFlow_In3DRace GP4_GLOBAL(uint8_t, 0x0088fdd7)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_dwTrackSeg_MainFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891504)
#define g_nTyreMarkPath_RemainDX GP4_GLOBAL(int32_t, 0x00967970)
#define g_nTyreMarkPath_RemainDY GP4_GLOBAL(int32_t, 0x00967974)
#define g_nTyreMarkPath_PieceX0 GP4_GLOBAL(int32_t, 0x00967978)
#define g_nTyreMarkPath_PieceY0 GP4_GLOBAL(int32_t, 0x0096797c)
#define g_nTyreMarkPath_PieceX1 GP4_GLOBAL(int32_t, 0x00967980)
#define g_nTyreMarkPath_PieceY1 GP4_GLOBAL(int32_t, 0x00967984)
#define g_nTyreMarkPath_StartWorldX GP4_GLOBAL(int32_t, 0x00967988)
#define g_nTyreMarkPath_StartWorldZ GP4_GLOBAL(int32_t, 0x0096798c)
#define g_nTyreMarkPath_EndWorldX GP4_GLOBAL(int32_t, 0x00967990)
#define g_nTyreMarkPath_EndWorldZ GP4_GLOBAL(int32_t, 0x00967994)
#define g_dwView_SecondViewActive GP4_GLOBAL(uint32_t, 0x00a53ad0)
#define g_abTyreMarks_RenderGroupValid_Main GP4_ARRAY(uint8_t, 0x00a676c0)
#define g_abTyreMarks_RenderGroupValid_PitA GP4_ARRAY(uint8_t, 0x00a6782c)
#define g_abTyreMarks_RenderGroupValid_PitB GP4_ARRAY(uint8_t, 0x00a6784c)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define g_bTyreMarksBridge_RowIsPitLane GP4_GLOBAL(uint8_t, 0x00a709fa)

// Size of one track segment record.
static const uint32_t kSegSize = 0x160;
// A segment is 0x2000 long and 0x10000 wide in the path's row / column coordinates.
static const int32_t kSegRows = 0x2000;

static uint16_t RowSlot(uint32_t seg, uint32_t offset) {
    return *reinterpret_cast<const uint16_t*>(seg + offset);
}

// True when the longer side of the path left to paint is shorter than one texel.
static bool RemainderIsShort() {
    int32_t dx = g_nTyreMarkPath_RemainDX;
    int32_t dy = g_nTyreMarkPath_RemainDY;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return (dx >= dy ? dx : dy) < 0x100;
}

// value * numerator / denominator in 2.14 fixed point; a zero denominator counts as 1.
static int32_t ScaleQ14(int32_t value, int32_t numerator, int32_t denominator) {
    if (denominator == 0) {
        denominator = 1;
    }
    const int32_t ratio = static_cast<int32_t>(static_cast<uint32_t>(numerator) << 14) / denominator;
    return static_cast<int32_t>((static_cast<int64_t>(ratio) * value) >> 14);
}

static int32_t Clamp(int32_t value, int32_t high) {
    if (value > high) {
        value = high;
    }
    return value < 0 ? 0 : value;
}

// Posts a painted row to the Direct3D texture bridge: marks the segment's render group as out of
// date and uploads the row (kind 2 far, 1 middle, 0 near). The caller's registers are kept.
static void UploadRow(const gp4::Regs* r, uint32_t seg, uint32_t slot, uint32_t slotToBankPtr, uint32_t kind) {
    if (seg >= g_dwTrackSeg_PitFirstSegPtr) {
        const int32_t group = static_cast<int32_t>((seg - g_dwTrackSeg_PitFirstSegPtr) / kSegSize)
                              / g_nTrackRender_SegsPerGroup;
        g_abTyreMarks_RenderGroupValid_PitA[group] = 0;
        g_abTyreMarks_RenderGroupValid_PitB[group] = 0;
    } else {
        const int32_t group = static_cast<int32_t>((seg - g_dwTrackSeg_MainFirstSegPtr) / kSegSize)
                              / g_nTrackRender_SegsPerGroup;
        g_abTyreMarks_RenderGroupValid_Main[group] = 0;
    }
    g_bTyreMarksBridge_RowIsPitLane = seg >= g_dwTrackSeg_PitFirstSegPtr ? 1 : 0;
    g_dwBridgeVar_87C = slot;
    gp4::Regs st = *r;
    st.eax = slot;
    st.ebx = seg;
    gp4::call_regs(slotToBankPtr, st);
    g_dwBridgeVar_878 = st.eax;
    g_dwBridgeVar_880 = kind;
    gp4::cdecl_<0x004a6130, int>();
}

// Paints the piece packed in eax into the segment's record and into those of the current view's far,
// middle and near rows that exist; a missing row also stops the finer ones.
static void PaintPiece(gp4::Regs* st) {
    const uint32_t seg = st->edi;
    gp4::call_regs(0x0050c30a, *st);    // TyreMarks_DrawLineIntoSegRecord_EDI

    if (RowSlot(seg, currentView == 1 ? 0x8a : 0x13e) == 0xffffu) {
        return;
    }
    gp4::call_regs(0x0050c3ea, *st);    // TyreMarks_DrawLineIntoFarRow_EDI
    if (g_bGfx_D3DModeFlag_AlwaysFF != 0) {
        UploadRow(st, seg, RowSlot(seg, currentView == 1 ? 0x8a : 0x13e), 0x0050bfe4, 2);
    }

    if (RowSlot(seg, currentView == 1 ? 0x9c : 0x138) == 0xffffu) {
        return;
    }
    gp4::call_regs(0x0050c4dc, *st);    // TyreMarks_DrawLineIntoMidRow_EDI
    if (g_bGfx_D3DModeFlag_AlwaysFF != 0) {
        UploadRow(st, seg, RowSlot(seg, currentView == 1 ? 0x9c : 0x138), 0x0050bf6f, 1);
    }

    if (RowSlot(seg, 0x88) == 0xffffu) {
        return;
    }
    gp4::call_regs(0x0050c5e4, *st);    // TyreMarks_DrawLineIntoNearRow_EDI
    if (g_bGfx_D3DModeFlag_AlwaysFF != 0) {
        UploadRow(st, seg, RowSlot(seg, 0x88), 0x0050c04d, 0);
    }
}

// The segment after seg: the main track wraps, the pit lane stops at its last segment.
static uint32_t NextSeg(uint32_t seg) {
    seg += kSegSize;
    if (seg >= g_dwTrackSeg_MainLastSegPtr) {
        if (seg < g_dwTrackSeg_PitFirstSegPtr) {
            seg -= g_dwTrackSeg_MainLastSegOffsetFromBase;
        } else if (seg >= g_dwTrackSeg_PitLastSegPtr) {
            seg = g_dwTrackSeg_PitLastSegPtr - kSegSize;
        }
    }
    return seg;
}

// The segment before seg: the main track wraps, the pit lane stops at its first segment.
static uint32_t PreviousSeg(uint32_t seg) {
    const bool onMain = seg < g_dwTrackSeg_PitFirstSegPtr;
    seg -= kSegSize;
    if (onMain) {
        if (seg < g_dwTrackSeg_MainFirstSegPtr) {
            seg += g_dwTrackSeg_MainLastSegOffsetFromBase;
        }
    } else if (seg < g_dwTrackSeg_PitFirstSegPtr) {
        seg = g_dwTrackSeg_PitFirstSegPtr;
    }
    return seg;
}

// Marks the path from the wheel's old to its new contact point for the current view, starting in
// the main track segment in edi. The path is cut at the column limits and at every segment
// boundary; each piece is packed, stored in the segment's list and, in the 3D race, painted at once.
static void StampPathForView(gp4::Regs* st) {
    if (st->edi >= g_dwTrackSeg_PitFirstSegPtr) {
        return;
    }
    st->eflags &= ~1u;    // CF = 0: the banks of the main track
    gp4::call_regs(0x0050f924, *st);    // TyreMarks_SelectBankPtrsForView_CF

    g_anChaseCam_PivotOffsetWorld_3 = g_nTyreMarkPath_StartWorldX;
    DAT_008754b4 = g_nTyreMarkPath_StartWorldZ;
    st->eax = static_cast<uint32_t>(g_nTyreMarkPath_StartWorldZ);
    gp4::call_regs(0x0050c8d2, *st);    // TyreMarks_WorldPointToRowColumn_CF
    if ((st->eflags & 1u) != 0) {
        return;    // the start point is not on this segment
    }
    g_nTyreMarkPath_PieceX0 = static_cast<int32_t>(st->eax << 8);
    g_nTyreMarkPath_PieceY0 = static_cast<int32_t>(st->edx << 8);

    g_anChaseCam_PivotOffsetWorld_3 = g_nTyreMarkPath_EndWorldX;
    DAT_008754b4 = g_nTyreMarkPath_EndWorldZ;
    st->eax = static_cast<uint32_t>(g_nTyreMarkPath_EndWorldZ);
    gp4::call_regs(0x0050c8d2, *st);    // the end point may lie outside
    g_nTyreMarkPath_PieceX1 = static_cast<int32_t>(st->eax << 8);
    g_nTyreMarkPath_PieceY1 = static_cast<int32_t>(st->edx << 8);
    g_nTyreMarkPath_RemainDX = g_nTyreMarkPath_PieceX1 - g_nTyreMarkPath_PieceX0;
    g_nTyreMarkPath_RemainDY = g_nTyreMarkPath_PieceY1 - g_nTyreMarkPath_PieceY0;
    if (RemainderIsShort()) {
        return;
    }

    // Shorten the path to end at the column limits.
    int32_t excess = g_nTyreMarkPath_PieceX0 + g_nTyreMarkPath_RemainDX;
    if (static_cast<uint32_t>(excess) > 0xffffu) {
        if (excess >= 0xffff) {
            excess -= 0xffff;
        }
        const int32_t fullDX = g_nTyreMarkPath_RemainDX;
        g_nTyreMarkPath_RemainDX = fullDX - excess;
        g_nTyreMarkPath_RemainDY = ScaleQ14(g_nTyreMarkPath_RemainDY, g_nTyreMarkPath_RemainDX, fullDX);
        if (RemainderIsShort()) {
            return;
        }
    }

    for (;;) {
        // The piece inside this segment.
        int32_t endX = g_nTyreMarkPath_PieceX0 + g_nTyreMarkPath_RemainDX;
        int32_t endY = g_nTyreMarkPath_PieceY0 + g_nTyreMarkPath_RemainDY;
        if (static_cast<uint32_t>(endY) > static_cast<uint32_t>(kSegRows)) {
            int32_t beyond = endY;
            g_nTyreMarkPath_PieceY1 = 0;
            if (endY >= kSegRows) {
                g_nTyreMarkPath_PieceY1 = kSegRows;
                beyond -= kSegRows;
            }
            endX = g_nTyreMarkPath_PieceX0
                   + ScaleQ14(g_nTyreMarkPath_RemainDX, g_nTyreMarkPath_RemainDY - beyond, g_nTyreMarkPath_RemainDY);
            endY = g_nTyreMarkPath_PieceY1;
        }
        g_nTyreMarkPath_PieceX1 = endX;
        g_nTyreMarkPath_PieceY1 = endY;
        g_nTyreMarkPath_RemainDX -= g_nTyreMarkPath_PieceX1 - g_nTyreMarkPath_PieceX0;
        g_nTyreMarkPath_RemainDY -= g_nTyreMarkPath_PieceY1 - g_nTyreMarkPath_PieceY0;

        st->eax = static_cast<uint32_t>(gp4::cdecl_<0x0050c922, int>());    // TyreMarks_PackLinePiece_RetEAX
        gp4::call_regs(0x0050c18a, *st);    // TyreMarkList_AppendLineToSeg_EAX_EDI_CF
        if ((st->eflags & 1u) != 0) {
            return;    // the list is full
        }
        if (g_bGameFlow_In3DRace == 0xff) {
            PaintPiece(st);
        }

        int32_t rowsLeft = g_nTyreMarkPath_RemainDY;
        if (rowsLeft < 0) {
            rowsLeft = -rowsLeft;
        }
        if (rowsLeft < 0x100) {
            return;
        }
        if (g_nTyreMarkPath_RemainDY >= 0) {
            st->edi = NextSeg(st->edi);
            g_nTyreMarkPath_PieceX0 = Clamp(g_nTyreMarkPath_PieceX1, 0xff00);
            g_nTyreMarkPath_PieceY0 = Clamp(g_nTyreMarkPath_PieceY1 - kSegRows, kSegRows - 1);
        } else {
            st->edi = PreviousSeg(st->edi);
            g_nTyreMarkPath_PieceX0 = Clamp(g_nTyreMarkPath_PieceX1, 0xff00);
            g_nTyreMarkPath_PieceY0 = Clamp(g_nTyreMarkPath_PieceY1 + kSegRows, kSegRows - 1);
        }
    }
}

// Stamps the tyre mark of a sliding wheel for every view; edi is the track segment of the old
// contact point. Points in the pit lane leave no mark. All general registers are preserved
// (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): the g_* above.
// FUNCTION: GP4 0x0050c980
void __cdecl TyreMarks_StampWheelPathAllViews_EDI(gp4::Regs* r) {
    gp4::Regs st = *r;
    currentView = 1;
    do {
        st.edi = r->edi;
        StampPathForView(&st);
        currentView++;
    } while ((g_dwView_SecondViewActive != 0 && currentView <= 2) || currentView <= g_nView_Count);
    currentView = 1;
}
GP4_IMPL(0x0050c980, TyreMarks_StampWheelPathAllViews_EDI, "regs(edi:u32{=0x008943a0,0x00894500,0x00894ea0,0x00894d40,0x00894d40,0x00894d40,0x00895840,0x00895840,0x00895840}) -> (); comfail=off; wall=1800; corr={0x00967990:copy[0x00967988], 0x00967994:copy[0x0096798c]}; gfields={0x008943a0*4048/2:i16[-3000..3000], 0x008943a4*23/0x160:i16[-60..60], 0x008943a8*23/0x160:i16[-60..60], 0x00967988:i32[-0x60000..0x60000], 0x0096798c:i32[-0x60000..0x60000], 0x00967990:i32[-0x90000..0x90000], 0x00967994:i32[-0x90000..0x90000], 0x0073d198:i32{=0x480}, 0x0064594c:i32{=1,1,2}, 0x00a53ad0:u32{=0,0,1}, 0x0066d8d0:u32{=0,1,0x1f40,0x2000,0x270e,0x270f,0x2710}, 0x00675a88*48/10:u16{=0,0,0x1388,0x2000,0x270e}, 0x00675a8a*48/10:u16{=0x1388,0x2000,0x270e}, 0x0089441a:u16{=0,24}, 0x0089457a:u16{=1,25}, 0x008946da:u16{=2,26}, 0x0089483a:u16{=3,27}, 0x0089499a:u16{=4,28}, 0x00894afa:u16{=5,29}, 0x00894c5a:u16{=6,30}, 0x00894dba:u16{=7,31}, 0x00894f1a:u16{=8,32}, 0x0089507a:u16{=9,33}, 0x008951da:u16{=10,34}, 0x0089533a:u16{=11,35}, 0x0089549a:u16{=12,36}, 0x008955fa:u16{=13,37}, 0x0089575a:u16{=14,38}, 0x008958ba:u16{=15,39}, 0x00895a1a:u16{=16,40}, 0x00895b7a:u16{=17,41}, 0x00895cda:u16{=18,42}, 0x00895e3a:u16{=19,43}, 0x00895f9a:u16{=20,44}, 0x008960fa:u16{=21,45}, 0x0089625a:u16{=22,46}, 0x008963ba:u16{=23,47}, 0x00948658*128/4:u32, 0x0073d45c*768/4:u32, 0x00767cdc*256/4:u32, 0x00768cdc*512/4:u32, 0x0076f0dc*384/4:u32, 0x0088fdd7:u8{=0xff,0xff,0xff,0}, 0x007ad869:u8{=0,0xff}, 0x0065d7e8*894/4:i32[0..7], 0x0065e428:u32{=2,3,10,16}, 0x00a64f24:u8{=0,1}, 0x00a64f25:u8{=0,1}, 0x00a64f26:u8{=0,1}, 0x00a60718*26/4:u32{=0x20000000,0x20001000}, 0x00a64798*26/4:u32{=0x20000000,0x20001000}, 0x00a4dc28:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0x400]:{0x38*12/0x4c:ptr[16]:com=IDirect3DTexture8, 0x14*12/0x4c:u32{=0x1a,0}}}}, 0x00891504:u32{=0x008943a0}, 0x00866ecc:u32{=0x008959a0}, 0x00866ec4:u32{=0x1600}, 0x00891500:u32{=0x008959a0,0x00894ea0,0x00895b00}, 0x00866ef8:u32{=0x008959a0,0x008964a0}, 0x00894428*23/0x160:u16{=0,1,5,0xffff}, 0x0089442a*23/0x160:u16{=0,1,5,0x40,0xffff}, 0x0089443c*23/0x160:u16{=0,1,5,0xffff}, 0x008944d8*23/0x160:u16{=0,1,5,0xffff}, 0x008944de*23/0x160:u16{=0,1,5,0x40,0xffff}}")
