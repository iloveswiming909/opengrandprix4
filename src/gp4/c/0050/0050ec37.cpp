#include <gp4/gp4.h>

#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define g_dwTyreMarks_NewWindowCentrePtr GP4_GLOBAL(uint32_t, 0x0073d1d0)
#define g_nTyreMarks_Val100_NoReader GP4_GLOBAL(int32_t, 0x0073d234)
#define g_dwTrackSeg_MainLastSegOffsetFromBase GP4_GLOBAL(uint32_t, 0x00866ec4)
#define g_dwTrackSeg_MainLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ecc)
#define g_dwTrackSeg_PitLastSegPtr GP4_GLOBAL(uint32_t, 0x00866ef8)
#define g_dwTrackSeg_PitFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891500)
#define g_dwTrackSeg_MainFirstSegPtr GP4_GLOBAL(uint32_t, 0x00891504)

// Size of one track segment record.
static const uint32_t kSegSize = 0x160;

// The segment distance bytes before centre: wraps on the main track, stops at the first segment of
// the pit lane.
static uint32_t WindowStart(uint32_t centre, uint32_t distance) {
    const bool onMain = centre < g_dwTrackSeg_PitFirstSegPtr;
    uint32_t seg = centre - distance;
    if (onMain) {
        if (seg < g_dwTrackSeg_MainFirstSegPtr) {
            seg += g_dwTrackSeg_MainLastSegOffsetFromBase;
        }
    } else if (seg < g_dwTrackSeg_PitFirstSegPtr) {
        seg = g_dwTrackSeg_PitFirstSegPtr;
    }
    return seg;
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

// Fills the three main track row windows around a new window centre: 512 far rows (5-point blur),
// 32 middle rows and, unless this is view 2, 8 near rows. The row builders take the row's offset
// from the ring position in eax and the segment in ebx (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): the g_* above.
// The Direct3D upload of the row builders is off in the generated cases (0x007ad869 = 0).
// FUNCTION: GP4 0x0050ec37
void __cdecl TyreMarks_InitialFillSlotWindows(gp4::Regs* r) {
    g_nTyreMarks_Val100_NoReader = 0x100;

    r->ebx = WindowStart(g_dwTyreMarks_NewWindowCentrePtr, 256 * kSegSize);
    r->eax = static_cast<uint32_t>(-256);
    for (r->ecx = 512; r->ecx != 0; r->ecx--) {
        gp4::call_regs(0x0050e6ce, *r);    // TyreMarks_FarRow_AssignBuildBlur5Upload_EBX
        r->eax++;
        r->ebx = NextSeg(r->ebx);
    }

    r->ebx = WindowStart(g_dwTyreMarks_NewWindowCentrePtr, 16 * kSegSize);
    r->eax = static_cast<uint32_t>(-16);
    for (r->ecx = 32; r->ecx != 0; r->ecx--) {
        gp4::call_regs(0x0050e321, *r);    // TyreMarks_MidRow_AssignBuildUpload_EBX
        r->eax++;
        r->ebx = NextSeg(r->ebx);
    }

    if (currentView <= 1) {
        r->ebx = WindowStart(g_dwTyreMarks_NewWindowCentrePtr, 4 * kSegSize);
        r->eax = static_cast<uint32_t>(-4);
        for (r->ecx = 8; r->ecx != 0; r->ecx--) {
            gp4::call_regs(0x0050e938, *r);    // TyreMarks_NearRow_AssignBuildUpload_EBX
            r->eax++;
            r->ebx = NextSeg(r->ebx);
        }
    }
}
GP4_IMPL(0x0050ec37, TyreMarks_InitialFillSlotWindows, "regs() -> (); cases=16; maxinsn=20000000; wall=3600; gfields={0x00645950:i32{=0,1,1,2}, 0x0065e428:u32{=2,3,10,16}, 0x007ad869:u8{=0}, 0x007ad894:u32{=0,9}, 0x0073d1d0:u32{=0x008943a0,0x00894500,0x00895160,0x008ae020,0x008c7880,0x008c7b40,0x008c7e00,0x008c9b80,0x008d46c0}, 0x0073d1d8:u32{=0,1,0xff,0x100,0x1ff}, 0x0073d241:u8{=0,0xff}, 0x0073d250:u32{=0x0076b6dc,0x007942dc,0x00787cdc,0x007a06dc}, 0x0073d254:u32{=0x007674dc,0x007900dc,0x00783adc,0x0079c4dc}, 0x0073d258:u32{=0x007572dc,0x007738dc}, 0x00891504:u32{=0x008943a0}, 0x00866ecc:u32{=0x008c7ca0}, 0x00866ec4:u32{=0x00033900}, 0x00891500:u32{=0x008c7e00,0x008c7e00,0x008943a0}, 0x00866ef8:u32{=0x008d4820}, 0x0073d20c:u32{=0x0073d85c}, 0x0073d210:u32{=0x0073dc9c}, 0x0073d198:i32[-300..300], 0x0073d45c*528/4:u32, 0x0094ac00*256/4:u32, 0x0094b000*4096/1:u8, 0x0066d8d0:i32{=0}, 0x009e21b6:u16{=0xffff}, 0x009e21ba:u16{=0xffff}, 0x009e21c2:u16{=0xffff}, 0x009e2398:u16{=0xffff}, 0x009e239a:u16{=0xffff}, 0x009e239c:u16{=0xffff}, 0x009e23a0:u16{=0xffff}, 0x009e23a2:u16{=0xffff}, 0x0089441a*748/0x160:u16[0..32], 0x00894428*748/0x160:u16{=0,5,0xffff}, 0x0089442a*748/0x160:u16{=0,5,0xffff}, 0x00894438*748/0x160:u32{=0}, 0x0089443c*748/0x160:u16{=0,5,0xffff}, 0x0089443f*748/0x160:u8, 0x008944d8*748/0x160:u16{=0,5,0xffff}, 0x008944de*748/0x160:u16{=0,5,0xffff}}")
