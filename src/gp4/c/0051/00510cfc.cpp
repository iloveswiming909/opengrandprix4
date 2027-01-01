#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kPalette = 0x007c4d5c;    // g_awPal_Rgb_256x3
static const uint32_t kTarget = 0x00933a14;     // g_awPalSearch_TargetRgb_3
// The palette entry nearest to the target colour.
static __declspec(noinline) uint8_t NearestColour()
{
    gp4::Regs regs = {};
    gp4::call_regs(0x0051b645, regs);  // Pal_FindNearestColourIndex_RetAL
    return static_cast<uint8_t>(regs.eax);
}

static const uint32_t kTable = 0x006e2968;  // one entry for every 16-bit colour
enum { kColours = 0x10000, kFirstColour = 2 };

// Widens 5 bits to 14 by repeating them.
static __forceinline uint16_t Widen(uint32_t value)
{
    return static_cast<uint16_t>(((value << 11) + (value << 5) + 2 * value) >> 2);
}

// Table from the 16-bit colours (5, 6 and 5 bits) to the nearest palette colour; the colours 0 and 1 are not used.
// FUNCTION: GP4 0x00510cfc
void __cdecl Pal_BuildRgb565ToPalIndexTable_64K(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, 0x0096a3d4) = kPalette;  // g_dwPalSearch_PalettePtr
    for (uint32_t colour = 0; colour != kColours; ++colour) {
        GP4_ARRAY(uint16_t, kTarget)[0] = Widen(colour >> 11);
        GP4_ARRAY(uint16_t, kTarget)[1] = static_cast<uint16_t>(((colour >> 5) & 0x3f) << 8);
        GP4_ARRAY(uint16_t, kTarget)[2] = Widen(colour & 0x1f);
        uint8_t nearest = NearestColour();
        if (nearest < kFirstColour) nearest = kFirstColour;
        GP4_ARRAY(uint8_t, kTable)[colour] = nearest;
    }
}
GP4_IMPL(0x00510cfc, Pal_BuildRgb565ToPalIndexTable_64K, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x51b645; maxinsn=80000000; wall=3600")
