#include <gp4/gp4.h>

// Starts a print job with the given orientation: to a text file it sets the page size in characters
// and allocates the text buffer (CF from the allocator); to a printer it starts the job and shows
// "please wait" (CF = 0) or the "cannot start" box (CF = 1). eax is preserved.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00544911
void __cdecl PrintJob_Begin_StackOrientation_CF(gp4::Regs* r, int32_t orientation) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    c.esi = 0x0b4bu;
    gp4::call_regs(0x0054d1ad, c);
    if (GP4_GLOBAL(uint8_t, 0x007ab53c) == 0u) {
        const uint32_t text = c.esi;
        gp4::call_regs(0x005448eb, c);
        if (c.eax != 0u) {
            const uint32_t args[3] = {text, c.eax, static_cast<uint32_t>(orientation)};
            gp4::call_regs_stdcall(0x00507e50, c, args);
        }
        gp4::Regs box = c;
        uint32_t carry;
        if (c.eax != 0u) {
            box.esi = 0x00831985u;
            box.eax = (box.eax & 0xffffff00u) | 1u;
            gp4::call_regs(0x0054faff, box);
            carry = 0u;
        } else {
            box.esi = 0x008319a5u;
            gp4::call_regs(0x0053c8c8, box);
            carry = 1u;
        }
        c.eflags = (c.eflags & ~1u) | carry;
    } else {
        GP4_GLOBAL(uint32_t, 0x00b1bf40) = 0x52u;
        GP4_GLOBAL(uint32_t, 0x00b1bf98) = 0x54u;
        GP4_GLOBAL(uint32_t, 0x00b1bf80) = 1u;
        GP4_GLOBAL(uint32_t, 0x00b1bf1c) = 1u;
        gp4::call_regs(0x005449fd, c);
    }
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x00544911, PrintJob_Begin_StackOrientation_CF, "regs(eax:u32, ecx:u32, edx:u32, arg0:i32{=1,2}) -> (eax, ecx, edx, cf); pop=4; globals=fuzz:i32+layout=script_all_00835846; gfields={0x007ab53c:u8{=0,1}, 0x0083157c:u32{=0,1}, 0x00a562e9:u8{=0}, 0x00b1bb40:u32{=0,1}, 0x00ae6b64:u32{=0,1}}; model=0x507e50+0x53c8c8+0x54faff")
