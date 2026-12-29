#include <gp4/gp4.h>

// One Direct3D adapter's section name in cards.txt.
struct AdapterName {
    char Text[0x200];
};

#define g_aAdapterNames GP4_ARRAY(const AdapterName, 0x0066bac0)
#define g_nAdapterCount GP4_GLOBAL(uint32_t, 0x00ae673c)
#define g_nCurrentAdapter GP4_GLOBAL(int32_t, 0x0066b9b0)
#define g_nParsedValue GP4_GLOBAL(int32_t, 0x00a4a2d0)

#define STR_Backslash GP4_ARRAY(const char, 0x0063e88c)
#define STR_CardsTxt GP4_ARRAY(const char, 0x00642dd4)
#define STR_ReadMode GP4_ARRAY(const char, 0x00642dd0)
#define STR_WriteMode GP4_ARRAY(const char, 0x00642dcc)
#define STR_SectionOpen GP4_ARRAY(const char, 0x00642dc8)
#define STR_SectionClose GP4_ARRAY(const char, 0x00642dc4)
#define STR_General GP4_ARRAY(const char, 0x00642de0)
#define STR_Error GP4_ARRAY(const char, 0x00642c34)

typedef uint32_t(__stdcall* GetCurrentDirectoryA_t)(uint32_t size, char* buffer);
typedef uint32_t(__stdcall* GetPrivateProfileStringA_t)(const char* section, const char* key, const char* fallback,
                                                        char* buffer, uint32_t size, const char* file);

static void CopyText(char* dst, const char* src) {
    while ((*dst++ = *src++) != '\0') {
    }
}

static uint32_t TextLength(const char* text) {
    const char* end = text;
    while (*end != '\0') end++;
    return static_cast<uint32_t>(end - text);
}

static void AppendText(char* dst, const char* src) { CopyText(dst + TextLength(dst), src); }

static int OpenFile(const char* path, const char* mode) {
    return gp4::stdcall_<0x0046b1a0, int>(gp4::stdcall_<0x0046b070, const char*>(path), mode);
}

// Writes "[name]" and an empty line.
static void WriteSectionHeader(int file, const char* name) {
    char line[0x100];
    CopyText(line, STR_SectionOpen);
    AppendText(line, name);
    AppendText(line, STR_SectionClose);
    gp4::cdecl_<0x005dc5a9, int>(line, 1, TextLength(line), file);
}

// Reads one key of the card's section and parses it into g_nParsedValue; false when it is absent or not valid.
static bool ReadCardValue(const char* section, const char* key, const char* path, int asBool) {
    char text[0x100];
    if (GP4_IAT(GetPrivateProfileStringA_t, 0x005f0258)(section, key, STR_Error, text, sizeof(text), path) == 0) {
        return false;
    }
    return gp4::cdecl_<0x00478b00, int>(text, &g_nParsedValue, asBool) != 0;
}

static void ReadCardSwitch(const char* section, const char* key, const char* path, int32_t* setting) {
    if (ReadCardValue(section, key, path, 1)) *setting = g_nParsedValue;
}

// The last switch, D3DDotproduct3: the same read, returning the edx it leaves, which this function's callers see.
static uint32_t ReadDotproduct3Switch(const char* section, const char* path) {
    char text[0x100];
    gp4::Regs c = {};
    const uint32_t readArgs[6] = {
        reinterpret_cast<uint32_t>(section), 0x00642c3c, reinterpret_cast<uint32_t>(STR_Error),
        reinterpret_cast<uint32_t>(text), sizeof(text), reinterpret_cast<uint32_t>(path)};
    gp4::call_regs_stdcall(GP4_GLOBAL(uint32_t, 0x005f0258), c, readArgs);
    if (c.eax == 0) return c.edx;

    const uint32_t parseArgs[3] = {reinterpret_cast<uint32_t>(text), reinterpret_cast<uint32_t>(&g_nParsedValue), 1};
    gp4::call_regs_cdecl(0x00478b00, c, parseArgs);
    if (c.eax == 0) return c.edx;

    const int32_t value = g_nParsedValue;
    GP4_GLOBAL(int32_t, 0x009fa9e4) = value;
    return static_cast<uint32_t>(value);
}

