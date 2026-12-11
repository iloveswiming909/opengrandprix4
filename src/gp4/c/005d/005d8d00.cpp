#include <gp4/gp4.h>
#include <gp4/types/Class_005faa50.h>

// Virtual slot 24 of Class_005faa50: forwards (a, b, 0, 0) to the base handler 0x005ce930, then for
// the holder selected by field_0fc: a == 6 runs 0x005c2010 and clears byte +0x130; a == 5 runs
// 0x005c20b0 and a == 4 does not; both set byte +0x130.
// FUNCTION: GP4 0x005d8d00
void __fastcall FUN_005d8d00(Class_005faa50* self, void* /*edx*/, int32_t a, int32_t b, int32_t /*c*/, int32_t /*d*/) {
    gp4::thiscall_<0x005ce930, int32_t>(self, a, b, 0, 0);
    void* holder = GP4_ARRAY(void*, 0x00b35afc)[self->field_0fc];
    if (holder == nullptr) {
        return;
    }
    if (a == 6) {
        gp4::thiscall_<0x005c2010, int32_t>(holder);
        GP4_FIELD(uint8_t, self, 0x130) = 0;
        return;
    }
    if (a == 5) {
        gp4::thiscall_<0x005c20b0, int32_t>(holder);
    } else if (a != 4) {
        return;
    }
    GP4_FIELD(uint8_t, self, 0x130) = 1;
}
GP4_IMPL(0x005d8d00, FUN_005d8d00, "thiscall(ptr[0x140]:{0xfc:u32[0..7]}, i32{=3,4,5,6}, i32, i32, i32) -> void; gfields={0x00b35afc*8/4:nptr[0x40]:layout=holder_005c2010}")
