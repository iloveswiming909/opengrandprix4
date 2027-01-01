#include <gp4/gp4.h>

#define g_nView_Count GP4_GLOBAL(int32_t, 0x0064594c)
#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int32_t, 0x0065e428)
#define g_dwCam_MainTrackSegPtr GP4_GLOBAL(uint32_t, 0x00679d20)
#define g_nTyreMarks_SlotWindowStep GP4_GLOBAL(int32_t, 0x0073d1bc)
#define g_dwTyreMarks_PitWindowCentrePos GP4_GLOBAL(uint32_t, 0x0073d1c4)
#define g_nTyreMarks_LookAheadOffsetBytes GP4_GLOBAL(int32_t, 0x0073d1cc)
#define g_dwTyreMarks_NewWindowCentrePtr GP4_GLOBAL(uint32_t, 0x0073d1d0)
#define g_nTyreMarks_StepsRemaining GP4_GLOBAL(int32_t, 0x0073d1d4)
#define g_nTyreMarks_FarRowRingPos GP4_GLOBAL(int32_t, 0x0073d1d8)
#define g_nTyreMarks_PitFarRowRingPosSaved GP4_GLOBAL(int32_t, 0x0073d1e0)
#define g_dwTyreMarks_PitNewCentreCopy_NoReader GP4_GLOBAL(uint32_t, 0x0073d1f0)
#define g_nTyreMarks_PitStepCountCopy_NoReader GP4_GLOBAL(int32_t, 0x0073d1f8)
#define g_nTyreMarks_Val100_NoReader GP4_GLOBAL(int32_t, 0x0073d234)
#define g_dwTrackSeg_MainLastSegOffsetFromBase GP4_GLOBAL(uint32_t, 0x00866ec4)
#define g_dwTrackSeg_PitLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ef8)
#define g_dwPitSeg_FirstPlus4SegPtr GP4_GLOBAL(uint32_t, 0x00868500)
#define g_dwPitSeg_LastMinus4SegPtr GP4_GLOBAL(uint32_t, 0x00868504)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_dwTrackSeg_MainFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891504)
#define g_dwView_SecondViewActive GP4_GLOBAL(uint32_t, 0x00a53ad0)
#define g_abTyreMarks_RenderGroupValid_Main GP4_ARRAY(uint8_t, 0x00a676c0)
#define g_abTyreMarks_RenderGroupValid_PitA GP4_ARRAY(uint8_t, 0x00a6782c)
#define g_abTyreMarks_RenderGroupValid_PitB GP4_ARRAY(uint8_t, 0x00a6784c)

// Size of one track segment record.
static const uint32_t kSegSize = 0x160;

// The positions of the pit windows run on past both ends of the pit lane: only the segments from
// its fifth to its fifth last hold rows.
static bool IsInnerPitSeg(uint32_t seg) {
    return seg >= g_dwPitSeg_FirstPlus4SegPtr && seg < g_dwPitSeg_LastMinus4SegPtr;
}

// Marks the C++ renderer's group of segments that holds seg as out of date.
static void InvalidateRenderGroup(uint32_t seg) {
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
}

// Frees the near row of an inner segment.
static void FreeNearRow(uint32_t seg) {
    if (!IsInnerPitSeg(seg)) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(seg);
    p[0x9f] &= 0xfe;
    *reinterpret_cast<uint16_t*>(p + 0x88) = 0xffff;
    InvalidateRenderGroup(seg);
}

// Frees the current view's middle row of an inner segment. View 1 leaves the "has a row" bit
// alone while the other view still holds a row.
static void FreeMidRow(uint32_t seg) {
    if (!IsInnerPitSeg(seg)) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(seg);
    if (currentView != 1 || *reinterpret_cast<uint16_t*>(p + 0x138) == 0xffffu) {
        p[0x9f] &= 0xfd;
    }
    if (currentView == 1) {
        *reinterpret_cast<uint16_t*>(p + 0x9c) = 0xffff;
    } else {
        *reinterpret_cast<uint16_t*>(p + 0x138) = 0xffff;
    }
    InvalidateRenderGroup(seg);
}

