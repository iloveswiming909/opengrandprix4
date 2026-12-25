#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f06b4 GP4_GLOBAL(float, 0x005f06b4)
#define DAT_005f079c GP4_GLOBAL(float, 0x005f079c)
#define DAT_005f07a0 GP4_GLOBAL(float, 0x005f07a0)

#pragma pack(push, 1)
struct Unknown_0046f750 { uint8_t Unknown00[0xc84]; float Table0c84[18]; uint32_t Unknown0ccc; };
#pragma pack(pop)

// Eases look angle `index` of the cockpit towards the limit DAT_005f07a0 and clamps it there;
// also clears the dword at +0xc98.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046f750
void __fastcall HandleCockpitLookRight(Unknown_0046f750* self, void* /*edx*/, int index) {
    using namespace gp4::x87;
    *reinterpret_cast<uint32_t*>(&self->Table0c84[5]) = 0;
    const Ext step = (ext_f32(self->Table0c84[index]) - ext_f32(DAT_005f07a0)) * ext_f32(DAT_005f06b4);
    if ((fcom(step, ext_f32(DAT_005f079c)) & 0x4100) == 0) {
        self->Table0c84[index] = narrow_f32(ext_f32(self->Table0c84[index]) - step);
    } else {
        self->Table0c84[index] = narrow_f32(ext_f32(self->Table0c84[index]) - ext_f32(DAT_005f079c));
    }
    const uint32_t status = fcom(ext_f32(self->Table0c84[index]), ext_f32(DAT_005f07a0)) & 0x4100;
    if (status == 0x100 || status == 0x4000) {
        *reinterpret_cast<uint32_t*>(&self->Table0c84[index]) = 0x3eb2b8c3u;
    }
}
GP4_IMPL(0x0046f750, HandleCockpitLookRight, "thiscall(ptr[0xd00]:f32, i32[0..13]) -> void")
