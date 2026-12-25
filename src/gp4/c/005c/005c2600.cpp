#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005c2600 { uint8_t Unknown00[0x4c]; float X4c; float Y50; };
#pragma pack(pop)

// Adds a delta, scaled by the divisors at 0x009ed5b8/0x009ed5bc, to the pair at +0x4c/+0x50,
// clamps both to the range at 0x005fa0c4..0x005fa0d0 and passes them to 0x005cd400.
// FUNCTION: GP4 0x005c2600
void __fastcall FUN_005c2600(Unknown_005c2600* self, void* /*edx*/, int32_t dx, int32_t dy) {
    using namespace gp4::x87;
    self->X4c = narrow_f32(ext_i32(dx) / ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)) + ext_f32(self->X4c));
    self->Y50 = narrow_f32(ext_i32(dy) / ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc)) + ext_f32(self->Y50));

    if (!(self->X4c >= GP4_GLOBAL(float, 0x005fa0c4))) {
        self->X4c = 0.0f;
    } else if (self->X4c > GP4_GLOBAL(float, 0x005fa0d0)) {
        self->X4c = 1.0f;
    }

    if (!(self->Y50 >= GP4_GLOBAL(float, 0x005fa0c4))) {
        self->Y50 = 0.0f;
    } else if (self->Y50 > GP4_GLOBAL(float, 0x005fa0d0)) {
        self->Y50 = 1.0f;
    }
    gp4::thiscall_<0x005cd400, int>(self, *reinterpret_cast<int32_t*>(&self->X4c),
                                    *reinterpret_cast<int32_t*>(&self->Y50));
}
GP4_IMPL(0x005c2600, FUN_005c2600, "thiscall(ptr[0x100]:{*bytes, 0x4c:f32{=0.0,0.5,1.0,-0.25,1.5}, 0x50:f32{=0.0,0.5,1.0,-0.25,1.5}}, i32[-800..800], i32[-600..600]) -> void; gfields={0x009ed5b8:i32{=640,800,1}, 0x009ed5bc:i32{=480,600,1}}")
