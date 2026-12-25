#include <gp4/gp4.h>

#define g_trackIndex GP4_GLOBAL(uint32_t, 0x007ad894)
#define g_bFileDlg_OnlyOneTrack GP4_GLOBAL(uint8_t, 0x00826cd6)
#define DAT_0066a66c GP4_GLOBAL(uint8_t, 0x0066a66c)

static void SetControl(gp4::Regs& c, uint32_t id, uint32_t value) {
    const uint32_t args[2] = {id, value};
    gp4::call_regs_cdecl(0x005b4af0, c, args);
}

// FUNCTION: GP4 0x00503360
void __stdcall FUN_00503360(uint32_t flags) {
    gp4::Regs c{};
    c.eax = (flags >> 5) & 0xffffff01;
    SetControl(c, 0x33, c.eax);
    c.ecx = (flags >> 6) & 0xffffff01;
    SetControl(c, 0x3e, c.ecx);
    c.edx = (flags >> 8) & 0xffffff01;
    SetControl(c, 0x40, c.edx);
    c.eax = (flags >> 7) & 0xffffff01;
    SetControl(c, 0x3f, c.eax);
    c.ecx = (flags >> 0xe) & 0xffffff01;
    SetControl(c, 0x9c, c.ecx);
    c.edx = (flags >> 0x13) & 0xffffff01;
    SetControl(c, 0x19d, c.edx);
    c.edx = (c.edx & 0xffffff00) | g_bFileDlg_OnlyOneTrack;
    c.eax = (c.eax & 0xffffff00) | ((uint8_t)c.edx != 0 ? 1 : 0);
    SetControl(c, 0x9d, c.eax);
    c.ecx = g_trackIndex;
    const uint32_t trackArgs[2] = {0x1d0, c.ecx};
    gp4::call_regs_cdecl(0x005b4b30, c, trackArgs);
    c.edx = (c.edx & 0xffffff00) | DAT_0066a66c;
    const uint32_t enableArgs[2] = {0x7a9, c.edx};
    gp4::call_regs_cdecl(0x005b4da0, c, enableArgs);
}
GP4_IMPL(0x00503360, FUN_00503360, "stdcall(u32) -> void; gfields={0x00826cd6:u8{=0,1}, 0x0066a66c:u8{=0,1}, 0x007ad894:u32[0..16]}")
