#include <gp4/gp4.h>

#define g_nView_Count GP4_GLOBAL(int32_t, 0x0064594c)
#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int32_t, 0x0065e428)
#define g_dwCam_MainTrackSegPtr GP4_GLOBAL(uint32_t, 0x00679d20)
#define g_nTyreMarks_SlotWindowStep GP4_GLOBAL(int32_t, 0x0073d1bc)
#define g_dwTyreMarks_MainWindowCentreSegPtr GP4_GLOBAL(uint32_t, 0x0073d1c0)
#define g_nTyreMarks_LookAheadOffsetBytes GP4_GLOBAL(int32_t, 0x0073d1cc)
#define g_dwTyreMarks_NewWindowCentrePtr GP4_GLOBAL(uint32_t, 0x0073d1d0)
#define g_nTyreMarks_StepsRemaining GP4_GLOBAL(int32_t, 0x0073d1d4)
#define g_nTyreMarks_FarRowRingPos GP4_GLOBAL(int32_t, 0x0073d1d8)
#define g_nTyreMarks_MainFarRowRingPosSaved GP4_GLOBAL(int32_t, 0x0073d1dc)
#define g_dwTyreMarks_MainNewCentreCopy_NoReader GP4_GLOBAL(uint32_t, 0x0073d1ec)
#define g_nTyreMarks_MainStepCountCopy_NoReader GP4_GLOBAL(int32_t, 0x0073d1f4)
#define g_nTyreMarks_Val100_NoReader GP4_GLOBAL(int32_t, 0x0073d234)
#define g_dwTrackSeg_MainLastSegOffsetFromBase GP4_GLOBAL(uint32_t, 0x00866ec4)
#define g_dwTrackSeg_MainLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ecc)
#define g_dwTrackSeg_PitLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ef8)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_dwTrackSeg_MainFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891504)
#define g_dwView_SecondViewActive GP4_GLOBAL(uint32_t, 0x00a53ad0)
#define g_abTyreMarks_RenderGroupValid_Main GP4_ARRAY(uint8_t, 0x00a676c0)
#define g_abTyreMarks_RenderGroupValid_PitA GP4_ARRAY(uint8_t, 0x00a6782c)
#define g_abTyreMarks_RenderGroupValid_PitB GP4_ARRAY(uint8_t, 0x00a6784c)

// Size of one track segment record.
static const uint32_t kSegSize = 0x160;

// seg + delta: wraps on the main track, stops at the last segment of the pit lane.
static uint32_t SegAddWrap(uint32_t seg, uint32_t delta) {
    const bool onMain = seg < g_dwTrackSeg_PitFirstSegPtr;
    seg += delta;
    if (onMain) {
        if (seg >= g_dwTrackSeg_MainLastSegPtr) {
            seg -= g_dwTrackSeg_MainLastSegOffsetFromBase;
        }
    } else if (seg >= g_dwTrackSeg_PitLastSegPtr) {
        seg = g_dwTrackSeg_PitLastSegPtr - kSegSize;
    }
    return seg;
}

// seg - delta: wraps on the main track, stops at the first segment of the pit lane.
static uint32_t SegSubWrap(uint32_t seg, uint32_t delta) {
    const bool onMain = seg < g_dwTrackSeg_PitFirstSegPtr;
    seg -= delta;
    if (onMain) {
        if (seg < g_dwTrackSeg_MainFirstSegPtr) {
            seg += g_dwTrackSeg_MainLastSegOffsetFromBase;
        }
    } else if (seg < g_dwTrackSeg_PitFirstSegPtr) {
        seg = g_dwTrackSeg_PitFirstSegPtr;
    }
    return seg;
}

