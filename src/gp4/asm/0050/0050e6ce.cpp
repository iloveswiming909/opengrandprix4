#include <gp4/gp4.h>
#include <gp4/flags.h>

#define currentView GP4_GLOBAL(uint32_t, 0x00645950)
#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int32_t, 0x0065e428)
#define g_nTyreMarks_FarRowRingPos GP4_GLOBAL(uint32_t, 0x0073d1d8)
#define g_dwTyreMarks_SegRecordsMainEndPtr GP4_GLOBAL(uint32_t, 0x0073d20c)
#define g_dwTyreMarks_SegRecordsPitEndPtr GP4_GLOBAL(uint32_t, 0x0073d210)
#define g_nTyreMarks_Blur5_OffsMinus2 GP4_GLOBAL(int32_t, 0x0073d214)
#define g_nTyreMarks_Blur5_OffsMinus1 GP4_GLOBAL(int32_t, 0x0073d218)
#define g_nTyreMarks_Blur5_OffsPlus1 GP4_GLOBAL(int32_t, 0x0073d21c)
#define g_nTyreMarks_Blur5_OffsPlus2 GP4_GLOBAL(int32_t, 0x0073d220)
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

// pushal/popal wrapper: assigns the far tyre-mark row in the segment record at ebx (field 0x8a
// for view 1, else 0x13e) to the ring row (eax + ring pos) & 0x1ff, then builds a 64-texel row
// by blurring the seg record's five neighbours (own, -1, +1 weight 1/4, -2, +2 weight 1/8) and
// uploads it to the far-row bank. Under the always-FF D3D flag it also invalidates the seg's
// render group and posts the row to the texture-bridge vars. All registers are preserved; the
// flags left are those of the D3D-flag cmp (early out) or of the bridge callee.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): currentView,
// g_nTrackRender_SegsPerGroup, the tyre-mark globals, g_dwTrackSeg_* and g_abTyreMarks_*.
// FUNCTION: GP4 0x0050e6ce
void __cdecl TyreMarks_FarRow_AssignBuildBlur5Upload_EBX(gp4::Regs* r) {
    uint8_t* const seg = reinterpret_cast<uint8_t*>(r->ebx);
    const uint32_t row = (r->eax + g_nTyreMarks_FarRowRingPos) & 0x1ffu;
    if (currentView == 1) {
        *reinterpret_cast<uint16_t*>(seg + 0x8a) = static_cast<uint16_t>(row);
    } else {
        *reinterpret_cast<uint16_t*>(seg + 0x13e) = static_cast<uint16_t>(row);
    }
    gp4::Regs c = *r;
    c.eax = row;
    gp4::call_regs(0x0050bfe4, c);
    uint8_t* out = reinterpret_cast<uint8_t*>(c.eax);

    const uint32_t recsBase = reinterpret_cast<uint32_t>(&g_abTyreMarks_SegRecords_64each[0]);
    const uint32_t recs = recsBase +
        (static_cast<uint32_t>(*reinterpret_cast<const uint16_t*>(seg + 0x7a)) << 6);
    const uint32_t mainEnd = g_dwTyreMarks_SegRecordsMainEndPtr;
    const uint32_t pitEnd = g_dwTyreMarks_SegRecordsPitEndPtr;

    uint32_t p = recs;
    if (p < mainEnd) {
        p -= 0x40;
        if (p < recsBase) p = mainEnd - 0x40;
    } else {
        p -= 0x40;
        if (p < mainEnd) p = mainEnd;
    }
    g_nTyreMarks_Blur5_OffsMinus1 = static_cast<int32_t>(p - recs);

    const uint32_t pm1 = p;
    if (pm1 < mainEnd) {
        p = pm1 - 0x40;
        if (p < recsBase) p = mainEnd - 0x40;
    } else {
        p = pm1 - 0x40;
        if (p < mainEnd) p = mainEnd;
    }
    g_nTyreMarks_Blur5_OffsMinus2 = static_cast<int32_t>(p - recs);

    uint32_t q = recs;
    if (q < mainEnd) {
        q += 0x40;
        if (q >= mainEnd) q = recsBase;
    } else {
        q += 0x40;
        if (q >= pitEnd) q = pitEnd - 0x40;
    }
    g_nTyreMarks_Blur5_OffsPlus1 = static_cast<int32_t>(q - recs);

    const uint32_t qp1 = q;
    if (qp1 < mainEnd) {
        q = qp1 + 0x40;
        if (q >= mainEnd) q = recsBase;
    } else {
        q = qp1 + 0x40;
        if (q >= pitEnd) q = pitEnd - 0x40;
    }
    g_nTyreMarks_Blur5_OffsPlus2 = static_cast<int32_t>(q - recs);

    const uint8_t* s = reinterpret_cast<const uint8_t*>(recs);
    for (int32_t i = 0x40; i != 0; --i) {
        uint32_t sum = (g_anTyreMarkPal_ListColourRB_32[s[g_nTyreMarks_Blur5_OffsMinus2]] +
                        g_anTyreMarkPal_ListColourRB_32[s[g_nTyreMarks_Blur5_OffsPlus2]]) >> 1;
        sum += g_anTyreMarkPal_ListColourRB_32[s[0]];
        sum += g_anTyreMarkPal_ListColourRB_32[s[g_nTyreMarks_Blur5_OffsMinus1]];
        sum += g_anTyreMarkPal_ListColourRB_32[s[g_nTyreMarks_Blur5_OffsPlus1]];
        sum >>= 2;
        const uint32_t index = ((sum >> 6) & 0xfc0u) | (sum & 0x3fu);
        *out++ = static_cast<uint8_t>(((sum >> 0x13) & 0xe0u) |
                                      g_abTyreMarkPal_ListIdxByRB_4096[index]);
        ++s;
    }

    if (currentView != 1 || *reinterpret_cast<const uint16_t*>(out + 0x13e) == 0xffffu) {
        out[0x9f] &= 0xfb;
    }

    const uint8_t d3d = g_bGfx_D3DModeFlag_AlwaysFF;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(d3d, 0));
    if (d3d == 0) {
        return;
    }

    const uint32_t rec32 = r->ebx;
    const uint32_t pitFirst = g_dwTrackSeg_PitFirstSegPtr;
    int32_t rem;
    if (rec32 < pitFirst) {
        const int32_t segIndex = gp4::idiv64(
            static_cast<int64_t>(rec32 - g_dwTrackSeg_MainFirstSegPtr), 0x160, &rem);
        const int32_t group = gp4::idiv64(segIndex, g_nTrackRender_SegsPerGroup, &rem);
        g_abTyreMarks_RenderGroupValid_Main[group] = 0;
    } else {
        const int32_t segIndex = gp4::idiv64(
            static_cast<int64_t>(rec32 - pitFirst), 0x160, &rem);
        const int32_t group = gp4::idiv64(segIndex, g_nTrackRender_SegsPerGroup, &rem);
        g_abTyreMarks_RenderGroupValid_PitA[group] = 0;
        g_abTyreMarks_RenderGroupValid_PitB[group] = 0;
    }
    g_bTyreMarksBridge_RowIsPitLane = rec32 >= pitFirst ? 1 : 0;

    const uint32_t row2 = currentView == 1
        ? *reinterpret_cast<const uint16_t*>(seg + 0x8a)
        : *reinterpret_cast<const uint16_t*>(seg + 0x13e);
    g_dwBridgeVar_87C = row2;
    gp4::Regs c2 = *r;
    c2.eax = row2;
    gp4::call_regs(0x0050bfe4, c2);
    g_dwBridgeVar_878 = c2.eax;
    g_dwBridgeVar_880 = 2;
    gp4::call_regs(0x004a6130, c2);
    r->eflags = c2.eflags;
}
GP4_IMPL(0x0050e6ce, TyreMarks_FarRow_AssignBuildBlur5Upload_EBX, "regs(eax:u32{0,16,0x1ff,0x200,0x100,0xffffff00}, ebx:rec[0x8943a0,0x160,0..8], ecx:u32) -> (eax, ecx, cf, pf, af, zf, sf, of); globals=fuzz:i32; comfail=off; gfields={0x00645950:u32{=0,1}, 0x0065e428:u32{=1,2,3,16}, 0x007ad869:u8{=0,0xff}, 0x00891500:u32{=0x00894660,0x00894920}, 0x00891504:u32{=0x008943a0}, 0x0073d20c:u32{=0x0073d85c}, 0x0073d210:u32{=0x0073dc9c}, 0x0073d250:ptr[0x12000]:bytes, 0x0073d45c*528/4:u32, 0x0089441a*9/352:u16[0..32], 0x0094ac00*256/4:u32, 0x0094b000*4096/1:u8, 0x0064594c:i32[1..2], 0x00a64f24:u8{=0,1}, 0x00a64f25:u8{=0,1}, 0x00a64f26:u8{=0,1}, 0x0065e414*5/4:i32[0..7], 0x0065e42c*93/4:i32[0..7], 0x00a60718*26/4:u32{=0x20000000,0x20001000}, 0x00a64798*26/4:u32{=0x20000000,0x20001000}, 0x00a4dc28:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0x400]:{0x38*13/0x4c:ptr[16]:com=IDirect3DTexture8, 0x14*13/0x4c:u32{=0x1a,0}}}}}")
