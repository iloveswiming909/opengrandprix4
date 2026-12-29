#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Triple_00491c50 { uint32_t Word00; uint32_t Word04; uint32_t Word08; };
#pragma pack(pop)

// Copy constructor of a 12-byte value: copies three dwords from the stack argument to the object
// and returns the object (eax = ecx).
// Callers can read more than eax after the call, so the outputs are the registers the original leaves.
// FUNCTION: GP4 0x00491c50
void __cdecl FUN_00491c50(gp4::Regs* r, const Triple_00491c50* src) {
    Triple_00491c50* self = reinterpret_cast<Triple_00491c50*>(r->ecx);
    self->Word00 = src->Word00;
    const uint32_t second = src->Word04;
    self->Word04 = second;
    const uint32_t third = src->Word08;
    self->Word08 = third;
    r->eax = reinterpret_cast<uint32_t>(self);
    r->ecx = third;
    r->edx = second;
}
GP4_IMPL(0x00491c50, FUN_00491c50, "regs(ecx:ptr[0x10]:bytes, arg0:ptr[0x10]:bytes) -> (eax, ecx, edx); pop=4")
