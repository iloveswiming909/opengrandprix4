#include <gp4/gp4.h>
#include <gp4/types/Class_005fa5b8.h>


// Adds delta to the value at +0x24. When field_0c is set the value wraps inside
// [field_1c, field_20]; otherwise it clamps to that range. A delta of 0 does
// nothing. Then queues a type-9 record through FUN_005b7bf0.
// FUNCTION: GP4 0x005cba10
void __fastcall MenuClampedIntValue_AddValue(Class_005fa5b8* self, void* /*edx*/, int32_t delta) {
    if (delta != 0) {
        int32_t* slot = &self->field_24;
        *slot += delta;
        if (*slot > self->field_20) {
            if (self->field_0c == 0) {
                *slot = self->field_20;
            } else {
                *slot = (self->field_1c - self->field_20) - 1 + *slot;
            }
        }
        if (*slot < self->field_1c) {
            if (self->field_0c == 0) {
                *slot = self->field_1c;
            } else {
                *slot = (self->field_20 - self->field_1c) + 1 + *slot;
            }
        }
        int32_t index = self->field_08;
        uint32_t table = GP4_ARRAY(uint32_t, 0x00b2f494)[index];
        gp4::thiscall_<0x005b7bf0, uint32_t>(reinterpret_cast<void*>(0x00b2ea18), 9u, (uint32_t)index,
                                              (uint32_t)(uintptr_t)slot, table, self->field_04);
    }
}
GP4_IMPL(0x005cba10, MenuClampedIntValue_AddValue, "thiscall(ptr[0x100]:{0x4:u32, 0x8:i32[0..7], 0xc:u8{=0,1}, 0x1c:i32[-8..8], 0x20:i32[-8..8], 0x24:i32[-8..8]}, i32[-8..8]) -> void; gfields={0x00b2f494*8/4:u32}")
