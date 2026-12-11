#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Collects the non-zero ids this object owns into the output array: the id at +0x1f50, then every
// non-zero entry the table at 0x00b308d8 holds for the index at +0x1f48 (keys 1..count), then
// whatever the base routine 0x005ce2f0 appends.
// FUNCTION: GP4 0x005d64f0
void __fastcall FUN_005d64f0(Class_005fa958* self, void* /*edx*/, int32_t* out) {
    int32_t first = GP4_FIELD(int32_t, self, 0x1f50);
    if (first != 0) {
        *out = first;
        out++;
    }
    void* table = (void*)0x00b308d8;
    int32_t count = gp4::thiscall_<0x005bae70, int32_t>(table, GP4_FIELD(int32_t, self, 0x1f48));
    for (int32_t key = 1; key <= count; key++) {
        int32_t value = gp4::thiscall_<0x005bae90, int32_t>(table, GP4_FIELD(int32_t, self, 0x1f48), key);
        if (value != 0) {
            *out = value;
            out++;
        }
    }
    gp4::thiscall_<0x005ce2f0, void>(self, out);
}
GP4_IMPL(0x005d64f0, FUN_005d64f0, "thiscall(ptr[0x2000]:{0x1f48:i32[0..3], 0x1f50:u32{=0,5}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x80]:{0x8:nptr[0x80]:{0x8:u32{=0}, 0x10:u32{0xe,0xf,0x10,0x13,0x14,0x1d,0x1e}, 0x18:u32{=0,0x1234}, 0x50:u32{=0,0x2345}, 0x64:u32{=0,0x3456}, 0x74:u32{=0,0x4567}}, 0x10:u32{0xe,0xf,0x10,0x13,0x14,0x1d,0x1e}, 0x18:u32{=0,0x1234}, 0x50:u32{=0,0x2345}, 0x64:u32{=0,0x3456}, 0x74:u32{=0,0x4567}}}}, ptr[0x200]:bytes) -> void; gfields={0x00b308e0*4/4:nptr[0x20]:{0xc:i32[0..3], 0x10:nptr[0x20]:{0:nptr[0x20]:{0:u32{=0}, 8:i32, 0x10:u32{=0,1,2,3}}, 8:i32, 0x10:u32{=0,1,2,3}}}}")
