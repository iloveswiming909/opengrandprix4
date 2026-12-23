#include <gp4/gp4.h>
#include <gp4/flags.h>

#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int32_t, 0x0065e428)
#define g_nTyreMarks_FarRowRingPos GP4_GLOBAL(uint32_t, 0x0073d1d8)
#define g_bTyreMarks_BankIsPitLane GP4_GLOBAL(uint8_t, 0x0073d241)
#define g_bGfx_D3DModeFlag_AlwaysFF GP4_GLOBAL(uint8_t, 0x007ad869)
#define trackIndex GP4_GLOBAL(int32_t, 0x007ad894)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_dwTrackSeg_MainFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891504)
#define g_abTyreMarks_RenderGroupValid_Main GP4_ARRAY(uint8_t, 0x00a676c0)
#define g_abTyreMarks_RenderGroupValid_PitA GP4_ARRAY(uint8_t, 0x00a6782c)
#define g_abTyreMarks_RenderGroupValid_PitB GP4_ARRAY(uint8_t, 0x00a6784c)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define g_bTyreMarksBridge_RowIsPitLane GP4_GLOBAL(uint8_t, 0x00a709fa)

// Builds and uploads one near row of the tyre-mark texture for the segment in
// EBX: stores the ring row number at seg+0x88, runs the row painters, clears
// the row's dirty bit, and in D3D mode marks the render group invalid and
// hands the row (878 row pointer, 87C row number, 880 level) to the upload
// routine. On track index 9 the edge check compares the row number seg+0x88
// (always 0..7 after the store above) against 0x28..0x343, so that track gets
// no near row edges (after gp4-decomp's note, deoka31).
// The original wraps the body in pushal/popa pairs: every register comes back
// as it went in; the callers read eax and ecx (their own values) and the flags
// the last instruction leaves.
// FUNCTION: GP4 0x0050e938
void __cdecl TyreMarks_NearRow_AssignBuildUpload_EBX(gp4::Regs* r) {
    uint8_t* const seg = reinterpret_cast<uint8_t*>(r->ebx);
    gp4::Regs c = *r;

    // seg+0x88 = (eax + FarRowRingPos) & 7   (word store of the masked value)
    c.eax = (c.eax + g_nTyreMarks_FarRowRingPos) & 7u;
    *reinterpret_cast<uint16_t*>(seg + 0x88) = static_cast<uint16_t>(c.eax);

    gp4::call_regs(0x0050c04d, c);   // NearRowSlotToBankPtr: eax -> bank pointer
    c.edi = c.eax;                   // mov edi, eax
    gp4::call_regs(0x00550be1, c);   // CalcShadeCodesFromSectorWetness
    gp4::call_regs(0x0050d178, c);   // FillBasePattern

    if (currentView <= 1) {          // cmp [currentView],1 ; jg skip
        gp4::call_regs(0x0050daee, c);   // DrawDryRacingLine
        bool edges;
        if (trackIndex == 9) {       // cmp [trackIndex],9 ; jne pit-lane check
            // movzx zero-extends, so the signed jle/jg see a non-negative value
            const uint32_t row = *reinterpret_cast<uint16_t*>(seg + 0x88);
            edges = row > 0x28 && row <= 0x343;
        } else {
            edges = true;
        }
        if (edges && g_bTyreMarks_BankIsPitLane == 0) {
            gp4::call_regs(0x0050dd18, c);   // ShadeTrackEdges
        }
        gp4::call_regs(0x0050e2da, c);   // PaintAllTrackDecalsOfSeg
        gp4::call_regs(0x0050d221, c);   // AddGrainFromTex34B
        gp4::call_regs(0x0050c88c, c);   // DrawSectorMarks
    }

    // and byte ptr [edi+0x9f], 0xfe  (edi is the call chain's leftover)
    *reinterpret_cast<uint8_t*>(c.edi + 0x9f) &= 0xfe;

    // popal: every register is back to its entry value; only flags carry on.
    if (g_bGfx_D3DModeFlag_AlwaysFF != 0) {   // cmp byte ; je exit
        const uint32_t pitFirst = g_dwTrackSeg_PitFirstSegPtr;
        int32_t group;
        int32_t rem;
        if (r->ebx >= pitFirst) {            // cmp ebx, pitFirst ; jb main (unsigned)
            // edx:eax idiv sequence with edx = 0: zero-extended 32-bit dividend
            const int32_t q = gp4::idiv64(
                static_cast<int64_t>(static_cast<uint64_t>(r->ebx - pitFirst)), 0x160, &rem);
            group = gp4::idiv64(static_cast<int64_t>(static_cast<uint32_t>(q)),
                                g_nTrackRender_SegsPerGroup, &rem);
            g_abTyreMarks_RenderGroupValid_PitA[group] = 0;
            g_abTyreMarks_RenderGroupValid_PitB[group] = 0;
        } else {
            const uint32_t mainFirst = g_dwTrackSeg_MainFirstSegPtr;
            const int32_t q = gp4::idiv64(
                static_cast<int64_t>(static_cast<uint64_t>(r->ebx - mainFirst)), 0x160, &rem);
            group = gp4::idiv64(static_cast<int64_t>(static_cast<uint32_t>(q)),
                                g_nTrackRender_SegsPerGroup, &rem);
            g_abTyreMarks_RenderGroupValid_Main[group] = 0;
        }
        // popal: registers back to the entry image again
        g_bTyreMarksBridge_RowIsPitLane = static_cast<uint8_t>(r->ebx >= pitFirst);
        const uint32_t row = *reinterpret_cast<uint16_t*>(seg + 0x88);   // movzx eax, word
        g_dwBridgeVar_87C = row;
        gp4::Regs c2 = *r;                   // entry image, eax = row number
        c2.eax = row;
        gp4::call_regs(0x0050c04d, c2);      // NearRowSlotToBankPtr again
        g_dwBridgeVar_878 = c2.eax;
        g_dwBridgeVar_880 = 0;
        gp4::call_regs(0x004a6130, c2);      // upload the row; its leftover flags are ours
        r->eflags = gp4::flags::merge(r->eflags, c2.eflags);
    } else {
        // je taken: flags of cmp byte [D3DModeFlag],0 with the byte equal to 0
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(0, 0));
    }
    // r->eax, r->ecx and every other register keep their entry values (popal).
}
// Spec note: the descriptor word table at 0x009e1b20 is pinned to 0xffff, so every
// texture painter early-returns; strengthen 0x009e1b20: layout for the desc-offset words
// (u16 per texture id) and the 0x006975ec pointer table to exercise them.
// Spec note: the texture descriptor words are pinned to 0xffff, so every texture
// painter early-returns and the decal walk sees a null start index; strengthen
// 0x009e1b20: layout for the desc-offset words (u16 per texture id) plus the
// 0x006975ec pointer table and the record fields to exercise them.
GP4_IMPL(0x0050e938, TyreMarks_NearRow_AssignBuildUpload_EBX, "regs(eax:u32{4,0xfffffffc}, ebx:rec[0x008943a0,0x160,0..7], ecx:u32) -> (eax, ecx, cf, pf, af, zf, sf, of); comfail=off; wall=900; gfields={0x00645950:u32{=0,1,2}, 0x007ad869:u8{=0,0xff}, 0x007ad894:u32{=9,0}, 0x0073d241:u8{=0,0xff}, 0x00891500:u32{=0x00894660,0x00894920}, 0x00891504:u32{=0x008943a0}, 0x0073d258:ptr[0x11000]:bytes, 0x0066d8d0:i32{=0}, 0x009e21b6:u16{=0xffff}, 0x009e21ba:u16{=0xffff}, 0x009e21c2:u16{=0xffff}, 0x009e2398:u16{=0xffff}, 0x009e239a:u16{=0xffff}, 0x009e239c:u16{=0xffff}, 0x009e23a0:u16{=0xffff}, 0x009e23a2:u16{=0xffff}, 0x00894438:u32{=0}, 0x00894598:u32{=0}, 0x008946f8:u32{=0}, 0x00894858:u32{=0}, 0x008949b8:u32{=0}, 0x00894b18:u32{=0}, 0x00894c78:u32{=0}, 0x00894dd8:u32{=0}, 0x0065d7e8*894/4:i32[0..7], 0x0065e428:u32{=1,2,3,16}, 0x0064594c:i32[1..2], 0x00a64f24:u8{=0,1}, 0x00a64f25:u8{=0,1}, 0x00a64f26:u8{=0,1}, 0x00a60718*26/4:u32{=0x20000000,0x20001000}, 0x00a64798*26/4:u32{=0x20000000,0x20001000}, 0x00a4dc28:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0x2f8]:{0x38*8/0x4c:ptr[16]:com=IDirect3DTexture8, 0x14*8/0x4c:u32[0..0x1a]}}}}")
