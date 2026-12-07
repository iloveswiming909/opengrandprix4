#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb080 { uint32_t Vptr00; uint8_t Unknown04[0x14]; int32_t Value18; int32_t Value1c; uint8_t Unknown20[0xe0]; };
#pragma pack(pop)

// Base constructor 0x005cad60, then installs the vtable 0x005fa45c and clears +0x18/+0x1c. Returns this.
// FUNCTION: GP4 0x005cb080
Unknown_005cb080* __fastcall FUN_005cb080(Unknown_005cb080* self, void* /*edx*/) {
    gp4::thiscall_<0x005cad60, void>(self);
    self->Vptr00 = 0x005fa45c;
    self->Value18 = 0;
    self->Value1c = 0;
    return self;
}
GP4_IMPL(0x005cb080, FUN_005cb080, "thiscall(ptr[0x100]:bytes) -> u32")
