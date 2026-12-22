#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_0046f7d0 {
    uint8_t Unknown00[0xc84];
    float Table0c84[4];
    uint8_t Unknown0c94[4];
    uint32_t Dirty0c98;
};
#pragma pack(pop)

// Eases element `index` of the float table at +0xc84 toward the limit 0x005f07a4: adds (limit - x) * rate, but at
// least the minimum step 0x005f079c, and snaps to the constant 0x402e40f1 once it reaches the limit. Sets the
// dirty flag at +0xc98. Returns the final compare status bit (0x100 while x is below the limit).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046f7d0
int32_t __fastcall HandleCockpitLookLeft(Unknown_0046f7d0* self, void* /*edx*/, int32_t index) {
    using namespace gp4::x87;
    self->Dirty0c98 = 1;
    const float limit = GP4_GLOBAL(float, 0x005f07a4);
    const Ext step = (ext_f32(limit) - ext_f32(self->Table0c84[index])) * ext_f32(GP4_GLOBAL(float, 0x005f06b4));
    if ((fcom(step, ext_f32(GP4_GLOBAL(float, 0x005f079c))) & 0x4100u) != 0) {
        self->Table0c84[index] = narrow_f32(ext_f32(self->Table0c84[index]) + ext_f32(GP4_GLOBAL(float, 0x005f079c)));
    } else {
        self->Table0c84[index] = narrow_f32(step + ext_f32(self->Table0c84[index]));
    }
    const int32_t status = static_cast<int32_t>(fcom(ext_f32(self->Table0c84[index]), ext_f32(limit)) & 0x100u);
    if (status == 0) {
        *reinterpret_cast<uint32_t*>(&self->Table0c84[index]) = 0x402e40f1u;
    }
    return status;
}
GP4_IMPL(0x0046f7d0, HandleCockpitLookLeft, "thiscall(ptr[0xca0]:{0xc84*4/4:f32[-10..10]}, i32[0..3]) -> i32")
