#include <gp4/gp4.h>

#define g_nView_Count GP4_GLOBAL(int32_t, 0x0064594c)
#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define g_nTyreMarks_FarRowRingPos GP4_GLOBAL(uint32_t, 0x0073d1d8)
#define g_abTyreMarks_SegRecords_64each GP4_ARRAY(uint8_t, 0x0073d45c)
#define g_dwTrackSeg_MainLastSegOffsetFromBase GP4_GLOBAL(uint32_t, 0x00866ec4)
#define g_dwTrackSeg_MainLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ecc)
#define g_dwTrackSeg_PitLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ef8)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_dwTrackSeg_MainFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891504)
#define g_dwView_SecondViewActive GP4_GLOBAL(uint32_t, 0x00a53ad0)

// Size of one track segment record.
static const uint32_t kSegSize = 0x160;

// The segment n places from seg: wraps on the main track, stops at the ends of the pit lane.
static uint32_t SegAtOffset(uint32_t seg, int32_t n) {
    if (n == 0) {
        return seg;
    }
    const bool onMain = seg < g_dwTrackSeg_PitFirstSegPtr;
    seg += static_cast<uint32_t>(n) * kSegSize;
    if (n < 0) {
        if (onMain) {
            if (seg < g_dwTrackSeg_MainFirstSegPtr) {
                seg += g_dwTrackSeg_MainLastSegOffsetFromBase;
            }
        } else if (seg < g_dwTrackSeg_PitFirstSegPtr) {
            seg = g_dwTrackSeg_PitFirstSegPtr;
        }
    } else {
        if (onMain) {
            if (seg >= g_dwTrackSeg_MainLastSegPtr) {
                seg -= g_dwTrackSeg_MainLastSegOffsetFromBase;
            }
        } else if (seg >= g_dwTrackSeg_PitLastSegPtr) {
            seg = g_dwTrackSeg_PitLastSegPtr - kSegSize;
        }
    }
    return seg;
}

