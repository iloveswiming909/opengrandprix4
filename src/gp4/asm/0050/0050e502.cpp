#include <gp4/gp4.h>

#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int32_t, 0x0065e428)
#define g_nTyreMarks_FarRowRingPos GP4_GLOBAL(uint32_t, 0x0073d1d8)
#define g_dwTyreMarks_SegRecordsMainEndPtr GP4_GLOBAL(uint32_t, 0x0073d20c)
#define g_dwTyreMarks_SegRecordsPitEndPtr GP4_GLOBAL(uint32_t, 0x0073d210)
#define g_abTyreMarks_SegRecords_64each GP4_ARRAY(uint8_t, 0x0073d45c)
#define g_bGfx_D3DModeFlag_AlwaysFF GP4_GLOBAL(uint8_t, 0x007ad869)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_dwTrackSeg_MainFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891504)
#define g_anTyreMarkPal_ListColourRB_32 GP4_ARRAY(uint32_t, 0x0094ac00)
#define g_abTyreMarkPal_ListIdxByRB_4096 GP4_ARRAY(uint8_t, 0x0094b000)
#define g_abTyreMarks_RenderGroupValid_Main GP4_ARRAY(uint8_t, 0x00a676c0)
#define g_abTyreMarks_RenderGroupValid_PitA GP4_ARRAY(uint8_t, 0x00a6782c)
#define g_abTyreMarks_RenderGroupValid_PitB GP4_ARRAY(uint8_t, 0x00a6784c)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define g_bTyreMarksBridge_RowIsPitLane GP4_GLOBAL(uint8_t, 0x00a709fa)

// Size of one track segment record.
static const uint32_t kSegSize = 0x160;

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

// Address of a far row in the current bank; the callee sees the caller's other registers.
static uint32_t FarRowPtr(const gp4::Regs* r, uint32_t row) {
    gp4::Regs st = *r;
    st.eax = row;
    gp4::call_regs(0x0050bfe4, st);    // TyreMarks_FarRowSlotToBankPtr_EAX
    return st.eax;
}

