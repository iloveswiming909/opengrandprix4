#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa4d0.h>


static inline float Bits_005cb1c0(int32_t bits) {
    union { int32_t i; float f; } u;
    u.i = bits;
    return u.f;
}

// Sets the float at +0x20 (clamped between +0x18 and +0x1c) and, when it differed or `force` is set,
// queues a type-9 record through FUN_005b7bf0.
// FUNCTION: GP4 0x005cb1c0
void __fastcall FUN_005cb1c0(Class_005fa4d0* self, void* /*edx*/, int32_t value, uint32_t /*unused*/, char force) {
    int32_t* slot = reinterpret_cast<int32_t*>(&self->field_20);
    const uint32_t same = gp4::x87::fcom(gp4::x87::ext_f32(self->field_20),
                                         gp4::x87::ext_f32(Bits_005cb1c0(value)));
    if ((same & 0x4000u) == 0u || force != 0) {
        const uint32_t high = gp4::x87::fcom(gp4::x87::ext_f32(Bits_005cb1c0(value)),
                                             gp4::x87::ext_f32(self->field_1c));
        *slot = value;
        if ((high & 0x4100u) == 0u) {
            *slot = *reinterpret_cast<const int32_t*>(&self->field_1c);
        }
        const uint32_t low = gp4::x87::fcom(gp4::x87::ext_f32(self->field_20),
                                            gp4::x87::ext_f32(self->field_18));
        if ((low & 0x100u) != 0u) {
            *slot = *reinterpret_cast<const int32_t*>(&self->field_18);
        }
        const int32_t index = self->field_08;
        gp4::thiscall_<0x005b7bf0, uint32_t>(reinterpret_cast<void*>(0x00b2ea18), 9u, (uint32_t)index,
                                              (uint32_t)(uintptr_t)slot, GP4_ARRAY(uint32_t, 0x00b2f494)[index],
                                              self->field_04);
    }
}
// The i32 values are float bit patterns (0, 1.0f, -1.0f, 2.0f, a NaN).
GP4_IMPL(0x005cb1c0, FUN_005cb1c0, "thiscall(ptr[0x100]:{0x4:u32, 0x8:i32[0..7], 0x18:i32{=0,1065353216,-1082130432,1073741824,2143289344}, 0x1c:i32{=0,1065353216,-1082130432,1073741824,2143289344}, 0x20:i32{=0,1065353216,-1082130432,1073741824,2143289344}}, i32{=0,1065353216,-1082130432,1073741824,2143289344}, u32, u8{0,1,0x80}) -> void; gfields={0x00b2f494*8/4:u32}")
