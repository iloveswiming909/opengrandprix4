#include <gp4/gp4.h>
#include <gp4/flags.h>

// Runs the array walker 0x0052ab04, then copies the four-byte track header of the selected record (other track
// when the byte at 0x0081d1e8 is 0xff) to 0x0081d1d4 if it differs, marking the driver header byte 0x0081d1d0
// with 0xff. Runs the walker again and 0x00502f90; registers come back unchanged, flags are 0x00502f90's.
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x0052a090
void __cdecl CarSetup_LoadTrackHeaderToWork(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    gp4::call_regs(0x0052ab04, c);
    {
        gp4::Regs d = c;
        d.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, 0x0081d1e8), 0xffu));
        if (GP4_GLOBAL(uint8_t, 0x0081d1e8) == 0xffu) {
            d.eax = GP4_GLOBAL(uint32_t, 0x007c2f28);
            d.ebx = GP4_GLOBAL(uint32_t, 0x0081d1dc);
        } else {
            d.eax = GP4_GLOBAL(uint32_t, 0x007c2f28);
            d.ebx = GP4_GLOBAL(uint32_t, 0x007ad894);
        }
        gp4::call_regs(0x0052a260, d);
        const uint8_t* source = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(d.eax));
        uint8_t* work = GP4_ARRAY(uint8_t, 0x0081d1d4);
        uint32_t i = 0;
        while (i != 4u && source[i] == work[i]) {
            ++i;
        }
        if (i != 4u) {
            GP4_GLOBAL(uint8_t, 0x0081d1d0) = 0xff;
            for (uint32_t k = 0; k != 4u; ++k) {
                work[k] = source[k];
            }
        }
    }
    gp4::call_regs(0x0052ab04, c);
    gp4::Regs e = c;
    gp4::call_regs(0x00502f90, e);
    c.eflags = e.eflags;
    *r = c;
}
GP4_IMPL(0x0052a090, CarSetup_LoadTrackHeaderToWork, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=ent_0052a0ec; gfields={0x007ad894:u32[0..16]}")
