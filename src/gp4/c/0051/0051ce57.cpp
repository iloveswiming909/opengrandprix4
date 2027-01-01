#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kFilesLeft = 0x00954494;  // g_wTexLoad_TrackFilesLeft
static const uint32_t kBuiltinFiles = 0x009e1560;  // names one after the other, ended by 0xff
enum { kSecondBuffer = 0x124f80 };

// Loads the texture file with the name at esi and moves esi behind the name. Returns false when it failed for good.
static __declspec(noinline) bool LoadJam(gp4::Regs* r, uint32_t first, uint32_t second)
{
    r->eax = first;
    r->edx = second;
    gp4::call_regs(0x0051cd93, *r);  // Jam_LoadAndRegisterFile_ESIname_CF
    return !(r->eflags & gp4::flags::CF) || (r->eflags & gp4::flags::ZF);
}

static bool LoadBuiltinFiles(gp4::Regs regs)
{
    regs.esi = kBuiltinFiles;
    while (GP4_GLOBAL(uint8_t, regs.esi) != 0xff) {
        const uint32_t buffer = GP4_GLOBAL(uint32_t, 0x007a8e3e);  // g_dwTexBuf_EndMinus1200000
        if (!LoadJam(&regs, buffer, buffer + kSecondBuffer)) return false;
    }
    return true;
}

// esi: the number of files (16 bits), then their names.
static bool LoadTrackFiles(gp4::Regs* r)
{
    uint16_t files = GP4_GLOBAL(uint16_t, r->esi);
    r->esi += 2;
    while (files != 0) {
        GP4_GLOBAL(uint16_t, kFilesLeft) = files;
        if (!LoadJam(r, 0x006f6dc4, 0x00738fe4)) return false;  // g_awTrackTex_PerSegSlots
        files = GP4_GLOBAL(uint16_t, kFilesLeft) - 1;
    }
    return true;
}

// Loads the textures of the game and of the track; esi points to the list of the track's files. Returns CF set when a file
// could not be loaded; the registers are kept (pushal/popal).
// FUNCTION: GP4 0x0051ce57
void __cdecl TexLoad_LoadBuiltinAndTrackJams_ESI_CF(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    gp4::call_regs(0x004ac170, regs);
    gp4::call_regs(0x0051bfb6, regs);  // TexId_ResetTablesAndTexBufAlloc
    gp4::call_regs(0x0051c3af, regs);  // TexId_RegisterBuiltinDescriptors
    GP4_GLOBAL(uint32_t, 0x0081191c) = 0x80000000;
    const bool loaded = LoadBuiltinFiles(regs) && LoadTrackFiles(&regs);
    gp4::call_regs(0x0051cedd, regs);  // TexLoad_RunPostLoadSetupList
    if (loaded)
        gp4::call_regs(0x005ae990, regs);
    r->eflags = (regs.eflags & ~gp4::flags::CF) | (loaded ? 0u : gp4::flags::CF);
}
GP4_IMPL(0x0051ce57, TexLoad_LoadBuiltinAndTrackJams_ESI_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[8]:u16{=0,1,2,3}, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x4ac170+0x51bfb6+0x51c3af+0x51cd93+0x51cedd; gfields={0x007a8e3e:u32}")
