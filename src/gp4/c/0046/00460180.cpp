#include <gp4/gp4.h>
#include <gp4/types/CGP4Shader.h>

// Shader subclass destructor: stamps its vtable, then tail-jumps to CGP4Shader_Destructor (0x45ef30).
// eax is passed through to the callee and returned as it leaves it (callers read it).
// FUNCTION: GP4 0x00460180
void __cdecl FUN_00460180(gp4::Regs* r) {
    CGP4Shader* self = (CGP4Shader*)r->ecx;
    self->vtable = (const void*)0x005f0664;
    gp4::Regs call = *r;
    gp4::call_regs(0x0045ef30, call);
    r->eax = call.eax;
}
GP4_IMPL(0x00460180, FUN_00460180, "regs(eax:u32, ecx:ptr[0x10]:bytes) -> (eax)")
