#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850.h>


// Setter: sets the flag byte at +0xb1 and stores the stack argument in the dword at +0xb4.
// FUNCTION: GP4 0x0047dd60
void __fastcall FUN_0047dd60(Class_005f0850* self, void* /*edx*/, uint32_t value) {
    self->field_0b1 = 1;
    self->field_0b4 = value;
}
GP4_IMPL(0x0047dd60, FUN_0047dd60, "thiscall(ptr[0x100]:bytes, i32) -> void")
