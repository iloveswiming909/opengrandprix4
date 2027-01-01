#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kGreen = 0x318, kRed = 0x6000, kFullScale = 0xd70, kItemVariable = 0xe };

static __declspec(noinline) int32_t ReadVariable(gp4::Regs* r)
{
    r->ebx = GP4_FIELD(uint32_t, r->esi, kItemVariable);
    gp4::call_regs(0x00539944, *r);  // MenuItem_GetVarUnsigned_EBX_RetEAX
    return static_cast<int32_t>(r->eax);
}

static __declspec(noinline) void DrawGauge(gp4::Regs* r, int32_t level, uint32_t colour)
{
    r->eax = level;
    r->ebx = colour;
    gp4::call_regs(0x0053bdcd, *r);  // MenuDraw_VerticalGauge_EAXlevel_EBXcolour_DLside
}

enum { kLimit = 0x1428, kGood = 0xa14 };

// Gauge of the plank: how far the thickness is above the limit, red when it gets close. dl is the side of the scale.
// FUNCTION: GP4 0x0053bd15
void __cdecl MenuDraw_PlankGauge_DLside(gp4::Regs* r)
{
    int32_t left = ReadVariable(r) - kLimit;
    if (left < 0) left = 0;
    if (left > kFullScale) left = kFullScale;
    DrawGauge(r, left, left >= kGood ? kGreen : kRed);
}
GP4_IMPL(0x0053bd15, MenuDraw_PlankGauge_DLside, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x40]:bytes, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x539944+0x53bdcd")
