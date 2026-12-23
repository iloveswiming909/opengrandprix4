#include <gp4/gp4.h>
#include <gp4/types/Class_005fa3e8.h>


// Adds `delta` to the value at +0x20, keeping it between +0x18 and +0x1c: clamps, or wraps round when
// the byte at +0x0c is set, then queues a type-9 record through FUN_005b7bf0. A zero delta does nothing.
// FUNCTION: GP4 0x005caf10
void __fastcall FUN_005caf10(Class_005fa3e8* self, void* /*edx*/, int32_t delta) {
    if (delta != 0) {
        int32_t* slot = &self->field_20;
        const int32_t value = *slot + delta;
        const int32_t max = self->field_1c;
        *slot = value;
        if (value > max) {
            if (self->field_0c != 0) {
                *slot = self->field_18 - max + value - 1;
            } else {
                *slot = max;
            }
        }
        const int32_t min = self->field_18;
        if (*slot < min) {
            if (self->field_0c != 0) {
                *slot = max - min + *slot + 1;
            } else {
                *slot = min;
            }
        }
        const int32_t index = self->field_08;
        gp4::thiscall_<0x005b7bf0, uint32_t>(reinterpret_cast<void*>(0x00b2ea18), 9u, (uint32_t)index,
                                              (uint32_t)(uintptr_t)slot, GP4_ARRAY(uint32_t, 0x00b2f494)[index],
                                              self->field_04);
    }
}
GP4_IMPL(0x005caf10, FUN_005caf10, "thiscall(ptr[0x100]:{0x4:u32, 0x8:i32[0..7], 0xc:u8{0,1,0x80}, 0x18:i32[-8..8], 0x1c:i32[-8..8], 0x20:i32[-8..8]}, i32[-8..8]) -> void; gfields={0x00b2f494*8/4:u32}")
