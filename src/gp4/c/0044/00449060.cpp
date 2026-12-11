#include <gp4/gp4.h>
#include <gp4/types/CGP4CarShadowShader.h>

// Destructor body: stamps the vtable and tail-jumps to the CGP4Shader destructor (0x0045ef30).
// That routine leaves eax alone, so the caller sees eax as it came in.
// FUNCTION: GP4 0x00449060
void __cdecl CGP4CarShadowShader_Destructor(gp4::Regs* r) {
    CGP4CarShadowShader* self = reinterpret_cast<CGP4CarShadowShader*>(r->ecx);
    self->vtable = (const void*)0x005f0488;
    gp4::Regs call = *r;
    gp4::call_regs(0x0045ef30, call);
    r->eax = call.eax;
}
GP4_IMPL(0x00449060, CGP4CarShadowShader_Destructor, "regs(eax:u32, ecx:ptr[0x40]:bytes) -> (eax)")
