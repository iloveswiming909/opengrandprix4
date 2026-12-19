#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_459670 {
    uint8_t Unknown00[0x1ec];
    uint32_t Count1ec;
    uint8_t* Records1f0;   // array of 0x1cc-byte records
};
#pragma pack(pop)

// Calls FUN_00468790 on each 0x1cc-byte record with the argument.
// FUNCTION: GP4 0x00459670
void __fastcall FUN_00459670(Unknown_459670* self, void* /*edx*/, int arg) {
    for (uint32_t i = 0; i < self->Count1ec; i++) {
        gp4::thiscall_<0x00468790, void>(self->Records1f0 + i * 0x1cc, arg);
    }
}
GP4_IMPL(0x00459670, FUN_00459670, "thiscall(ptr[0x1f8]:{0x1ec:u32[0..3], 0x1f0:ptr[0x600]:{0x14c*3/0x1cc:u32{=0}}}, f32[0..2]) -> void")
