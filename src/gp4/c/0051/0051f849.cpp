#include <gp4/gp4.h>
#include <gp4/flags.h>

// Per-frame update of the pit crew system; keeps every register.
// FUNCTION: GP4 0x0051f849
void __cdecl CrewSys_UpdatePerFrame_Thunk(gp4::Regs* r)
{
    {
        gp4::Regs saved = *r;  // pushal/popal: the registers survive
        gp4::call_regs(0x004e5110, saved);
        r->eflags = saved.eflags;
    }
}
GP4_IMPL(0x0051f849, CrewSys_UpdatePerFrame_Thunk, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x4e5110; derive=4")
