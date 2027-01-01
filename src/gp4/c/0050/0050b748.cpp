#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kCosTable = 0x007c5c5c;   // g_anMath_CosTable_0to180_4096: 0x4000 = 1.0
static const uint32_t kPowerTable = 0x009cf428;  // g_abLight_PowerTab_4096_NoReader
static const uint32_t kLevelTable = 0x009d0a68;  // g_abLight_PowerTab_16x4096_NoReader
enum { kEntries = 0x1000, kLevels = 16, kQuarter = 0x4000, kOne = 0x3fff };

// The cosine for a table entry: the entries run from -180 to 180 degrees twice as fast, cut off at 90 degrees.
static int32_t CosineForEntry(int32_t entry)
{
    int32_t angle = (entry * 16 - 0x8000) * 2;
    if (angle < 0) angle = -angle;
    if (angle > kQuarter) angle = kQuarter;
    return GP4_GLOBAL(int16_t, kCosTable + ((angle >> 2) & 0xfffe));
}

// value to the power of (exponent + 1), in 14-bit fractions. An exponent of 0 counts as 2^32.
static int32_t Power(int32_t value, uint32_t exponent)
{
    int32_t power = value;
    do {
        power = static_cast<int32_t>((static_cast<int64_t>(power) * value) >> 14);
    } while (--exponent != 0);
    return power;
}

// Builds the tables of the highlights: the power curve, its 16 levels, and the tables for the textures.
// FUNCTION: GP4 0x0050b748
void __cdecl Light_BuildPowerAndSpecularTables(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    for (int32_t entry = 0; entry != kEntries; ++entry) {
        int32_t power = Power(CosineForEntry(entry), GP4_GLOBAL(uint32_t, 0x009cf418));  // g_nLight_PowerTab_Exponent
        if (power > kOne) power = kOne;
        if (power < 0) power = 0;
        GP4_ARRAY(uint8_t, kPowerTable)[entry] = static_cast<uint8_t>(power >> 6);
        int32_t level = 0;
        for (int i = 0; i < kLevels; ++i) {
            const int32_t factor = level < 0 ? 0 : level;
            const uint32_t shade = static_cast<uint32_t>((static_cast<int64_t>(power) * factor) >> 22);
            // g_nLight_PowerTab_LevelBase, g_nLight_PowerTab_LevelStep
            GP4_ARRAY(uint8_t, kLevelTable)[i * kEntries + entry] =
                static_cast<uint8_t>(shade + GP4_GLOBAL(uint32_t, 0x009cf420));
            level += GP4_GLOBAL(int32_t, 0x009cf41c);
        }
    }
    if (GP4_GLOBAL(uint8_t, 0x007ad869) != 0) {  // g_bGfx_D3DModeFlag_AlwaysFF
        regs.ecx = kEntries;
        gp4::call_regs(0x0050b5f7, regs);  // Light_BuildSpecTables_D3D_Sets3and2
        gp4::call_regs(0x004a9380, regs);  // D3D_UploadSpecularLightmaps
        gp4::call_regs(0x0050b633, regs);  // Light_BuildSpecTable_Soft_Set1Only
    } else {
        gp4::call_regs(0x0050b615, regs);  // Light_BuildSpecTables_Soft_Sets1and0
    }
    r->eflags = regs.eflags;
}
GP4_IMPL(0x0050b748, Light_BuildPowerAndSpecularTables, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x50b5f7+0x4a9380+0x50b633+0x50b615; gfields={0x007ad869:u8{=0,0xff}, 0x009cf418:u32{=1,2,5,9}, 0x009cf420:u32[0..255], 0x009cf41c:u32{=0x100,0x40000,0xffffff00,0x10000}, 0x007c5c5c*4096/2:u16{=0,1,0x1000,0x2d41,0x3fff,0x4000,0xc000,0xffff}}; cases=48; wall=3600")
