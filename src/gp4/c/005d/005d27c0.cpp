#include <gp4/gp4.h>

typedef int32_t(__stdcall* Slot_38)(int32_t arg, int32_t zero);
#pragma pack(push, 1)
struct Object_005d27c0 { const uint32_t* Vptr00; };
#pragma pack(pop)

// Calls virtual slot 0x38 with (arg, 0).
// FUNCTION: GP4 0x005d27c0
int32_t __fastcall FUN_005d27c0(Object_005d27c0* self, void* /*edx*/, int32_t arg) {
    Slot_38 fn = (Slot_38)self->Vptr00[14];
    return fn(arg, 0);
}
GP4_IMPL(0x005d27c0, FUN_005d27c0, "thiscall(ptr[0x10]:{0:ptr[0x50]:{0x38:u32{=0x005a82a0}}}, i32) -> i32")
