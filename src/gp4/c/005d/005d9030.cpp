#include <gp4/gp4.h>
#include <gp4/types/Class_005faacc.h>

// Stores `value` at +0x124 (and at +0x120 when `keep` is set). If the byte at +0x138 is set and the
// value is non-zero it is looked up through 0x005bcd00 / 0x005cbb50 before 0x005cd650 runs on the
// sub-object at +0xe0.
// FUNCTION: GP4 0x005d9030
int32_t __fastcall FUN_005d9030(Class_005faacc* self, void* /*edx*/, int32_t unused, uint32_t value, uint8_t keep) {
    if (keep != 0) {
        self->field_120 = value;
    }
    self->field_124 = value;
    if (GP4_FIELD(uint8_t, self, 0x138) != 0 && value != 0) {
        void* obj = reinterpret_cast<void*>(
            gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), value));
        value = gp4::thiscall_<0x005cbb50, uint32_t>(obj);
    }
    return gp4::thiscall_<0x005cd650, int32_t>(&self->member_0e0, value);
}
GP4_IMPL(0x005d9030, FUN_005d9030, "thiscall(ptr[0x200]:{*bytes, 0xe0:u32{=0}, 0xf4:u32{=5}, 0xfc:u32{=0}, 0x108:u32{=0}, 0x138:u8{=0,1}}, i32, u32{=0,5}, u8{=0,1}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e5b4:u32{=0},0x00b471c4:ptr[0x100]:{*bytes, 0x24:ptr[0x40]:{0x24:i32{=0}, 0x28:ptr[0x40]:{0:u32{=0,5}}}}}")
