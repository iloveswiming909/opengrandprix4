#include <gp4/gp4.h>
#include <gp4/types/Class_005f0cec.h>


// Runs the empty routine 0x005ae990, stores the argument at +0x10 and passes it on to 0x004d6730 on the object at
// +4 (`ret 4`).
// FUNCTION: GP4 0x004cab90
void __fastcall FUN_004cab90(Class_005f0cec* self, void* /*edx*/, uint32_t value) {
    gp4::cdecl_<0x005ae990, void>();
    self->field_010 = value;
    gp4::thiscall_<0x004d6730, void>(self->field_004, value);
}
GP4_IMPL(0x004cab90, FUN_004cab90, "thiscall(ptr[0x20]:{4:ptr[0x268]:{0x234:u32{=0}}}, u32) -> void")
