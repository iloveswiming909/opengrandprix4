#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwSysInfo_OsMajorVersion_NoReader GP4_GLOBAL(uint32_t, 0x0081e5c8)
#define g_dwSysInfo_OsMinorVersion_NoReader GP4_GLOBAL(uint32_t, 0x0081e5cc)
#define g_dwSysInfo_OsPlatformId_NoReader GP4_GLOBAL(uint32_t, 0x0081e5d0)

// Under pushal/popal: builds the Windows version line in the buffer 0x00823100: the text id of the
// system name (0x6ff..0x704 by platform id and version), then "major.minor", NUL terminated. popal
// restores every register and keeps the flags; then the line is drawn centred with 0x53c135
// (esi = the menu item record). (after gp4-decomp's note, deoka31)
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053b953
void __cdecl SysInfo_DrawWindowsVersion(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    c.edi = 0x00823100u;
    uint32_t text = 0x704u;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(g_dwSysInfo_OsPlatformId_NoReader, 0u));
    if (g_dwSysInfo_OsPlatformId_NoReader == 0u) {
        text = 0x6ffu;
    } else {
        c.eflags = gp4::flags::merge(c.eflags,
                                     gp4::flags::sub32(g_dwSysInfo_OsPlatformId_NoReader, 1u));
        if (g_dwSysInfo_OsPlatformId_NoReader == 1u) {
            c.eflags = gp4::flags::merge(c.eflags,
                                         gp4::flags::sub32(g_dwSysInfo_OsMajorVersion_NoReader, 4u));
            if (g_dwSysInfo_OsMajorVersion_NoReader != 4u) {
                text = 0x703u;
            } else if (g_dwSysInfo_OsMinorVersion_NoReader == 0u) {
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(0u, 0u));
                text = 0x701u;
            } else {
                c.eflags = gp4::flags::merge(c.eflags,
                                             gp4::flags::sub32(g_dwSysInfo_OsMinorVersion_NoReader, 1u));
                text = g_dwSysInfo_OsMinorVersion_NoReader < 1u ? 0x700u : 0x702u;
            }
        }
    }
    c.esi = text;
    gp4::call_regs(0x0054d798, c);

    c.eax = g_dwSysInfo_OsMajorVersion_NoReader;
    c.ebx &= ~0xff00u;
    gp4::call_regs(0x0054dad5, c);

    const uint8_t dot = GP4_GLOBAL(uint8_t, 0x0082974a);
    GP4_FIELD(uint8_t, c.edi, 0) = dot;
    c.edi += 1u;

    c.eax = g_dwSysInfo_OsMinorVersion_NoReader;
    c.ebx &= ~0xff00u;
    gp4::call_regs(0x0054dad5, c);
    GP4_FIELD(uint8_t, c.edi, 0) = 0u;

    // popal: every register comes back, the flags stay.
    gp4::Regs out = *r;
    out.st_in = 0;
    out.st_out = 0;
    out.eflags = c.eflags;
    gp4::call_regs(0x0053c135, out);
    *r = out;
}
GP4_IMPL(0x0053b953, SysInfo_DrawWindowsVersion, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x20]:bytes, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_all_00835846+list_00549db9+pool_00549db9+textout_0054d211; gfields={0x0081e5d0:u32{=0,1,2}, 0x0081e5c8:u32{0,3,4,5}, 0x0081e5cc:u32{0,1,10,90}}")
