#include <gp4/gp4.h>

#pragma pack(push, 1)
struct LapRowRect {
    uint8_t Unknown00[4];
    uint16_t Left;
    uint16_t Top;
    uint16_t Right;
    uint16_t Bottom;
};
#pragma pack(pop)

// Draw routine of the hot lap menu's chosen row: the lap number, centred in the item's rectangle
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00531c21
void __cdecl HotLapMenu_DrawSelectedLapNumber_ESI(gp4::Regs* r) {
    // pushal/popal: every register is preserved, only the flags of the last call leave.
    gp4::Regs s = *r;
    const LapRowRect* rect = reinterpret_cast<const LapRowRect*>(s.esi);
    s.eax = 0x1f1f;
    gp4::call_regs(0x0054cc96, s);
    s.ebx = rect->Left;
    s.eax = rect->Top;
    s.ebp = rect->Right;
    s.ecx = rect->Bottom;
    gp4::call_regs(0x00549db9, s);
    gp4::call_regs(0x00531b3d, s);
    gp4::call_regs(0x0054cbd1, s);
    s.ebp = rect->Right;
    const uint32_t centre = static_cast<uint32_t>(rect->Left + rect->Right) >> 1;
    s.eax = GP4_ARRAY(uint8_t, 0x007a92e0)[GP4_GLOBAL(int32_t, 0x00827d6d)];
    s.edi = 0x00823100;
    s.ebx = centre & 0xffff00ff;
    gp4::call_regs(0x0054dad5, s);
    s.ebx = centre;
    s.esi = 0x00823100;
    gp4::call_regs(0x0054d707, s);
    gp4::call_regs(0x0054d211, s);
    s.eax = 0x7fff;
    gp4::call_regs(0x0054cc96, s);
    r->eflags = s.eflags;
}
GP4_IMPL(0x00531c21, HotLapMenu_DrawSelectedLapNumber_ESI, "regs(ebx:u32, ecx:u32, edx:u32, esi:ptr[0x10]:{4:u16, 6:u16, 8:u16, 0xa:u16}) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9; gfields={0x00827d6d:u32[0..31], 0x007a92e0*32/1:u8, 0x00822248:u32, 0x00833cc5:u32, 0x00833cc9:u32, 0x00ae6740:u8}")
