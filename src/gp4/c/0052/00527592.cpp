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

static const uint32_t kIndexOfColour = 0x00948858;  // g_abTyreMarkPal_ListIdxByPalColour_256
static const uint32_t kFade = 0x00947e10;           // g_abTyreMarkPal_FadeToGrey_8x256
static const uint32_t kGrey = 0x0094863c;           // g_anTyreMarkPal_GreyRgb_3
enum { kMarkColours = 0x20, kShades = 0x100, kFades = 8, kFixedColours = 0x14, kGreyColour = 0x15, kSet = 0xff };

static __declspec(noinline) void Call(uint32_t routine)
{
    gp4::Regs regs = {};
    gp4::call_regs(routine, regs);
}

static __declspec(noinline) uint8_t NearestListIndex() { return GP4_ARRAY(uint8_t, kIndexOfColour)[NearestColour()]; }

// The nearest mark colour for each palette colour.
static void BuildNearest(uint32_t table)
{
    GP4_GLOBAL(uint8_t, 0x0095405e) = kSet;  // g_bPalSearch_UseAllowMask
    for (uint32_t colour = 0; colour != 0x100; ++colour) {
        for (int part = 0; part < 3; ++part) GP4_ARRAY(uint16_t, kTarget)[part] = Palette(colour, part);
        GP4_ARRAY(uint8_t, table)[colour] = NearestListIndex();
    }
}

// One step of the fading: every mark colour moved towards grey; the first 20 stay. The rest of the 256 shades repeat them
// with their upper three bits.
static void BuildFade(uint8_t* row, int32_t weight)
{
    for (uint32_t i = 0; i != kMarkColours; ++i) {
        uint8_t index = static_cast<uint8_t>(i);
        if (i >= kFixedColours) {
            const uint32_t colour = GP4_ARRAY(uint8_t, kColourList)[i];
            for (int part = 0; part < 3; ++part) {
                const int32_t from = Palette(colour, part);
                const int32_t step = GP4_ARRAY(int32_t, kGrey)[part] - from;
                GP4_ARRAY(uint16_t, kTarget)[part] =
                    static_cast<uint16_t>(static_cast<int32_t>((static_cast<int64_t>(step) * weight) >> 14) + from);
            }
            index = NearestListIndex();
        }
        row[i] = index & 0x1f;
    }
    for (uint32_t i = kMarkColours; i != kShades; ++i) row[i] = static_cast<uint8_t>((row[i - kMarkColours] & 0x1f) | (i & 0xe0));
}

// Builds the colour tables of the tyre marks for the current palette.
// FUNCTION: GP4 0x00527592
void __cdecl TyreMarkPal_BuildAllColourTables(gp4::Regs* r)
{
    for (uint32_t i = 0; i != kMarkColours; ++i)
        GP4_ARRAY(uint8_t, kIndexOfColour)[GP4_ARRAY(uint8_t, kColourList)[i]] = static_cast<uint8_t>(i);
    GP4_GLOBAL(uint32_t, 0x0096a3d4) = kPalette;  // g_dwPalSearch_PalettePtr
    Call(0x0051b701);  // PalSearch_AllowOnlyTyreMarkAltColours
    BuildNearest(0x00948a58);  // g_abTyreMarkPal_NearestAltListIdx_256
    GP4_GLOBAL(uint32_t, 0x0096a3d4) = kPalette;
    Call(0x0051b6d4);  // PalSearch_AllowOnlyTyreMarkColours
    BuildNearest(0x00948958);  // g_abTyreMarkPal_NearestListIdx_256
    for (int part = 0; part < 3; ++part) GP4_ARRAY(int32_t, kGrey)[part] = Palette(kGreyColour, part);
    for (uint32_t fade = 0; fade != kFades; ++fade)
        BuildFade(&GP4_ARRAY(uint8_t, kFade)[fade * kShades], GP4_ARRAY(int32_t, 0x0094861c)[fade]);  // g_anTyreMarkPal_FadeWeight_8
    Call(0x005278e5);  // TyreMarkPal_BuildBlurRgbAndLookupTables
    Call(0x00527787);  // TyreMarkPal_BuildGroundDarkenTable_32x256
    Call(0x00527853);  // TyreMarkPal_BuildStepTables_1And2
    GP4_GLOBAL(uint8_t, 0x0095405e) = 0;  // g_bPalSearch_UseAllowMask
}
GP4_IMPL(0x00527592, TyreMarkPal_BuildAllColourTables, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x51b645+0x51b701+0x51b6d4+0x5278e5+0x527787+0x527853; gfields={0x007c4d5c*768/2:u16[0..0x3fff], 0x0094861c*8/4:u32[0..0x4000]}; cases=48; wall=3600")
