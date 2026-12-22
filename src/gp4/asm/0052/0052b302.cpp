#include <gp4/gp4.h>
#include <gp4/flags.h>

// Parser helper: advances the cursor esi over spaces (0x20) and tabs (0x09). The routine returns on
// the `jne` that follows `cmp byte [esi], 9`, so the flags are those of that compare on the
// first character that is neither.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052b302
void __cdecl CmdLine_SkipSpacesTabs_ESI(gp4::Regs* r) {
    const uint8_t* cursor = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->esi));
    while (*cursor == 0x20u || *cursor == 0x09u) {
        ++cursor;
    }
    r->esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cursor));
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(*cursor, 9u));
}
GP4_IMPL(0x0052b302, CmdLine_SkipSpacesTabs_ESI, "regs(esi:ptr[0x40]:u8[0x09..0x21]) -> (esi, cf, pf, af, zf, sf, of)")
