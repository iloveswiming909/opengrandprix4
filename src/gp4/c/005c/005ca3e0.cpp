#include <gp4/gp4.h>
#include <gp4/types/Class_005fa2f8.h>

// Stores `value` in the per-slot tables at +0x54 (only when `store54` is set) and +0x74. For slot 0
// it also passes the value to 0x005ce020 on the member at +0xe0 and calls virtual slot +0x20 of the
// embedded object at +0x180 twice, with (0, value, store54) and (1, value, store54).
// FUNCTION: GP4 0x005ca3e0
void __fastcall FUN_005ca3e0(Class_005fa2f8* self, void* /*edx*/, int32_t slot, uint32_t value, uint8_t store54) {
    if (store54 != 0) {
        self->field_54[slot] = value;
    }
    self->field_74[slot] = value;
    if (slot == 0) {
        gp4::thiscall_<0x005ce020, int32_t>(&self->member_0e0, value);
        typedef void(__fastcall * Slot20)(void*, void*, int32_t, uint32_t, uint32_t);
        void* sub = &self->member_180;
        const uint32_t* vptr = *reinterpret_cast<const uint32_t**>(sub);
        reinterpret_cast<Slot20>(vptr[0x20 / 4])(sub, 0, 0, value, store54);
        reinterpret_cast<Slot20>(vptr[0x20 / 4])(sub, 0, 1, value, store54);
    }
}
GP4_IMPL(0x005ca3e0, FUN_005ca3e0, "thiscall(ptr[0x400]:{0xe0:u32{=0}, 0x108:i32{=0,1}, 0x180*4/4:ptr[0x40]:{0x20:u32{=0x005a8350}}}, i32[0..3], u32, u8{=0,1}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