// The forward loop's own step to the next segment: the track is told from the pit lane after it.
static uint32_t SegNext(uint32_t seg) {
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

// Frees the near row of a segment.
static void FreeNearRow(uint32_t seg) {
    uint8_t* p = reinterpret_cast<uint8_t*>(seg);
    p[0x9f] &= 0xfe;
    *reinterpret_cast<uint16_t*>(p + 0x88) = 0xffff;
    InvalidateRenderGroup(seg);
}

// Frees the current view's middle row of a segment. View 1 leaves the "has a row" bit alone
// while the other view still holds a row.
static void FreeMidRow(uint32_t seg) {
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

// Frees the current view's far row of a segment, with the same rule for its bit.
static void FreeFarRow(uint32_t seg) {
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

// The row builders take the row's offset from the ring position in eax and the segment in ebx.
static void BuildNearRow(gp4::Regs* st, uint32_t rowOffset, uint32_t seg) {
    st->eax = rowOffset;
    st->ebx = seg;
    gp4::call_regs(0x0050e938, *st);    // TyreMarks_NearRow_AssignBuildUpload_EBX
}

static void BuildMidRow(gp4::Regs* st, uint32_t rowOffset, uint32_t seg) {
    st->eax = rowOffset;
    st->ebx = seg;
    gp4::call_regs(0x0050e321, *st);    // TyreMarks_MidRow_AssignBuildUpload_EBX
}

static void BuildFarRowBlur5(gp4::Regs* st, uint32_t rowOffset, uint32_t seg) {
    st->eax = rowOffset;
    st->ebx = seg;
    gp4::call_regs(0x0050e6ce, *st);    // TyreMarks_FarRow_AssignBuildBlur5Upload_EBX
}

static void BuildFarRowBlur3(gp4::Regs* st, uint32_t rowOffset, uint32_t seg) {
    st->eax = rowOffset;
    st->ebx = seg;
    gp4::call_regs(0x0050e502, *st);    // TyreMarks_FarRow_AssignBuildBlur3Upload_EBX
}

// Slides the three main track row windows of the current view to the camera segment plus a look
// ahead of up to 3 segments: near rows within 4 segments of the centre, middle rows within 16 and
// far rows within 256. An unset centre fills all the windows at once; otherwise they move one
// segment at a time: the row leaving each window is freed and the segment at the other end gets a
// new one. The far row of segment +16 is built again with the 5-point blur when moving backwards
// and with the 3-point blur when moving forwards. CF is set when the windows moved; every general
// register is preserved (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): the g_* above.
// FUNCTION: GP4 0x0050edb6
void __cdecl TyreMarks_SlideSlotWindowsForCurrentView(gp4::Regs* r) {
    gp4::Regs st = *r;
    r->eflags &= ~1u;

    st.eflags &= ~1u;    // CF = 0: the banks of the main track
    gp4::call_regs(0x0050f924, st);    // TyreMarks_SelectBankPtrsForView_CF
    st.eax = static_cast<uint32_t>(g_nTyreMarks_MainFarRowRingPosSaved);
    g_nTyreMarks_FarRowRingPos = g_nTyreMarks_MainFarRowRingPosSaved;
    gp4::call_regs(0x00550d0b, st);    // TyreMarks_SetSlotStepFromViewDirection

    const int32_t lookAhead = g_nTyreMarks_SlotWindowStep;
    g_nTyreMarks_LookAheadOffsetBytes = lookAhead * static_cast<int32_t>(kSegSize);
    uint32_t newCentre = g_dwCam_MainTrackSegPtr;
    if (lookAhead > 0) {
        newCentre = SegAddWrap(newCentre, static_cast<uint32_t>(g_nTyreMarks_LookAheadOffsetBytes));
    } else if (lookAhead < 0) {
        g_nTyreMarks_LookAheadOffsetBytes = -g_nTyreMarks_LookAheadOffsetBytes;
        newCentre = SegSubWrap(newCentre, static_cast<uint32_t>(g_nTyreMarks_LookAheadOffsetBytes));
    }
    g_dwTyreMarks_NewWindowCentrePtr = newCentre;
    g_dwTyreMarks_MainNewCentreCopy_NoReader = newCentre;
    st.ebx = newCentre;

    if (newCentre == g_dwTyreMarks_MainWindowCentreSegPtr) {
        return;
    }
    if (g_dwTyreMarks_MainWindowCentreSegPtr == 0xffffffffu) {
        g_nTyreMarks_FarRowRingPos = 0;
        gp4::call_regs(0x0050ec37, st);    // TyreMarks_InitialFillSlotWindows
    } else {
        st.eax = g_dwTyreMarks_NewWindowCentrePtr;
        st.edx = g_dwTyreMarks_MainWindowCentreSegPtr;
        gp4::call_regs(0x00520116, st);    // TrackSeg_SignedMainSegDiff_EAXminusEDX_CF
        if ((st.eflags & 1u) != 0) {
            return;    // one of the two centres is not on the main track
        }
        const int32_t steps = static_cast<int32_t>(st.eax) / static_cast<int32_t>(kSegSize);
        g_nTyreMarks_StepsRemaining = steps;
        g_nTyreMarks_MainStepCountCopy_NoReader = steps;
        if (steps == 0) {
            return;
        }

        if (steps < 0) {
            do {
                BuildFarRowBlur5(&st, 0x10, SegAddWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 16 * kSegSize));
                g_dwTyreMarks_MainWindowCentreSegPtr =
                    SegSubWrap(g_dwTyreMarks_MainWindowCentreSegPtr, kSegSize);
                g_nTyreMarks_FarRowRingPos--;

                if (g_dwView_SecondViewActive == 0 && g_nView_Count <= 1) {
                    FreeNearRow(SegAddWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 4 * kSegSize));
                    BuildNearRow(&st, 4, SegSubWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 4 * kSegSize));
                }
                FreeMidRow(SegAddWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 16 * kSegSize));
                BuildMidRow(&st, 0x10, SegSubWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 16 * kSegSize));
                FreeFarRow(SegAddWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 256 * kSegSize));
                BuildFarRowBlur5(&st, 0x100, SegSubWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 256 * kSegSize));
            } while (++g_nTyreMarks_StepsRemaining != 0);
        } else {
            do {
                if (g_dwView_SecondViewActive == 0 && g_nView_Count <= 1) {
                    FreeNearRow(SegSubWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 4 * kSegSize));
                    BuildNearRow(&st, 4, SegAddWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 4 * kSegSize));
                }
                g_nTyreMarks_Val100_NoReader = 0x100;
                FreeMidRow(SegSubWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 16 * kSegSize));
                BuildMidRow(&st, 0x10, SegAddWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 16 * kSegSize));
                FreeFarRow(SegSubWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 256 * kSegSize));
                BuildFarRowBlur5(&st, 0x100, SegAddWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 256 * kSegSize));
                BuildFarRowBlur3(&st, 0x10, SegAddWrap(g_dwTyreMarks_MainWindowCentreSegPtr, 16 * kSegSize));

                g_dwTyreMarks_MainWindowCentreSegPtr = SegNext(g_dwTyreMarks_MainWindowCentreSegPtr);
                g_nTyreMarks_FarRowRingPos++;
            } while (--g_nTyreMarks_StepsRemaining != 0);
        }
    }

    g_dwTyreMarks_MainWindowCentreSegPtr = g_dwTyreMarks_NewWindowCentrePtr;
    g_nTyreMarks_MainFarRowRingPosSaved = g_nTyreMarks_FarRowRingPos;
    r->eflags |= 1u;
}
GP4_IMPL(0x0050edb6, TyreMarks_SlideSlotWindowsForCurrentView, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx, cf); maxinsn=20000000; wall=3600; gfields={0x00645950:u32{=0,1,1,2}, 0x0064594c:i32{=1,1,1,2}, 0x00a53ad0:u32{=0,0,0,1}, 0x0065e428:u32{=2,3,10,16}, 0x007ad869:u8{=0}, 0x0066d7a4:u8{=0,0x80}, 0x00679b78:ptr[0x40]:bytes, 0x00679b90:u16, 0x00679d28:u32{=0x008943a0,0x008c8a60}, 0x00679d20:u32{=0x008943a0,0x00894500,0x00894660,0x008947c0,0x008c7720,0x008c7880,0x008c79e0,0x008c7b40}, 0x0073d1bc:i32[-3..3], 0x0073d1dc:u32{=0,1,0xff,0x100,0x1ff}, 0x0073d1c0:u32{=0x008943a0,0x00894500,0x00894660,0x008c79e0,0x008c7b40,0x008943a0,0x00894500,0x00894660,0x008c79e0,0x008c7b40,0x008943a0,0x00894500,0x00894660,0x008c79e0,0x008c7b40,0xffffffff}, 0x00891504:u32{=0x008943a0}, 0x00866ecc:u32{=0x008c7ca0}, 0x00866ec4:u32{=0x00033900}, 0x00866ed8:u32{=0x00019c80}, 0x00866f10:u32{=0x008ae020}, 0x00891500:u32{=0x008c7e00,0x008943a0}, 0x00866ef8:u32{=0x008d4820,0x008c71a0}, 0x0073d20c:u32{=0x0073d85c}, 0x0073d210:u32{=0x0073dc9c}, 0x0073d198:i32[-300..300], 0x0073d45c*528/4:u32, 0x0094ac00*256/4:u32, 0x0094b000*4096/1:u8, 0x0066d8d0:i32{=0}, 0x009e21b6:u16{=0xffff}, 0x009e21ba:u16{=0xffff}, 0x009e21c2:u16{=0xffff}, 0x009e2398:u16{=0xffff}, 0x009e239a:u16{=0xffff}, 0x009e239c:u16{=0xffff}, 0x009e23a0:u16{=0xffff}, 0x009e23a2:u16{=0xffff}, 0x0089441a*748/0x160:u16[0..32], 0x00894428*748/0x160:u16{=0,5,0xffff}, 0x0089442a*748/0x160:u16{=0,5,0xffff}, 0x00894438*748/0x160:u32{=0}, 0x0089443c*748/0x160:u16{=0,5,0xffff}, 0x0089443f*748/0x160:u8, 0x008944d8*748/0x160:u16{=0,5,0xffff}, 0x008944de*748/0x160:u16{=0,5,0xffff}}")
