#include <gp4/gp4.h>

struct Object_004cb7a0;
typedef void (__fastcall *Method_004cb7a0)(Object_004cb7a0* self);

struct Object_004cb7a0 { const Method_004cb7a0* Vtable00; };

// Calls virtual methods 1 (+4) and 8 (+0x20) of the object; the table is read again before the second call.
// Only caller 0x00509ee0, with the F1AudioDataTransfer object at 0x00b1d3dc.
// FUNCTION: GP4 0x004cb7a0
void __fastcall FUN_004cb7a0(Object_004cb7a0* self) {
    self->Vtable00[1](self);
    self->Vtable00[8](self);
}
GP4_IMPL(0x004cb7a0, FUN_004cb7a0, "thiscall(ptr[0x40]:{*bytes, 0:ptr[0x24]:{4:u32{=0x005cb680,0x004cadd0}, 0x20:u32{=0x005cb680,0x004cadd0}}}) -> void")
