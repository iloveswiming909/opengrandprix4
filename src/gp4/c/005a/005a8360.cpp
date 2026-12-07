#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a8360 { void** vtbl; uint8_t Unknown04[0x3c]; int32_t Value40; int32_t Value44; uint8_t Unknown48[4]; int32_t Value4c; };
#pragma pack(pop)

typedef int32_t (__thiscall *Slot_e4)(void* self, int32_t a, int32_t b);

// FUNCTION: GP4 0x005a8360
int32_t __fastcall FUN_005a8360(Unknown_005a8360* self, void* /*edx*/, int32_t arg) {
    self->Value44 = arg;
    return ((Slot_e4)self->vtbl[0xe4 / 4])(self, self->Value4c, self->Value40);
}
GP4_IMPL(0x005a8360, FUN_005a8360, "thiscall(ptr[0x60]:{0:ptr[0x100]:{0xe4:u32{=0x005a82a0,0x005a9f60}}}, i32) -> i32")
