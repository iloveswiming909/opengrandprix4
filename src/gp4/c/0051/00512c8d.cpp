#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kState = 0x0066d7a4;     // g_bView_Mode, the first of the race state
static const uint32_t kStateEnd = 0x006975bc;  // g_dwHotLapInput_EndPos

// Copies the whole state of the race to edi and moves edi behind it.
// FUNCTION: GP4 0x00512c8d
void __cdecl Savegame_PackRaceStateBlock_ToEDI(gp4::Regs* r)
{
    gp4::call_regs(0x0049efc0, *r);
    uint8_t* to = reinterpret_cast<uint8_t*>(r->edi);
    for (uint32_t from = kState; from != kStateEnd; ++from) *to++ = GP4_GLOBAL(uint8_t, from);
    r->edi = reinterpret_cast<uint32_t>(to);
    r->esi = kStateEnd;
    r->edx = kStateEnd;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(kStateEnd, kStateEnd));
}
GP4_IMPL(0x00512c8d, Savegame_PackRaceStateBlock_ToEDI, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:ptr[0x29e18]:bytes, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x49efc0; wall=3600")
