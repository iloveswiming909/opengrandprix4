#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kPalette = 0x007c4d5c;    // g_awPal_Rgb_256x3
static const uint32_t kTarget = 0x00933a14;     // g_awPalSearch_TargetRgb_3
static const uint32_t kColourList = 0x00948b80; // g_abTyreMarks_ColourList_32

static __forceinline uint16_t Palette(uint32_t colour, int part) { return GP4_ARRAY(uint16_t, kPalette)[colour * 3 + part]; }

// The palette entry nearest to the target colour.
static __declspec(noinline) uint8_t NearestColour()
{
    gp4::Regs regs = {};
    gp4::call_regs(0x0051b645, regs);  // Pal_FindNearestColourIndex_RetAL
    return static_cast<uint8_t>(regs.eax);
}

static const uint32_t kBaseWeights = 0x00937d8c;    // g_anTyreMarks_BlendWeightBase_8
static const uint32_t kColourWeights = 0x00937d4c;  // g_anTyreMarks_BlendWeightColour_8
static const uint32_t kTable = 0x00937e08;          // g_abTyreMarks_ShadeBlendTable_256x256

static __forceinline uint32_t Scale(uint32_t value, int32_t weight)
{
    return static_cast<uint32_t>((static_cast<int64_t>(static_cast<int32_t>(value)) * weight) >> 14);
}

// For every tyre mark shade (5 bits colour, 3 bits strength) and every palette colour: the colour of the mark on top of it.
// FUNCTION: GP4 0x00550aab
void __cdecl TyreMarks_BuildShadeBlendTable_256x256(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x0095405e) = 0;  // g_bPalSearch_UseAllowMask
    GP4_GLOBAL(uint32_t, 0x0096a3d4) = kPalette;  // g_dwPalSearch_PalettePtr
    for (uint32_t shade = 0; shade != 0x100; ++shade) {
        const uint32_t strength = (shade >> 5) & 7;
        for (uint32_t ground = 0; ground != 0x100; ++ground) {
            for (int part = 0; part < 3; ++part) {
                const uint32_t mark = Palette(GP4_ARRAY(uint8_t, kColourList)[shade & 0x1f], part);
                GP4_ARRAY(uint16_t, kTarget)[part] =
                    static_cast<uint16_t>(Scale(Palette(ground, part), GP4_ARRAY(int32_t, kBaseWeights)[strength]) +
                                          Scale(mark, GP4_ARRAY(int32_t, kColourWeights)[strength]));
            }
            GP4_ARRAY(uint8_t, kTable)[shade << 8 | ground] = NearestColour();
        }
    }
}
GP4_IMPL(0x00550aab, TyreMarks_BuildShadeBlendTable_256x256, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x51b645; gfields={0x007c4d5c*768/2:u16[0..0x3fff], 0x00937d8c*8/4:u32[0..0x4000], 0x00937d4c*8/4:u32[0..0x4000], 0x00948b80*32/1:u8}; maxinsn=80000000; wall=3600")
