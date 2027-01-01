#include <gp4/gp4.h>

#define g_dwSysInfo_ProcessorType GP4_GLOBAL(uint32_t, 0x0081e5c0)
#define g_dwSysInfo_TotalRamMB_RoundedUpTo4 GP4_GLOBAL(uint32_t, 0x0081e5c4)
#define g_dwSysInfo_OsMajorVersion_NoReader GP4_GLOBAL(uint32_t, 0x0081e5c8)
#define g_dwSysInfo_OsMinorVersion_NoReader GP4_GLOBAL(uint32_t, 0x0081e5cc)
#define g_dwSysInfo_OsPlatformId_NoReader GP4_GLOBAL(uint32_t, 0x0081e5d0)

// Query CPU name, system info, memory status and OS version into the globals
// above. The whole body sits between pushal/popal, so every register comes
// back as it entered (only the flags from the final shr survive, and no
// caller reads them); the reconstruction therefore leaves *r untouched.
// Buffers: SYSTEM_INFO at 0x00833832 (dwProcessorType at +0x18),
// MEMORYSTATUS at 0x00833856 (dwTotalPhys at +8), OSVERSIONINFOA at
// 0x00833876 (dwMajorVersion at +4, dwMinorVersion at +8, dwPlatformId at
// +0x10). Total physical memory is rounded up to a whole number of 4 MiB
// blocks (starting from one block) and stored in MiB.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054beac
void __cdecl SysInfo_QueryCpuRamAndOsVersion(gp4::Regs* r) {
    (void)r;
    (void)gp4::cdecl_<0x0054bf98, int32_t>();
    gp4::stdcall_<0x005a492a, void>(0x00833832u);
    gp4::stdcall_<0x005a4900, void>(0x00833856u);
    gp4::stdcall_<0x005a4906, void>(0x00833876u);

    g_dwSysInfo_ProcessorType = GP4_FIELD(uint32_t, 0x00833832u, 0x18);
    const uint32_t totalPhys = GP4_FIELD(uint32_t, 0x00833856u, 8);
    uint32_t rounded = 0x00400000u;
    while (totalPhys > rounded) {
        rounded += 0x00400000u;
    }
    g_dwSysInfo_TotalRamMB_RoundedUpTo4 = rounded >> 0x14;
    g_dwSysInfo_OsPlatformId_NoReader = GP4_FIELD(uint32_t, 0x00833876u, 0x10);
    g_dwSysInfo_OsMajorVersion_NoReader = GP4_FIELD(uint32_t, 0x00833876u, 4);
    g_dwSysInfo_OsMinorVersion_NoReader = GP4_FIELD(uint32_t, 0x00833876u, 8);
}
GP4_IMPL(0x0054beac, SysInfo_QueryCpuRamAndOsVersion, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp); globals=fuzz:i32; gfields={0x0081d42a:u8{=0,0xff}, 0x00833876:u32{=0,148}, 0x0083384a:u32[0..10], 0x0083385e:u32{=0,0x100000,0x400000,0x400001,0x800000,0x1400000,0x4000000}, 0x0083387a:u32[0..10], 0x0083387e:u32[0..10], 0x00833886:u32[0..3]}")
