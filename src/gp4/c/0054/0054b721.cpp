#include <gp4/gp4.h>
#include <gp4/flags.h>

// Opens two menu levels (esi = 0x008331a0, then 0x00828e7c with its first two dwords set to 0 and
// 0xa50), runs 0x0054b772 and pops both; only when the byte 0x007aafd3 is 0xff. Message 0x2fe is
// posted first when the byte 0x007a9791 is not 0xff. Caller reads edx after the call.
// FUNCTION: GP4 0x0054b721
void __cdecl NetLink_ExchangeCarSetupsWithProgress(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    const uint8_t gate = GP4_GLOBAL(uint8_t, 0x007aafd3);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(gate, 0xffu));
    if (gate < 0xffu) {
        *r = c;
        return;
    }
    const uint8_t other = GP4_GLOBAL(uint8_t, 0x007a9791);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(other, 0xffu));
    if (other != 0xffu) {
        c.eax = 0x2fe;
        gp4::call_regs(0x00527f80, c);
    }
    c.esi = 0x008331a0;
    c.eax = (c.eax & 0xffffff00u) | 1u;
    gp4::call_regs(0x0054faff, c);
    c.esi = 0x00828e7c;
    GP4_GLOBAL(uint32_t, 0x00828e7c) = 0;
    GP4_GLOBAL(uint32_t, 0x00828e80) = 0xa50;
    c.eax = (c.eax & 0xffffff00u) | 2u;
    gp4::call_regs(0x0054faff, c);
    gp4::call_regs(0x0054b772, c);
    gp4::call_regs(0x0054fb87, c);
    gp4::call_regs(0x0054fb87, c);
    *r = c;
}
GP4_IMPL(0x0054b721, NetLink_ExchangeCarSetupsWithProgress, "regs() -> (); globals=layout=texttable_00835846; gfields={0x007aafd3:u8{=0xff,0xfe}, 0x007a9791:u8{=0xff,0x00}}; model=0x549e2c+0x54a2c3+0x54b10c+0x54faff+0x54fb87")
