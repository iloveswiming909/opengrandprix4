#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040eb0b
void __cdecl Car_GetCarBehindInRace_ESI_RetEAX(gp4::Regs* r) {
    // Saves ebx/ecx/edx/ebp/esi/edi around the 0x40ea09 routine, then eax = its ebx result.
    // Flags are those left by 0x40ea09.
    gp4::Regs saved = *r;
    gp4::call_regs(0x0040ea09, *r);
    saved.eax = r->ebx;
    saved.eflags = r->eflags;
    *r = saved;
}
GP4_IMPL(0x0040eb0b, Car_GetCarBehindInRace_ESI_RetEAX, "regs(esi:ptr[0x41d]:layout=car_0040ea09) -> (eax, cf, pf, af, zf, sf, of); globals=layout=carno_0066ff6c")
