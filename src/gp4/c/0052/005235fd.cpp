#include <gp4/gp4.h>
#include <gp4/flags.h>

// Updates the overlays and draws the text and sprite queues; keeps every register.
// FUNCTION: GP4 0x005235fd
void __cdecl FUN_005235fd(gp4::Regs* r)
{
    {
        gp4::Regs saved = *r;  // pushal/popal: the registers survive
        gp4::call_regs(0x005235a2, saved);  // Hud_UpdateOverlaysPerFrame
        gp4::call_regs(0x00480fb0, saved);
        r->eflags = saved.eflags;
    }
}
GP4_IMPL(0x005235fd, FUN_005235fd, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5235a2+0x480fb0")
