#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 22: loads a saved game. Returns eax = 1 when nothing was loaded.
// FUNCTION: GP4 0x00532590
void __cdecl FUN_00532590(gp4::Regs* r)
{
    gp4::call_regs(0x0052f732, *r);  // GState_OfferRestoreOptionsAfterLinkLost
    gp4::call_regs(0x0053257c, *r);  // NetLink_CopyConnectedToLinkedGameFlag
    gp4::call_regs(0x00535813, *r);  // Savegame_MenuLoad_LocalOrLinked
    const uint32_t failed = r->eflags & gp4::flags::CF;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(failed));
    r->eax = failed;
}
GP4_IMPL(0x00532590, FUN_00532590, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x52f732+0x53257c+0x535813")