// Overrides the graphics card's detected capabilities with the switches of its section in cards.txt (in the
// game's folder). When the file does not exist it is created with an empty section for "general" and for every
// adapter. Each switch is changed only when its key holds a valid word; "reflections" is a number from 0 to 2.
// Written as a register routine: callers read the edx left behind.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00478dd0
void __cdecl GfxCards_LoadCardsTxtOverrides(gp4::Regs* r) {
    char general[8];
    CopyText(general, STR_General);

    gp4::Regs c = *r;
    c.eax = 1;
    gp4::call_regs(0x005367b9, c);

    char path[0x104];
    GP4_IAT(GetCurrentDirectoryA_t, 0x005f0298)(sizeof(path), path);
    AppendText(path, STR_Backslash);
    AppendText(path, STR_CardsTxt);

    int file = OpenFile(path, STR_ReadMode);
    if (file == 0) {
        file = OpenFile(path, STR_WriteMode);
        if (file != 0) {
            WriteSectionHeader(file, general);
            const AdapterName* adapter = g_aAdapterNames;
            for (uint32_t i = 0; i < g_nAdapterCount; i++, adapter++) {
                WriteSectionHeader(file, adapter->Text);
            }
        }
    }
    if (file != 0) gp4::cdecl_<0x005dc52c, int>(file);

    char section[0x200];
    CopyText(section, g_aAdapterNames[g_nCurrentAdapter].Text);

    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642db4), path, &GP4_GLOBAL(int32_t, 0x00a709ac));  // lorestextures
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642da8), path, &GP4_GLOBAL(int32_t, 0x0065f038));  // bilinear
    if (ReadCardValue(section, GP4_ARRAY(const char, 0x00642d9c), path, 0)) {                            // reflections
        const int32_t level = g_nParsedValue;
        if (level >= 0 && level <= 2) GP4_GLOBAL(int32_t, 0x00a69538) = level;
    }
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d90), path, &GP4_GLOBAL(int32_t, 0x00a709e0));  // taskswitch
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d84), path, &GP4_GLOBAL(int32_t, 0x00a709a8));  // altmirrors
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d78), path, &GP4_GLOBAL(int32_t, 0x0065f04c));  // alphawithck
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d68), path, &GP4_GLOBAL(int32_t, 0x0065f03c));  // liverynumbers
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d5c), path, &GP4_GLOBAL(int32_t, 0x0065f040));  // detailmap
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d50), path, &GP4_GLOBAL(int32_t, 0x00a709dc));  // loresclouds
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d44), path, &GP4_GLOBAL(int32_t, 0x00a709b0));  // altcolorkey
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d38), path, &GP4_GLOBAL(int32_t, 0x0065f044));  // rhandedge
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d30), path, &GP4_GLOBAL(int32_t, 0x00a709b4));  // altrain
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d20), path, &GP4_GLOBAL(int32_t, 0x00a709d8));  // altsoftware3d
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d14), path, &GP4_GLOBAL(int32_t, 0x00a709b8));  // slivoodoo2
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d08), path, &GP4_GLOBAL(int32_t, 0x00a709c8));  // alticons
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642d00), path, &GP4_GLOBAL(int32_t, 0x00a709d4));  // lessfog
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642cf4), path, &GP4_GLOBAL(int32_t, 0x0065f050));  // alttrack
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642ce0), path, &GP4_GLOBAL(int32_t, 0x009fa970));  // CompressedTextures
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642cd4), path, &GP4_GLOBAL(int32_t, 0x009fa994));  // FMTA8R8G8B8
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642cc8), path, &GP4_GLOBAL(int32_t, 0x009fa974));  // CubeMaps
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642cc4), path, &GP4_GLOBAL(int32_t, 0x009fa948));  // Tnl
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642cb8), path, &GP4_GLOBAL(int32_t, 0x009fa950));  // MipTyres
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642ca4), path, &GP4_GLOBAL(int32_t, 0x009fa954));  // explicitTyreSize
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642c94), path, &GP4_GLOBAL(int32_t, 0x009fa94c));  // wheelSpecular
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642c7c), path, &GP4_GLOBAL(int32_t, 0x009fa95c));  // surfaceAsRenderTarget
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642c68), path, &GP4_GLOBAL(int32_t, 0x009fa98c));  // D3DTextureSize32
    ReadCardSwitch(section, GP4_ARRAY(const char, 0x00642c4c), path, &GP4_GLOBAL(int32_t, 0x009fa9e0));  // D3DDiffuseWithAlphaBlend
    c = *r;
    c.edx = ReadDotproduct3Switch(section, path);

    gp4::call_regs(0x004ac170, c);
    r->eax = c.eax;
    r->edx = c.edx;
}
GP4_IMPL(0x00478dd0, GfxCards_LoadCardsTxtOverrides, "regs() -> (edx); gfields={0x00ae673c:u32[0..4], 0x0066b9b0:i32[0..3], 0x0066bac0*5/0x200:u8[0x41..0x5a], 0x0066bac1*5/0x200:u8[0x20..0x7a], 0x0066bac2*5/0x200:u8[0x30..0x39], 0x0066bac3*5/0x200:u8{=0,0x20,0x41}, 0x0066bac4*5/0x200:u8{=0}, 0x00a4a2d0:i32, 0x00a709a8*15/4:i32, 0x0065f038*7/4:i32, 0x00a69538:i32, 0x009fa948*20/4:i32, 0x009fa9e0*2/4:i32, 0x008339ae:u8{=0,1,2}}")
