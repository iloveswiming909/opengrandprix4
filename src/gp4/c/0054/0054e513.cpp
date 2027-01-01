#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kSelected = 0x0082ff0b;      // g_nLang_SelectedLanguageIndex
static const uint32_t kCurrent = 0x0082ff07;       // g_nLang_CurrentLanguageIndex
static const uint32_t kLanguageNames = 0x00838b99;  // g_apLang_NamePtrs_11
static const uint32_t kFileName = 0x008339b4;

// The base name of the language files: the language name in lower case, with '_' for blanks.
static void MakeFileName(gp4::Regs* r)
{
    const uint32_t name = GP4_GLOBAL(uint32_t, kLanguageNames + GP4_GLOBAL(uint32_t, kSelected) * 4);
    uint32_t i = 0;
    do {
        uint32_t c = GP4_GLOBAL(uint8_t, name + i);
        if (c == ' ') {
            c = '_';
        }
        r->eax = (r->eax & 0xffffff00u) | c;
        gp4::call_regs(0x0054d755, *r);  // Str_ToLowerChar_AL
        GP4_GLOBAL(uint8_t, kFileName + i) = static_cast<uint8_t>(r->eax);
        ++i;
    } while (r->eax & 0xffu);
}

// Loads the texts of the chosen language when it is not the current one.
// FUNCTION: GP4 0x0054e513
void __cdecl LangMenu_ApplySelectedLanguage(gp4::Regs* r)
{
    r->eax = GP4_GLOBAL(uint32_t, kSelected);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->eax, GP4_GLOBAL(uint32_t, kCurrent)));
    if (r->eax == GP4_GLOBAL(uint32_t, kCurrent)) {
        return;
    }
    MakeFileName(r);
    gp4::call_regs(0x0054c936, *r);  // Lang_LoadStrFileAndBuildTextTable
    gp4::call_regs(0x0054e426, *r);  // Text_SetLanguageNamePtrs_Id0xC2F
    gp4::call_regs(0x0054ca5e, *r);  // Lang_Load3dFile
    gp4::call_regs(0x0054c16f, *r);  // ControlSet_SetDefaultNamesFromTexts
    gp4::call_regs(0x0054c1a4, *r);  // NetSession_SetDefaultSessionNamesFromTexts
    r->eax = GP4_GLOBAL(uint32_t, kSelected);
    GP4_GLOBAL(uint32_t, kCurrent) = r->eax;
}
GP4_IMPL(0x0054e513, LangMenu_ApplySelectedLanguage, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54c936+0x54e426+0x54ca5e+0x54c16f+0x54c1a4; gfields={0x0082ff0b:u32{=0,1,2,10}, 0x0082ff07:u32{=0,1}, 0x00838b99*11/4:ptr[0x10]:{0:u8{=0x45,0x67,0x20}, 1:u8{=0x20,0x41,0x7a,0}, 2:u8{=0x31,0}, 3:u8{=0}}}")