// Frees the current view's far row of an inner segment, with the same rule for its bit.
static void FreeFarRow(uint32_t seg) {
    if (!IsInnerPitSeg(seg)) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(seg);
    if (currentView != 1 || *reinterpret_cast<uint16_t*>(p + 0x13e) == 0xffffu) {
        p[0x9f] &= 0xfb;
    }
    if (currentView == 1) {
        *reinterpret_cast<uint16_t*>(p + 0x8a) = 0xffff;
    } else {
        *reinterpret_cast<uint16_t*>(p + 0x13e) = 0xffff;
    }
}

// The row builders take the row's offset from the ring position in eax and the segment in ebx,
// and do nothing outside the inner pit lane.
static void BuildNearRow(gp4::Regs* st, uint32_t rowOffset, uint32_t seg) {
    st->eax = rowOffset;
    st->ebx = seg;
    gp4::call_regs(0x0050f853, *st);    // TyreMarks_PitInner_NearRow_EBX
}

static void BuildMidRow(gp4::Regs* st, uint32_t rowOffset, uint32_t seg) {
    st->eax = rowOffset;
    st->ebx = seg;
    gp4::call_regs(0x0050f83d, *st);    // TyreMarks_PitInner_MidRow_EBX
}

static void BuildFarRowBlur5(gp4::Regs* st, uint32_t rowOffset, uint32_t seg) {
    st->eax = rowOffset;
    st->ebx = seg;
    gp4::call_regs(0x0050f827, *st);    // TyreMarks_PitInner_FarRowBlur5_EBX
}

static void BuildFarRowBlur3(gp4::Regs* st, uint32_t rowOffset, uint32_t seg) {
    st->eax = rowOffset;
    st->ebx = seg;
    gp4::call_regs(0x0050f811, *st);    // TyreMarks_PitInner_FarRowBlur3_EBX
}

