#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kFileHandle = 0x0081ea28;    // g_dwFileIO_Handle
static const uint32_t kHandleOpen = 0x0081ea2c;    // g_bFileIO_HandleOpen
static const uint32_t kLanguageName = 0x008339b4;  // "english"
static const uint32_t kFilePath = 0x00838a1b;      // "ldata\\", followed by the name of the language
static const uint32_t kBuffer = 0x00891ce0;
static const uint32_t kBytes = 0x00838bd0;
enum { kMaxBytes = 0x2000 };

// ldata\<language>.3d
static __declspec(noinline) void BuildPath()
{
    uint32_t to = kFilePath + 6;
    for (uint32_t from = kLanguageName; GP4_GLOBAL(uint8_t, from) != 0; ++from, ++to)
        GP4_GLOBAL(uint8_t, to) = GP4_GLOBAL(uint8_t, from);
    for (int i = 0; i < 4; ++i)
        GP4_ARRAY(uint8_t, to)[i] = GP4_ARRAY(uint8_t, 0x00838a3b)[i];  // ".3d"
}

static __declspec(noinline) bool ReadLanguageFile(gp4::Regs* r)
{
    // CreateFileA(path, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0)
    const uint32_t open[7] = {kFilePath, 0x80000000u, 0, 0, 3, 0x80, 0};
    gp4::call_regs_stdcall(0x005a48b8, *r, open);
    if (r->eax == 0xffffffffu) return false;
    GP4_GLOBAL(uint32_t, kFileHandle) = r->eax;
    GP4_GLOBAL(uint8_t, kHandleOpen) = 0xff;
    gp4::call_regs(0x0053644d, *r);  // File_GetOpenFileSize
    if ((r->eflags & gp4::flags::CF) || r->eax > kMaxBytes) return false;
    GP4_GLOBAL(uint32_t, kBytes) = r->eax;
    // ReadFile, CloseHandle
    const uint32_t read[5] = {GP4_GLOBAL(uint32_t, kFileHandle), kBuffer, GP4_GLOBAL(uint32_t, kBytes), 0x0081ea38, 0};
    gp4::call_regs_stdcall(0x005a48f4, *r, read);
    if (r->eax != 1) return false;
    const uint32_t close[1] = {GP4_GLOBAL(uint32_t, kFileHandle)};
    gp4::call_regs_stdcall(0x005a48ee, *r, close);
    GP4_GLOBAL(uint8_t, kHandleOpen) = 0;
    gp4::call_regs(0x005146e0, *r);  // Lang3d_ParseBuffer_SaveRegs
    return true;
}

static __declspec(noinline) void AppendText(gp4::Regs* r, uint32_t text)
{
    r->esi = text;
    gp4::call_regs(0x0054d798, *r);  // Text_AppendTextById_ESI_EDI
}

// Loads the texts of the 3D game in the language of the player. Shows a message when the file cannot be read.
// FUNCTION: GP4 0x0054ca5e
void __cdecl Lang_Load3dFile(gp4::Regs* r)
{
    BuildPath();
    r->eax = 1;
    gp4::call_regs(0x005367b9, *r);  // Dir_SelectDrive
    if (ReadLanguageFile(r)) return;
    gp4::call_regs(0x0053646a, *r);  // File_CloseIfOpen
    r->edi = 0x00822300;
    AppendText(r, 2);
    r->esi = kFilePath;
    gp4::call_regs(0x0054d7c0, *r);  // Text_AppendStringWithCtrlCodes_ESI_EDI
    GP4_GLOBAL(uint8_t, r->edi) = '\r';
    r->edi += 1;
    AppendText(r, 3);
    r->esi = 1;
    gp4::call_regs(0x0054d1ad, *r);  // Text_GetPtrById_ESI
    r->edi = 0x00822300;
    const uint32_t box[2] = {r->edi, r->esi};
    gp4::call_regs_stdcall(0x0054c257, *r, box);  // UI_ShowWarningMessageBox
    r->eax = 0;
}
GP4_IMPL(0x0054ca5e, Lang_Load3dFile, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5367b9+0x53644d+0x5146e0+0x53646a+0x54d798+0x54d7c0+0x54d1ad+0x54c257; gfields={0x008339b4:u32{=0x6c676e65}, 0x008339b8:u32{=0x00687369}}")
