#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d6db0 { uint8_t Unknown00[0x1ef0]; int32_t Value1ef0; int32_t Value1ef4; uint8_t Unknown1ef8[8]; };
#pragma pack(pop)

// Returns the dword at +0x1ef0 when the argument is 0, else the dword at +0x1ef4.
// FUNCTION: GP4 0x005d6db0
int32_t __fastcall FUN_005d6db0(Unknown_005d6db0* self, void* /*edx*/, int32_t which) {
    if (which == 0) {
        return self->Value1ef0;
    }
    return self->Value1ef4;
}
GP4_IMPL(0x005d6db0, FUN_005d6db0, "thiscall(ptr[0x1f00]:bytes, i32{=0,1,2}) -> i32")