// Pit lane twin of 0x0050edb6 (TyreMarks_SlideSlotWindowsForCurrentView): slides the three pit
// lane row windows of the current view to the camera's pit lane position plus a look ahead of up
// to 3 segments. The camera segment is mapped to a position that may lie before or behind the pit
// lane, so the windows move without a lap wrap and only inner pit lane segments get or lose rows.
// CF is set when the windows moved; every general register is preserved (after gp4-decomp's note,
// deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): the g_* above.
// FUNCTION: GP4 0x0050fa26
void __cdecl TyreMarks_Pit_SlideSlotWindowsForCurrentView(gp4::Regs* r) {
    gp4::Regs st = *r;
    r->eflags &= ~1u;

    st.eflags |= 1u;    // CF = 1: the banks of the pit lane
    gp4::call_regs(0x0050f924, st);    // TyreMarks_SelectBankPtrsForView_CF
    st.eax = static_cast<uint32_t>(g_nTyreMarks_PitFarRowRingPosSaved);
    g_nTyreMarks_FarRowRingPos = g_nTyreMarks_PitFarRowRingPosSaved;
    gp4::call_regs(0x00550d0b, st);    // TyreMarks_SetSlotStepFromViewDirection

    g_nTyreMarks_LookAheadOffsetBytes = g_nTyreMarks_SlotWindowStep * static_cast<int32_t>(kSegSize);
    st.ebx = g_dwCam_MainTrackSegPtr;
    gp4::call_regs(0x0050f869, st);    // PitLane_MapMainSegToVirtualPitPos_EBX
    uint32_t newCentre = st.ebx;
    if (g_nTyreMarks_SlotWindowStep > 0) {
        newCentre += static_cast<uint32_t>(g_nTyreMarks_LookAheadOffsetBytes);
        if (newCentre >= g_dwTrackSeg_PitLastSegPtr) {
            newCentre = g_dwTrackSeg_PitLastSegPtr - kSegSize;
        }
    } else if (g_nTyreMarks_SlotWindowStep < 0) {
        g_nTyreMarks_LookAheadOffsetBytes = -g_nTyreMarks_LookAheadOffsetBytes;
        const bool beforePit = newCentre < g_dwTrackSeg_PitFirstSegPtr;
        newCentre -= static_cast<uint32_t>(g_nTyreMarks_LookAheadOffsetBytes);
        if (beforePit) {
            if (newCentre < g_dwTrackSeg_MainFirstSegPtr) {
                newCentre += g_dwTrackSeg_MainLastSegOffsetFromBase;
            }
        } else if (newCentre < g_dwTrackSeg_PitFirstSegPtr) {
            newCentre = g_dwTrackSeg_PitFirstSegPtr;
        }
    }
    g_dwTyreMarks_NewWindowCentrePtr = newCentre;
    g_dwTyreMarks_PitNewCentreCopy_NoReader = newCentre;
    st.ebx = newCentre;

    if (newCentre == g_dwTyreMarks_PitWindowCentrePos) {
        return;
    }
    if (g_dwTyreMarks_PitWindowCentrePos == 0xffffffffu) {
        g_nTyreMarks_FarRowRingPos = 0;
        gp4::call_regs(0x0050f8a1, st);    // TyreMarks_Pit_InitialFillSlotWindows
    } else {
        st.eax = g_dwTyreMarks_NewWindowCentrePtr;
        st.edx = g_dwTyreMarks_PitWindowCentrePos;
        gp4::call_regs(0x0050f9b1, st);    // PitLane_SignedVirtualPosDiff_EAXminusEDX_CF
        if ((st.eflags & 1u) != 0) {
            return;    // too far apart
        }
        const int32_t steps = static_cast<int32_t>(st.eax) / static_cast<int32_t>(kSegSize);
        g_nTyreMarks_StepsRemaining = steps;
        g_nTyreMarks_PitStepCountCopy_NoReader = steps;
        if (steps == 0) {
            return;
        }

        if (steps < 0) {
            do {
                BuildFarRowBlur5(&st, 0x10, g_dwTyreMarks_PitWindowCentrePos + 16 * kSegSize);
                g_dwTyreMarks_PitWindowCentrePos -= kSegSize;
                g_nTyreMarks_FarRowRingPos--;

                if (g_dwView_SecondViewActive == 0 && g_nView_Count <= 1) {
                    FreeNearRow(g_dwTyreMarks_PitWindowCentrePos + 4 * kSegSize);
                    BuildNearRow(&st, 4, g_dwTyreMarks_PitWindowCentrePos - 4 * kSegSize);
                }
                FreeMidRow(g_dwTyreMarks_PitWindowCentrePos + 16 * kSegSize);
                BuildMidRow(&st, 0x10, g_dwTyreMarks_PitWindowCentrePos - 16 * kSegSize);
                FreeFarRow(g_dwTyreMarks_PitWindowCentrePos + 256 * kSegSize);
                BuildFarRowBlur5(&st, 0x100, g_dwTyreMarks_PitWindowCentrePos - 256 * kSegSize);
            } while (++g_nTyreMarks_StepsRemaining != 0);
        } else {
            do {
                if (g_dwView_SecondViewActive == 0 && g_nView_Count <= 1) {
                    FreeNearRow(g_dwTyreMarks_PitWindowCentrePos - 4 * kSegSize);
                    BuildNearRow(&st, 4, g_dwTyreMarks_PitWindowCentrePos + 4 * kSegSize);
                }
                g_nTyreMarks_Val100_NoReader = 0x100;
                FreeMidRow(g_dwTyreMarks_PitWindowCentrePos - 16 * kSegSize);
                BuildMidRow(&st, 0x10, g_dwTyreMarks_PitWindowCentrePos + 16 * kSegSize);
                FreeFarRow(g_dwTyreMarks_PitWindowCentrePos - 256 * kSegSize);
                BuildFarRowBlur5(&st, 0x100, g_dwTyreMarks_PitWindowCentrePos + 256 * kSegSize);
                BuildFarRowBlur3(&st, 0x10, g_dwTyreMarks_PitWindowCentrePos + 16 * kSegSize);

                g_dwTyreMarks_PitWindowCentrePos += kSegSize;
                g_nTyreMarks_FarRowRingPos++;
            } while (--g_nTyreMarks_StepsRemaining != 0);
        }
    }

    g_dwTyreMarks_PitWindowCentrePos = g_dwTyreMarks_NewWindowCentrePtr;
    g_nTyreMarks_PitFarRowRingPosSaved = g_nTyreMarks_FarRowRingPos;
    gp4::call_regs(0x0050ffe3, st);    // TyreMarks_Pit_StoreCentreSegNumber_NoReader
    r->eflags |= 1u;
}
GP4_IMPL(0x0050fa26, TyreMarks_Pit_SlideSlotWindowsForCurrentView, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx, cf); maxinsn=20000000; wall=3600; gfields={0x00645950:u32{=0,1,1,2}, 0x0064594c:i32{=1,1,1,2}, 0x00a53ad0:u32{=0,0,0,1}, 0x0065e428:u32{=2,3,10,16}, 0x007ad869:u8{=0}, 0x0066d7a4:u8{=0,0x80}, 0x00679b78:ptr[0x40]:bytes, 0x00679b90:u16, 0x00679d28:u32{=0x008943a0,0x008ae020}, 0x00679d20:u32{=0x00895160,0x008b69a0,0x008ad260,0x008ad3c0,0x008adaa0,0x008adc00}, 0x008951a4:u32{=0x008ae020,0x008ae180,0x008ae700}, 0x008b69e4:u32{=0x008ae180,0x008aede0,0x008aef40}, 0x0073d1bc:i32[-3..3], 0x0073d1e0:u32{=0,1,0xff,0x100,0x1ff}, 0x0073d1c4:u32{=0x008add60,0x008adec0,0x008ae180,0x008ae5a0,0x008aede0,0x008af0a0,0x008add60,0x008adec0,0x008ae180,0x008ae5a0,0x008aede0,0x008af0a0,0x008ae180,0x008ae5a0,0x00000100,0xffffffff}, 0x00866f04:u32{=0x008ad260}, 0x00866f10:u32{=0x008ad7e0}, 0x00866f00:u32{=0x008add60}, 0x00891504:u32{=0x008943a0}, 0x00866ec4:u32{=0x00033900}, 0x00891500:u32{=0x008ae020}, 0x00866ef8:u32{=0x008af0a0}, 0x00868500:u32{=0x008ae5a0,0x00897aa0}, 0x00868504:u32{=0x008aeb20,0x008c6120}, 0x008ae03a:u16, 0x0073d20c:u32{=0x0073d85c}, 0x0073d210:u32{=0x0073dc9c}, 0x0073d198:i32[-300..300], 0x0073d45c*528/4:u32, 0x0094ac00*256/4:u32, 0x0094b000*4096/1:u8, 0x0066d8d0:i32{=0}, 0x009e21b6:u16{=0xffff}, 0x009e21ba:u16{=0xffff}, 0x009e21c2:u16{=0xffff}, 0x009e2398:u16{=0xffff}, 0x009e239a:u16{=0xffff}, 0x009e239c:u16{=0xffff}, 0x009e23a0:u16{=0xffff}, 0x009e23a2:u16{=0xffff}, 0x0089441a*748/0x160:u16[0..32], 0x00894428*748/0x160:u16{=0,5,0xffff}, 0x0089442a*748/0x160:u16{=0,5,0xffff}, 0x00894438*748/0x160:u32{=0}, 0x0089443c*748/0x160:u16{=0,5,0xffff}, 0x0089443f*748/0x160:u8, 0x008944d8*748/0x160:u16{=0,5,0xffff}, 0x008944de*748/0x160:u16{=0,5,0xffff}}")
