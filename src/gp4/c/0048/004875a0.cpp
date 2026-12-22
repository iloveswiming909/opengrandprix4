#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0944 GP4_GLOBAL(float, 0x005f0944)

#pragma pack(push, 1)
struct Unknown_004875a0 {
    uint8_t Unknown00[0x49e4];
    float Value49e4[256];
};
#pragma pack(pop)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004875a0
void __fastcall CarModel_SetWheelSpinRate(Unknown_004875a0* self, void* /*edx*/, int id, int value) {
    uint32_t slot = 0xff;
    switch (id) {
    case 0x12: slot = 0; break;
    case 0x14: slot = 1; break;
    case 0x16: slot = 2; break;
    case 0x18: slot = 3; break;
    default: break;
    }
    self->Value49e4[slot] = gp4::x87::narrow_f32(gp4::x87::ext_i32(value) * gp4::x87::ext_f32(DAT_005f0944));
}
GP4_IMPL(0x004875a0, CarModel_SetWheelSpinRate, "thiscall(ptr[0x4e00]:bytes, i32{=0x12,0x13,0x14,0x16,0x18,0x19,0x20}, i32[-1000..1000]) -> void")
