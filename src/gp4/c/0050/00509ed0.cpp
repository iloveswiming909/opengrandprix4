#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the audio data-transfer object at 0x00b1d3dc is set, tail-jumps to 0x004cade0 with it
// in ecx; otherwise returns with eax untouched.
// FUNCTION: GP4 0x00509ed0
void __cdecl FUN_00509ed0(gp4::Regs* r) {
    uint32_t object = GP4_GLOBAL(uint32_t, 0x00b1d3dc);
    r->ecx = object;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
    if (object == 0) {
        return;
    }
    gp4::call_regs(0x004cade0, *r);
}
GP4_IMPL(0x00509ed0, FUN_00509ed0, "regs(eax:u32) -> (eax, ecx, cf, pf, af, zf, sf, of); gfields={0x00b1d3dc:nptr[0x100]:{*bytes, 0:ptr[0x20]:{0x14:u32{=0x004cadd0}}}}")
