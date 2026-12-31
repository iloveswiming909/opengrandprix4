#include <gp4/gp4.h>

#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int32_t, 0x0065e428)
#define g_nTyreMarks_FarRowRingPos GP4_GLOBAL(uint32_t, 0x0073d1d8)
#define g_bTyreMarks_BankIsPitLane GP4_GLOBAL(uint8_t, 0x0073d241)
#define g_bGfx_D3DModeFlag_AlwaysFF GP4_GLOBAL(uint8_t, 0x007ad869)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_dwTrackSeg_MainFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891504)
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

// Gives the segment in ebx the middle row (eax + ring position) & 0x1f of the current view, drops
// its near row and builds the row in layers: shade codes from the wetness, base pattern, dry
// racing line, track edges (main track only), painted markings and tyre marks. In Direct3D mode
// the row is then uploaded. The "row is dirty" bit is cleared relative to the row in the bank, not
// in the segment, as in the original. Every general register is preserved (after gp4-decomp's
// note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): the g_* above.
// The generated cases pin the texture descriptors at 0x009e21b6.. to "none" and give the segments
// no painted markings (+0x98 = 0), as for the accepted near row builder 0x0050e938.
// FUNCTION: GP4 0x0050e321
void __cdecl TyreMarks_MidRow_AssignBuildUpload_EBX(gp4::Regs* r) {
    const uint32_t segAddr = r->ebx;
    uint8_t* const seg = reinterpret_cast<uint8_t*>(segAddr);
    gp4::Regs st = *r;
    st.eax = (r->eax + g_nTyreMarks_FarRowRingPos) & 0x1fu;
    if (currentView == 1) {
        *reinterpret_cast<uint16_t*>(seg + 0x9c) = static_cast<uint16_t>(st.eax);
    } else {
        *reinterpret_cast<uint16_t*>(seg + 0x138) = static_cast<uint16_t>(st.eax);
    }
    *reinterpret_cast<uint16_t*>(seg + 0x88) = 0xffff;
    InvalidateRenderGroup(segAddr);

    gp4::call_regs(0x0050bf6f, st);    // TyreMarks_MidRowSlotToBankPtr_EAX
    st.edi = st.eax;
    gp4::call_regs(0x00550be1, st);    // TyreMarks_CalcShadeCodesFromSectorWetness_EBX
    gp4::call_regs(0x0050d0fa, st);    // TyreMarks_MidRow_FillBasePattern_EBX_EDI
    gp4::call_regs(0x0050d745, st);    // TyreMarks_MidRow_DrawDryRacingLine_EBX_EDI
    if (g_bTyreMarks_BankIsPitLane == 0) {
        gp4::call_regs(0x0050d8a3, st);    // TyreMarks_MidRow_ShadeTrackEdges_EBX_EDI
    }
    gp4::call_regs(0x0050e185, st);    // TyreMarks_MidRow_PaintAllTrackDecalsOfSeg_EBX_EDI
    gp4::call_regs(0x0050c846, st);    // TyreMarks_MidRow_DrawSectorMarks_EBX_EDI
    uint8_t* const rowTexels = reinterpret_cast<uint8_t*>(st.edi);
    if (currentView != 1 || *reinterpret_cast<const uint16_t*>(rowTexels + 0x138) == 0xffffu) {
        rowTexels[0x9f] &= 0xfd;
    }

    if (g_bGfx_D3DModeFlag_AlwaysFF == 0) {
        return;
    }
    InvalidateRenderGroup(segAddr);
    g_bTyreMarksBridge_RowIsPitLane = segAddr >= g_dwTrackSeg_PitFirstSegPtr ? 1 : 0;
    st = *r;
    st.eax = currentView == 1 ? *reinterpret_cast<const uint16_t*>(seg + 0x9c)
                              : *reinterpret_cast<const uint16_t*>(seg + 0x138);
    g_dwBridgeVar_87C = st.eax;
    gp4::call_regs(0x0050bf6f, st);
    g_dwBridgeVar_878 = st.eax;
    g_dwBridgeVar_880 = 1;    // middle
    gp4::cdecl_<0x004a6130, int>();
}
GP4_IMPL(0x0050e321, TyreMarks_MidRow_AssignBuildUpload_EBX, "regs(eax:u32{16,0xfffffff0}, ebx:rec[0x008943a0,0x160,0..23], ecx:u32) -> (eax, ecx); comfail=off; wall=900; gfields={0x00645950:u32{=0,1,1,2}, 0x0073d1d8:u32{0,1,0x10,0x1ff}, 0x0073d241:u8{=0,0xff}, 0x008943a0*4096/2:i16[-3000..3000], 0x008963a0*128/2:i16[-3000..3000], 0x008943a4*24/0x160:i16[-60..60], 0x008943a8*24/0x160:i16[-60..60], 0x0089441a*24/0x160:u16[0..32], 0x00894438*24/0x160:u32{=0}, 0x00891504:u32{=0x008943a0}, 0x00891500:u32{=0x008959a0,0x00894ea0}, 0x0073d198:i32[-300..300], 0x009e21b6:u16{=0xffff}, 0x009e21ba:u16{=0xffff}, 0x009e21c2:u16{=0xffff}, 0x009e2398:u16{=0xffff}, 0x009e239a:u16{=0xffff}, 0x009e239c:u16{=0xffff}, 0x009e23a0:u16{=0xffff}, 0x009e23a2:u16{=0xffff}, 0x0066d8d0:u32{=0,1,0x1f40,0x2000,0x270e,0x270f,0x2710}, 0x00675a88*48/10:u16{=0,0,0x1388,0x2000,0x270e}, 0x00675a8a*48/10:u16{=0x1388,0x2000,0x270e}, 0x00948658*128/4:u32, 0x0073d254:u32{=0x007674dc,0x007900dc,0x00783adc,0x0079c4dc}, 0x007ad869:u8{=0,0xff}, 0x0064594c:i32{=1,1,2}, 0x0065d7e8*894/4:i32[0..7], 0x0065e428:u32{=2,3,10,16}, 0x00a64f24:u8{=0,1}, 0x00a64f25:u8{=0,1}, 0x00a64f26:u8{=0,1}, 0x00a60718*26/4:u32{=0x20000000,0x20001000}, 0x00a64798*26/4:u32{=0x20000000,0x20001000}, 0x00a4dc28:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0x400]:{0x38*12/0x4c:ptr[16]:com=IDirect3DTexture8, 0x14*12/0x4c:u32{=0x1a,0}}}}}")