// Gives the segment in ebx the far row (eax + ring position) & 0x1ff of the current view and
// builds its 64 texels from the segment's record: a 3-point blur, 1/2 of its own texel and 1/4 of
// each neighbour's. The neighbour records wrap round the lap on the main track and stop at the
// ends of the pit lane. In Direct3D mode the row is then uploaded. The "row is dirty" bit is
// cleared relative to the end of the row in the bank, not in the segment, as in the original.
// Every general register is preserved (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): the g_* above.
// FUNCTION: GP4 0x0050e502
void __cdecl TyreMarks_FarRow_AssignBuildBlur3Upload_EBX(gp4::Regs* r) {
    const uint32_t segAddr = r->ebx;
    uint8_t* const seg = reinterpret_cast<uint8_t*>(segAddr);
    const uint32_t row = (r->eax + g_nTyreMarks_FarRowRingPos) & 0x1ffu;
    if (currentView == 1) {
        *reinterpret_cast<uint16_t*>(seg + 0x8a) = static_cast<uint16_t>(row);
    } else {
        *reinterpret_cast<uint16_t*>(seg + 0x13e) = static_cast<uint16_t>(row);
    }
    uint8_t* out = reinterpret_cast<uint8_t*>(FarRowPtr(r, row));

    const uint32_t firstRecord = reinterpret_cast<uint32_t>(&g_abTyreMarks_SegRecords_64each[0]);
    const uint32_t mainEnd = g_dwTyreMarks_SegRecordsMainEndPtr;
    const uint32_t pitEnd = g_dwTyreMarks_SegRecordsPitEndPtr;
    const uint32_t own = firstRecord
                         + (static_cast<uint32_t>(*reinterpret_cast<const uint16_t*>(seg + 0x7a)) << 6);
    uint32_t previous = own - 0x40;
    uint32_t next = own + 0x40;
    if (own < mainEnd) {
        if (previous < firstRecord) {
            previous = mainEnd - 0x40;
        }
        if (next >= mainEnd) {
            next = firstRecord;
        }
    } else {
        if (previous < mainEnd) {
            previous = mainEnd;
        }
        if (next >= pitEnd) {
            next = pitEnd - 0x40;
        }
    }

    const uint8_t* ownTexels = reinterpret_cast<const uint8_t*>(own);
    const uint8_t* previousTexels = reinterpret_cast<const uint8_t*>(previous);
    const uint8_t* nextTexels = reinterpret_cast<const uint8_t*>(next);
    for (int32_t i = 0; i < 0x40; i++) {
        uint32_t sum = (g_anTyreMarkPal_ListColourRB_32[previousTexels[i]]
                        + g_anTyreMarkPal_ListColourRB_32[nextTexels[i]]) >> 1;
        sum = (sum + g_anTyreMarkPal_ListColourRB_32[ownTexels[i]]) >> 1;
        const uint32_t colour = ((sum >> 6) & 0xfc0u) | (sum & 0x3fu);
        *out++ = static_cast<uint8_t>(((sum >> 0x13) & 0xe0u) | g_abTyreMarkPal_ListIdxByRB_4096[colour]);
    }
    if (currentView != 1 || *reinterpret_cast<const uint16_t*>(out + 0x13e) == 0xffffu) {
        out[0x9f] &= 0xfb;
    }

    if (g_bGfx_D3DModeFlag_AlwaysFF == 0) {
        return;
    }
    InvalidateRenderGroup(segAddr);
    g_bTyreMarksBridge_RowIsPitLane = segAddr >= g_dwTrackSeg_PitFirstSegPtr ? 1 : 0;
    const uint32_t uploadRow = currentView == 1 ? *reinterpret_cast<const uint16_t*>(seg + 0x8a)
                                                : *reinterpret_cast<const uint16_t*>(seg + 0x13e);
    g_dwBridgeVar_87C = uploadRow;
    g_dwBridgeVar_878 = FarRowPtr(r, uploadRow);
    g_dwBridgeVar_880 = 2;    // far
    gp4::cdecl_<0x004a6130, int>();
}
GP4_IMPL(0x0050e502, TyreMarks_FarRow_AssignBuildBlur3Upload_EBX, "regs(eax:u32{16,0,0x1ff,0x200,0xffffff00}, ebx:rec[0x008943a0,0x160,0..23]) -> (); comfail=off; wall=900; gfields={0x00645950:u32{=0,1,1,2}, 0x0073d1d8:u32{0,1,0x10,0x1ff}, 0x0089441a*24/0x160:u16[0..32], 0x00891504:u32{=0x008943a0}, 0x00891500:u32{=0x008959a0,0x00894ea0}, 0x0073d20c:u32{=0x0073d85c}, 0x0073d210:u32{=0x0073dc9c}, 0x0073d45c*528/4:u32, 0x0094ac00*256/4:u32, 0x0094b000*4096/1:u8, 0x0073d250:u32{=0x0076b6dc,0x007942dc,0x00787cdc,0x007a06dc}, 0x0076b85a*512/0x40:u16{=0,5,0xffff}, 0x00787e5a*512/0x40:u16{=0,5,0xffff}, 0x007ad869:u8{=0,0xff}, 0x0064594c:i32{=1,1,2}, 0x0065d7e8*894/4:i32[0..7], 0x0065e428:u32{=2,3,10,16}, 0x00a64f24:u8{=0,1}, 0x00a64f25:u8{=0,1}, 0x00a64f26:u8{=0,1}, 0x00a60718*26/4:u32{=0x20000000,0x20001000}, 0x00a64798*26/4:u32{=0x20000000,0x20001000}, 0x00a4dc28:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0x400]:{0x38*12/0x4c:ptr[16]:com=IDirect3DTexture8, 0x14*12/0x4c:u32{=0x1a,0}}}}}")
