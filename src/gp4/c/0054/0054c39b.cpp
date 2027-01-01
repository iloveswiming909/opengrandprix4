#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kHandle = 0x008339e8;      // g_dwSysCfg_WriteBufHandle
static const uint32_t kDescriptor = 0x00826d11;  // g_dwFileIO_CurrentDescPtr
static const uint32_t kSystemTxt = 0x00833b4a;   // "f1system.txt"
static const uint32_t kSystemBak = 0x00833ba6;   // "f1system.bak"
enum { kMaxSize = 0x380 };

static __declspec(noinline) void Log(const gp4::Regs& r, uint32_t text)
{
    gp4::Regs regs = r;
    regs.esi = text;
    gp4::call_regs(0x005373bf, regs);  // DebugLog_WriteString_ESI
}

static __declspec(noinline) bool FileExists(gp4::Regs* r, uint32_t descriptor)
{
    GP4_GLOBAL(uint32_t, kDescriptor) = descriptor;
    gp4::call_regs(0x0053657e, *r);  // File_DescFileExists_CF
    return !(r->eflags & gp4::flags::CF);
}

// Saves f1system.txt; the old file becomes f1system.bak.
// FUNCTION: GP4 0x0054c39b
void __cdecl SysCfg_WriteF1systemTxt_WithBak(gp4::Regs* r)
{
    r->eax = kMaxSize;
    gp4::call_regs(0x005387d6, *r);  // HandleHeap_Alloc_EAXsize_RetHandle
    GP4_GLOBAL(uint32_t, kHandle) = r->eax;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->eax));
    if (r->eax == 0) return;
    gp4::call_regs(0x005388ba, *r);  // HandleHeap_GetPtrAndTouch_EAXhandle
    const uint32_t text = r->eax;
    r->edi = text;
    gp4::call_regs(0x0054c5f6, *r);  // Config_WriteSystemFile
    GP4_GLOBAL(uint32_t, 0x00833b82) = text;
    GP4_GLOBAL(uint32_t, 0x00833b86) = r->edi - text;
    if (FileExists(r, kSystemBak)) {
        Log(*r, 0x00833c16);  // "deleting f1system.bak"
        gp4::stdcall_<0x005a4942, uint32_t>(GP4_GLOBAL(uint32_t, kDescriptor));
    }
    if (FileExists(r, kSystemTxt)) {
        Log(*r, 0x00833c2e);  // "renaming f1system.txt f1system.bak"
        gp4::stdcall_<0x005a4954, uint32_t>(kSystemTxt, kSystemBak);
    }
    Log(*r, 0x00833c53);  // "Saving System"
    gp4::call_regs(0x00536096, *r);  // File_WriteFromDescriptor
    Log(*r, (r->eflags & gp4::flags::CF) ? 0x00833c78 : 0x00833c63);  // "f1system.txt **NOT** saved", "f1system.txt saved"
    r->eax = GP4_GLOBAL(uint32_t, kHandle);
    gp4::call_regs(0x0053886b, *r);  // HandleHeap_Free_EAXhandle
}
GP4_IMPL(0x0054c39b, SysCfg_WriteF1systemTxt_WithBak, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5387d6+0x5388ba+0x54c5f6+0x53657e+0x5373bf+0x536096+0x53886b")
