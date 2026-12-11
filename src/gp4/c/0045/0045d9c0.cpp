#include <gp4/gp4.h>
#include <gp4/types/CGP4Shader.h>

// Destructor body: stamps the vtable and tail-jumps to the CGP4Shader destructor (0x0045ef30).
// That routine leaves eax alone, so the caller sees eax as it came in.
// FUNCTION: GP4 0x0045d9c0
void __cdecl FUN_0045d9c0(gp4::Regs* r) {
    CGP4Shader* self = reinterpret_cast<CGP4Shader*>(r->ecx);
    self->vtable = (const void*)0x005f05d8;
    gp4::Regs call = *r;
    gp4::call_regs(0x0045ef30, call);
    r->eax = call.eax;
}
GP4_IMPL(0x0045d9c0, FUN_0045d9c0, "regs(eax:u32, ecx:ptr[0x40]:bytes) -> (eax)")
