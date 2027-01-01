#include <gp4/gp4.h>
#include <gp4/flags.h>

// Builds the tyre marks of the middle row when the segment ebx is in the pit lane.
// FUNCTION: GP4 0x0050f83d
void __cdecl TyreMarks_PitInner_MidRow_EBX(gp4::Regs* r)
{
    const uint32_t segment = r->ebx;
    const uint32_t first = GP4_GLOBAL(uint32_t, 0x00868500);  // g_dwPitSeg_FirstPlus4SegPtr
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(segment, first));
    if (segment < first) return;
    const uint32_t last = GP4_GLOBAL(uint32_t, 0x00868504);  // g_dwPitSeg_LastMinus4SegPtr
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(segment, last));
    if (segment >= last) return;
    gp4::call_regs(0x0050e321, *r);  // TyreMarks_MidRow_AssignBuildUpload_EBX
}
GP4_IMPL(0x0050f83d, TyreMarks_PitInner_MidRow_EBX, "regs(eax:u32, ebx:u32{=0,0x1000,0x1800,0x1fff,0x2000,0x2800,0x3000,0x4000}, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x50e321; gfields={0x00868500:u32{=0x1000,0x2000}, 0x00868504:u32{=0x2000,0x3000}}")
