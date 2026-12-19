#include <gp4/gp4.h>
#include <gp4/types/Class_005fa3e8.h>


// Sets the clamped value at +0x20 (between +0x18 and +0x1c) and, when it changed or `force` is set,
// queues a type-9 record through FUN_005b7bf0.
// FUNCTION: GP4 0x005caec0
void __fastcall FUN_005caec0(Class_005fa3e8* self, void* /*edx*/, int32_t value, uint32_t /*unused*/, char force) {
    int32_t* slot = &self->field_20;
    if (*slot != value || force != 0) {
        *slot = value;
        if (value > self->field_1c) {
            *slot = self->field_1c;
        }
        if (*slot < self->field_18) {
            *slot = self->field_18;
        }
        int32_t index = self->field_08;
        uint32_t table = GP4_ARRAY(uint32_t, 0x00b2f494)[index];
        gp4::thiscall_<0x005b7bf0, uint32_t>(reinterpret_cast<void*>(0x00b2ea18), 9u, (uint32_t)index,
                                              (uint32_t)(uintptr_t)slot, table, self->field_04);
    }
}
GP4_IMPL(0x005caec0, FUN_005caec0, "thiscall(ptr[0x100]:{0x4:u32, 0x8:i32[0..7], 0x18:i32[-8..8], 0x1c:i32[-8..8], 0x20:i32[-8..8]}, i32[-8..8], u32, u8{0,1,0x80}) -> void; gfields={0x00b2f494*8/4:u32}")
