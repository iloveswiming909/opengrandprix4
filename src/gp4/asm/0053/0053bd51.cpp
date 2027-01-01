#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kBlack = 0, kRed = 0x6000, kFullScale = 0xd70, kItemVariable = 0xe };

static __declspec(noinline) int32_t ReadVariable(gp4::Regs* r)
{
    r->ebx = GP4_FIELD(uint32_t, r->esi, kItemVariable);
    gp4::call_regs(0x00539944, *r);  // MenuItem_GetVarUnsigned_EBX_RetEAX
    return static_cast<int32_t>(r->eax);
}

static __declspec(noinline) void DrawGauge(gp4::Regs* r, int32_t level, uint32_t colour)
{
    if (level < 0) level = 0;
    if (level > kFullScale) level = kFullScale;
    r->eax = level;
    r->ebx = colour;
    gp4::call_regs(0x0053bdcd, *r);  // MenuDraw_VerticalGauge_EAXlevel_EBXcolour_DLside
}

enum { kWorn = 0x866 };

// Gauge of a tyre: what is left of the tread, red from 0x866 of wear on. The scale is on the right.
// FUNCTION: GP4 0x0053bd51
void __cdecl MenuDraw_TyreWearGauge_ScaleRight(gp4::Regs* r)
{
    const uint32_t wear = ReadVariable(r);
    r->edx = (r->edx & 0xffffff00u) | 0u;
    DrawGauge(r, static_cast<int32_t>(kFullScale - wear), wear >= kWorn ? kRed : kBlack);
}
GP4_IMPL(0x0053bd51, MenuDraw_TyreWearGauge_ScaleRight, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x40]:bytes, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x539944+0x53bdcd")
