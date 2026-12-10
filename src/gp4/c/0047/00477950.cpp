#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00477950 { void* Slots[0x10]; };
#pragma pack(pop)

// Forwards to FUN_00474d20 (a stack-shuffling jump to the text drawing routine 0x473b20) on the
// object in slot `index` (a4) of this pointer table, passing a1, a2, a5, a6.
// FUNCTION: GP4 0x00477950
int32_t __fastcall FUN_00477950(Unknown_00477950* self, void* /*edx*/, int32_t a1, int32_t a2, int32_t a3,
                                int32_t index, int32_t a5, int32_t a6) {
    (void)a3;
    return gp4::thiscall_<0x00474d20, int32_t>(self->Slots[index], a1, a2, a5, a6);
}
GP4_IMPL(0x00477950, FUN_00477950, "thiscall(ptr[0x40]:{0*4/4:ptr[0x480]:{0x468:u32{=2,3,7}, 0x474:u32{=0}}}, i32, i32, i32, i32[0..3], i32, i32) -> i32")
