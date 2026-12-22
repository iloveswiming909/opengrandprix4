#include <gp4/gp4.h>
#include <gp4/types/F1AudioDataTransfer.h>

// Destructor body: stamps the vtable and tail-jumps to 0x004cadd0, which leaves eax alone,
// so the caller sees eax as it came in.
// FUNCTION: GP4 0x004cb820
void __cdecl F1AudioDataTransfer_Destructor(gp4::Regs* r) {
    F1AudioDataTransfer* self = reinterpret_cast<F1AudioDataTransfer*>(r->ecx);
    self->vtable = (const void*)0x005f0d78;
    gp4::Regs call = *r;
    gp4::call_regs(0x004cadd0, call);
    r->eax = call.eax;
}
GP4_IMPL(0x004cb820, F1AudioDataTransfer_Destructor, "regs(eax:u32, ecx:ptr[0x40]:bytes) -> (eax)")
