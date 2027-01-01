#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_szBmpBank_HeaderId GP4_ARRAY(const uint8_t, 0x008174bc)       // "(c)Hasbro Int & Geoff Crammond"
#define g_abBmpBank_FileHeader GP4_ARRAY(uint8_t, 0x008174d8)
#define g_nBmpBank_BitmapCount GP4_GLOBAL(uint32_t, 0x008174f4)         // the header's last dword
#define g_abBmpBank_Directory GP4_ARRAY(uint8_t, 0x008174f8)
#define g_dwFileIO_Handle GP4_GLOBAL(uint32_t, 0x0081ea28)
#define g_dwBmpBank_DirectorySizeBytes GP4_GLOBAL(uint32_t, 0x0081ea34)
#define g_dwFileIO_BytesRead GP4_GLOBAL(uint32_t, 0x0081ea38)

static const uint32_t kHeaderSize = 0x20;
static const uint32_t kHeaderIdSize = 0x1c;
static const uint32_t kDirectoryEntrySize = 0x18;

// ReadFile through its import thunk; the result is in c.eax.
static void ReadArchive(gp4::Regs& c, uint8_t* to, uint32_t size) {
    const uint32_t args[5] = {g_dwFileIO_Handle, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(to)), size,
                              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&g_dwFileIO_BytesRead)), 0u};
    gp4::call_regs_stdcall(0x005a48f4, c, args);
}

// Compares the first 0x1c bytes; esi, edi and ecx are left as `repe cmpsb` leaves them.
static bool HeaderIdMatches(gp4::Regs& c) {
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&g_szBmpBank_HeaderId[0]));
    c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&g_abBmpBank_FileHeader[0]));
    c.ecx = kHeaderIdSize;
    for (uint32_t i = 0; i < kHeaderIdSize; i++) {
        c.esi++;
        c.edi++;
        c.ecx--;
        if (g_szBmpBank_HeaderId[i] != g_abBmpBank_FileHeader[i]) {
            return false;
        }
    }
    return true;
}

// Reads the bitmap archive's header and its directory from the open file. Carry clear when both are complete and
// the header carries the right id. The error paths call GetLastError or DebugBreak, where one would expect the file
// to be closed (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00527d63
void __cdecl BmpBank_ReadHeaderAndDirectory_CF_DeadCode(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    bool complete = false;
    ReadArchive(c, g_abBmpBank_FileHeader, kHeaderSize);
    if (c.eax == 0u || g_dwFileIO_BytesRead != kHeaderSize || !HeaderIdMatches(c)) {
        gp4::call_regs(0x005a48b2, c);              // GetLastError
    } else {
        g_dwBmpBank_DirectorySizeBytes = g_nBmpBank_BitmapCount * kDirectoryEntrySize;
        ReadArchive(c, g_abBmpBank_Directory, g_dwBmpBank_DirectorySizeBytes);
        c.ebx = g_dwFileIO_BytesRead;
        complete = c.eax == 1u && c.ebx == g_dwBmpBank_DirectorySizeBytes;
        if (!complete) {
            gp4::call_regs(0x005a4930, c);          // DebugBreak
        }
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->ebx = c.ebx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->eflags = gp4::flags::merge(r->eflags, complete ? 0u : gp4::flags::CF);
}
GP4_IMPL(0x00527d63, BmpBank_ReadHeaderAndDirectory_CF_DeadCode, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32) -> (eax, ebx, ecx, edx, esi, edi, cf); gfields={0x0081ea28:u32, 0x0081ea38:u32, 0x0081ea34:u32}; model=0x5a48f4+0x5a48b2+0x5a4930")
