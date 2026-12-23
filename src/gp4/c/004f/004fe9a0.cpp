#include <gp4/gp4.h>

// In game mode 4, sets the enabled state of the three GUI controls of row `index`: the first from
// bit 6 of `value` (clear), the other two from whether bits 7..6 are 10. The upper bits of each
// forwarded value are whatever the register or argument slot held, so eax is an input.
// FUNCTION: GP4 0x004fe9a0
void __cdecl FUN_004fe9a0(gp4::Regs* r, uint32_t value, int32_t index) {
    if (GP4_GLOBAL(int32_t, 0x007ad898) != 4) {
        return;
    }
    gp4::Regs c = *r;
    const uint8_t isTopTwo = (value & 0xc0) == 0x80;
    c.eax = (r->eax & 0xffffff00) | ((static_cast<uint8_t>(~value) >> 6) & 1);
    c.ecx = (r->ecx & 0xffffff00) | (value & 0xc0);
    c.edx = GP4_ARRAY(uint32_t, 0x00669fa0)[index];
    const uint32_t first[2] = {c.edx, c.eax};
    gp4::call_regs_cdecl(0x005b4da0, c, first);

    c.eax = (value & 0xffffff00) | isTopTwo;
    c.ecx = GP4_ARRAY(uint32_t, 0x0066a050)[index];
    const uint32_t second[2] = {c.ecx, c.eax};
    gp4::call_regs_cdecl(0x005b4da0, c, second);

    c.eax = GP4_ARRAY(uint32_t, 0x00669ff8)[index];
    c.edx = (c.edx & 0xffffff00) | (isTopTwo == 0);
    const uint32_t third[2] = {c.eax, c.edx};
    gp4::call_regs_cdecl(0x005b4da0, c, third);

    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x004fe9a0, FUN_004fe9a0, "regs(eax:u32, ecx:u32, edx:u32, arg0:u32, arg1:i32[0..21]) -> (eax, ecx, edx); pop=8; globals=layout=gadgets_00b3d52c; gfields={0x007ad898:u32{=4,4,4,0,3}, 0x00b2dd0c:nptr[0x2800]:{0x26c8:u32{=0}}, 0x00669fa0*22/4:u32{=0,1,2,3,0x7aa}, 0x00669ff8*22/4:u32{=0,1,2,3,0x13df}, 0x0066a050*22/4:u32{=0,1,2,3,0xec6}}")
