#include <gp4/gp4.h>
#include <gp4/types/Class_005fa850.h>

// Stores a value in slot `index` of the item's +0x74 array (and of the +0x54 array when `both` is
// set), then passes the first +0x74 element to 0x005da4d0 on the object embedded at +0xe0.
// FUNCTION: GP4 0x005d4200
int32_t __fastcall FUN_005d4200(Class_005fa850* self, void* /*edx*/, int32_t index, uint32_t value,
                                uint8_t both) {
    if (self->field_28 == 0x36b) {
        self->field_28 = 0x36b;
    }
    if (both) {
        self->field_54[index] = value;
    }
    self->field_74[index] = value;
    return gp4::thiscall_<0x005da4d0, int32_t>(reinterpret_cast<uint8_t*>(self) + 0xe0,
                                               self->field_74[0]);
}
GP4_IMPL(0x005d4200, FUN_005d4200,
    "thiscall(ptr[0x400]:{*bytes,0x28:u32{=0x36b,1},0xe4:u32{=0}}, i32[0..3], i32, i32{=0,1,0x100}) -> i32")
