#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu text code 14h is not a code: under pushal, reports the debug text 'Bad string code' (at 0x0054d35f,
// passed in esi to the removed debug print), then skips two bytes of the string (esi += 2).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054d35d
void __cdecl MenuTextCtrl_Op14_BadCode(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(const char, 0x0054d35f)));
    gp4::call_regs(0x0054e232, c);
    const uint32_t src = r->esi;
    r->esi = src + 2u;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(src, 2u));
}
GP4_IMPL(0x0054d35d, MenuTextCtrl_Op14_BadCode, "regs(eax:u32, esi:u32) -> (eax, esi, cf, pf, af, zf, sf, of)")