// Rebuilds what the change bits at +0x9f of the segment in ebx ask for: bit 8, looked at on the
// segments -2..+2, their records; bit 1 its near row (single view only), bit 2 the current view's
// middle row and bit 4 its far row, with the 5-point blur when the row lies more than 16 and up to
// 256 rows after the ring position and the 3-point blur otherwise. That distance is not reduced to
// the ring's 512 rows, as in the original. Then all bits are cleared. Every general register is
// preserved (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): the g_* above.
// FUNCTION: GP4 0x0050f6b2
void __cdecl TyreMarks_RebuildDirtyRowsOfSeg_EBX(gp4::Regs* r) {
    uint8_t* const seg = reinterpret_cast<uint8_t*>(r->ebx);
    gp4::Regs st = *r;

    for (int32_t n = -2; n != 3; n++) {
        const uint32_t nearSegAddr = SegAtOffset(r->ebx, n);
        uint8_t* const nearSeg = reinterpret_cast<uint8_t*>(nearSegAddr);
        if ((nearSeg[0x9f] & 8) != 0) {
            st.ebx = nearSegAddr;
            st.ecx = static_cast<uint32_t>(n);
            st.edi = reinterpret_cast<uint32_t>(&g_abTyreMarks_SegRecords_64each[0])
                     + (static_cast<uint32_t>(*reinterpret_cast<const uint16_t*>(nearSeg + 0x7a)) << 6);
            gp4::call_regs(0x0050e4c4, st);    // TyreMarks_RebuildSegRecord_EBX
            nearSeg[0x9f] &= 0xf7;
        }
    }
    st.ebx = r->ebx;
    st.ecx = 3;

    if (g_dwView_SecondViewActive == 0 && g_nView_Count <= 1 && (seg[0x9f] & 1) != 0) {
        const uint32_t row = *reinterpret_cast<const uint16_t*>(seg + 0x88);
        if (row != 0xffffu) {
            st.eax = row - g_nTyreMarks_FarRowRingPos;
            gp4::call_regs(0x0050e938, st);    // TyreMarks_NearRow_AssignBuildUpload_EBX
        }
    }
    if ((seg[0x9f] & 2) != 0) {
        const uint32_t row = currentView == 1 ? *reinterpret_cast<const uint16_t*>(seg + 0x9c)
                                              : *reinterpret_cast<const uint16_t*>(seg + 0x138);
        if (row != 0xffffu) {
            st.eax = row - g_nTyreMarks_FarRowRingPos;
            gp4::call_regs(0x0050e321, st);    // TyreMarks_MidRow_AssignBuildUpload_EBX
        }
    }
    if ((seg[0x9f] & 4) != 0) {
        const uint32_t row = currentView == 1 ? *reinterpret_cast<const uint16_t*>(seg + 0x8a)
                                              : *reinterpret_cast<const uint16_t*>(seg + 0x13e);
        if (row != 0xffffu) {
            const int32_t rowsAhead = static_cast<int32_t>(row - g_nTyreMarks_FarRowRingPos);
            st.eax = static_cast<uint32_t>(rowsAhead);
            if (rowsAhead > 0x10 && rowsAhead <= 0x100) {
                gp4::call_regs(0x0050e6ce, st);    // TyreMarks_FarRow_AssignBuildBlur5Upload_EBX
            } else {
                gp4::call_regs(0x0050e502, st);    // TyreMarks_FarRow_AssignBuildBlur3Upload_EBX
            }
        }
    }
    seg[0x9f] = 0;
}
GP4_IMPL(0x0050f6b2, TyreMarks_RebuildDirtyRowsOfSeg_EBX, "regs(ebx:rec[0x008943a0,0x160,0..23], ecx:u32, edx:u32) -> (ecx, edx); comfail=off; wall=1800; gfields={0x00645950:u32{=0,1,1,2}, 0x00a53ad0:u32{=0,0,0,1}, 0x0073d1d8:u32{=0,1,0xf,0x10,0x11,0x100,0x1ff}, 0x0073d241:u8{=0,0xff}, 0x007ad894:u32{=0,9}, 0x008943a0*4096/2:i16[-3000..3000], 0x008963a0*128/2:i16[-3000..3000], 0x008943a4*24/0x160:i16[-60..60], 0x008943a8*24/0x160:i16[-60..60], 0x0089441a*24/0x160:u16[0..32], 0x00894438*24/0x160:u32{=0}, 0x00894428*24/0x160:u16{=0,1,5,0xffff}, 0x0089442a*24/0x160:u16{=0,1,0x10,0x11,0x20,0x100,0x1ff,0xffff}, 0x0089443c*24/0x160:u16{=0,1,5,0x1f,0xffff}, 0x008944d8*24/0x160:u16{=0,1,5,0x1f,0xffff}, 0x008944de*24/0x160:u16{=0,1,0x10,0x11,0x20,0x100,0x1ff,0xffff}, 0x0089443f*24/0x160:u8{=0,1,2,3,4,5,6,7,8,0xf,0xff}, 0x00891504:u32{=0x008943a0}, 0x00866ecc:u32{=0x008959a0}, 0x00866ec4:u32{=0x1600}, 0x00891500:u32{=0x008959a0}, 0x00866ef8:u32{=0x008964a0}, 0x0073d20c:u32{=0x0073d85c}, 0x0073d210:u32{=0x0073dc9c}, 0x0073d198:i32[-300..300], 0x0073d45c*528/4:u32, 0x0094ac00*256/4:u32, 0x0094b000*4096/1:u8, 0x009e21b6:u16{=0xffff}, 0x009e21ba:u16{=0xffff}, 0x009e21c2:u16{=0xffff}, 0x009e2398:u16{=0xffff}, 0x009e239a:u16{=0xffff}, 0x009e239c:u16{=0xffff}, 0x009e239e:u16{=0xffff},0x009e23a0:u16{=0xffff}, 0x009e23a2:u16{=0xffff}, 0x0066d8d0:u32{=0,1,0x1f40,0x2000,0x270e,0x270f,0x2710}, 0x00675a88*48/10:u16{=0,0,0x1388,0x2000,0x270e}, 0x00675a8a*48/10:u16{=0x1388,0x2000,0x270e}, 0x00948658*128/4:u32, 0x0073d250:u32{=0x0076b6dc,0x007942dc,0x00787cdc,0x007a06dc}, 0x0073d254:u32{=0x007674dc,0x007900dc,0x00783adc,0x0079c4dc}, 0x0073d258:u32{=0x007572dc,0x007738dc}, 0x007ad869:u8{=0,0xff}, 0x0064594c:i32{=1,1,2}, 0x0065d7e8*894/4:i32[0..7], 0x0065e428:u32{=2,3,10,16}, 0x00a64f24:u8{=0,1}, 0x00a64f25:u8{=0,1}, 0x00a64f26:u8{=0,1}, 0x00a60718*26/4:u32{=0x20000000,0x20001000}, 0x00a64798*26/4:u32{=0x20000000,0x20001000}, 0x00a4dc28:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0x400]:{0x38*12/0x4c:ptr[16]:com=IDirect3DTexture8, 0x14*12/0x4c:u32{=0x1a,0}}}}}")
