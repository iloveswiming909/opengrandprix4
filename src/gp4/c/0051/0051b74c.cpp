#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kHsv = 0x007c535c;   // g_awPal_Hsv_256x3
static const uint32_t kRgb = 0x007c4d5c;   // g_awPal_Rgb_256x3
static const uint32_t kVga = 0x007c595c;   // g_abPal_FadeInVga6Bit_256x3
enum { kColours = 0x100 };

static __declspec(noinline) void SetBuffers(gp4::Regs* r, uint32_t from, uint32_t to)
{
    r->esi = from;
    r->edi = to;
}

// Builds the palette and every table made from it: haze, brightness, the palettes for the screen and the nearest colours.
// FUNCTION: GP4 0x0051b74c
void __cdecl Pal_BuildRgbPaletteAndColourTables(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    regs.ecx = kColours;
    regs.eax = 0;
    gp4::call_regs(0x0051b7cb, regs);  // Pal_RemovedInitStep_RetStub
    gp4::call_regs(0x0051bb70, regs);  // Pal_BuildBlendedHazeEntriesA8toEF
    SetBuffers(&regs, kHsv, kRgb);
    gp4::call_regs(0x0051b1b5, regs);  // Pal_Convert256_HsvToRgbWords_ESI_EDI
    gp4::call_regs(0x0051b72e, regs);  // Pal_RemovedStep_RetStub
    gp4::call_regs(0x0051b814, regs);  // PalHaze_BuildAllHazeFadeTables
    gp4::call_regs(0x0051bd23, regs);  // PalShade_BuildBrightnessShadeTable_32x256
    gp4::call_regs(0x0051b7cd, regs);  // PalShade_ApplyHazeLevelsToShadeTable
    SetBuffers(&regs, kHsv, kVga);
    gp4::call_regs(0x0051b1ca, regs);  // Pal_Convert256_HsvTo8BitRgb_ESI_EDI
    SetBuffers(&regs, kVga, kHsv);
    gp4::call_regs(0x0051b1a0, regs);  // Pal_Convert256_8BitRgbToHsv_ESI_EDI
    SetBuffers(&regs, kVga, kVga);
    gp4::call_regs(0x0051b1e4, regs);  // Pal_Convert256_8BitTo6BitRgb_ESI_EDI
    gp4::call_regs(0x00550a1e, regs);  // Pal_BuildDarkenedRemapTable_NoReader
    if (GP4_GLOBAL(uint8_t, 0x007ad869) != 0)  // g_bGfx_D3DModeFlag_AlwaysFF
        gp4::call_regs(0x00510cd5, regs);  // Pal_BuildRgb565Palette256
    gp4::call_regs(0x00510cfc, regs);  // Pal_BuildRgb565ToPalIndexTable_64K
    r->eflags = regs.eflags;
}
GP4_IMPL(0x0051b74c, Pal_BuildRgbPaletteAndColourTables, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x51bb70+0x51b1b5+0x51b814+0x51bd23+0x51b7cd+0x51b1ca+0x51b1a0+0x51b1e4+0x550a1e+0x510cd5+0x510cfc; gfields={0x007ad869:u8{=0,0xff}}")
