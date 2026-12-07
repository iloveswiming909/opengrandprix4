#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d5260 { uint8_t Unknown00[0x18c]; int32_t Value18c; uint8_t Unknown190[4]; int32_t Value194; uint8_t Unknown198[8]; };
#pragma pack(pop)

// Returns the dword at +0x18c when the argument is 0, else the dword at +0x194.
// FUNCTION: GP4 0x005d5260
int32_t __fastcall FUN_005d5260(Unknown_005d5260* self, void* /*edx*/, int32_t which) {
    if (which == 0) {
        return self->Value18c;
    }
    return self->Value194;
}
GP4_IMPL(0x005d5260, FUN_005d5260, "thiscall(ptr[0x1a0]:bytes, i32{=0,1,2}) -> i32")
