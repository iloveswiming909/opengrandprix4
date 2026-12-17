#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

typedef void(__fastcall* Slot_005c9630)(void*);

// Draws the widget: runs the vtable slot +0x64 unless the flag at 0x00b4764a is set, draws the member at
// +0xe0, runs slot +8 of the sub-object at +0x180, sets the clip rectangle inset by (+0x3b0, +0x3b4) through
// 0x005b9ea0, draws the member at +0x120 when +0x3a4 is set, draws each 0x28-byte item (array +0x3d8,
// count +0x3c4) through 0x005c8d90, then calls 0x005b9fe0.
// FUNCTION: GP4 0x005c9630
void __fastcall FUN_005c9630(Class_005fa2f8* self, void* /*edx*/) {
    using namespace gp4::x87;
    if (GP4_GLOBAL(uint8_t, 0x00b4764a) == 0) {
        reinterpret_cast<Slot_005c9630>(reinterpret_cast<void* const*>(self->vtable)[0x64 / 4])(self);
    }
    gp4::thiscall_<0x005cd4d0, int32_t>(reinterpret_cast<uint8_t*>(self) + 0xe0);
    void* sub = reinterpret_cast<uint8_t*>(self) + 0x180;
    reinterpret_cast<Slot_005c9630>(reinterpret_cast<void* const*>(*reinterpret_cast<void**>(sub))[2])(sub);
    const float inset_x = GP4_FIELD(float, self, 0x3b0);
    const float inset_y = GP4_FIELD(float, self, 0x3b4);
    const float h = narrow_f32(ext_f32(self->field_90) - (ext_f32(inset_y) + ext_f32(inset_y)));
    const float w = narrow_f32(ext_f32(self->field_8c) - (ext_f32(inset_x) + ext_f32(inset_x)));
    const float y = narrow_f32(ext_f32(self->field_88) + ext_f32(inset_y));
    const float x = narrow_f32(ext_f32(self->field_84) + ext_f32(inset_x));
    gp4::thiscall_<0x005b9ea0, int32_t>(reinterpret_cast<void*>(0x00b475c8), x, y, w, h, 0, GP4_FIELD(int32_t, self, 0x178), 0);
    if (GP4_FIELD(uint8_t, self, 0x3a4) != 0) {
        gp4::thiscall_<0x005cd4d0, int32_t>(reinterpret_cast<uint8_t*>(self) + 0x120);
    }
    uint8_t* items = GP4_FIELD(uint8_t*, self, 0x3d8);
    for (int32_t i = 0; i < self->field_3c4; i++) {
        if (items != nullptr) {
            gp4::thiscall_<0x005c8d90, int32_t>(items + i * 0x28);
        }
    }
    gp4::thiscall_<0x005b9fe0, int32_t>(reinterpret_cast<void*>(0x00b475c8));
}
GP4_IMPL(0x005c9630, FUN_005c9630, "thiscall(ptr[0x3dc]:layout=obj_005c9630) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8+rscache_00b2dd20")
