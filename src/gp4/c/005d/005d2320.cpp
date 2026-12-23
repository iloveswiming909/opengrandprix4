#include <gp4/gp4.h>
#include <gp4/types/Class_005fa754.h>

// Passes the name at +0x3a0 to the embedded object at +0xe0, then the three values at +0x3ac..+0x3b4,
// and runs 0x005ced80 on the whole object.
// FUNCTION: GP4 0x005d2320
double __fastcall FUN_005d2320(Class_005fa754* self) {
    gp4::thiscall_<0x005d9320, int>(&self->member_0e0, GP4_FIELD(const char*, self, 0x3a0));
    gp4::thiscall_<0x005d9eb0, int>(&self->member_0e0, GP4_FIELD(int32_t, self, 0x3ac),
                                    GP4_FIELD(int32_t, self, 0x3b4), GP4_FIELD(int32_t, self, 0x3b0));
    return gp4::thiscall_<0x005ced80, double>(self);  // leaves a float sum in st0
}
GP4_IMPL(0x005d2320, FUN_005d2320,
         "thiscall(ptr[0x400]:{0x48:u32{=0,2,10}, 0x4c:u32{=0,2,10}, 0x9a:u8{=0}, 0xe0:nptr[0x2a0]:bytes, 0x3a0:u32{=0x0064b0d8}, 0x3ac:i32[0..2], 0x3b0:i32[0..2], 0x3b4:i32[0..2]}) -> f64; gfields={0x009ed5d4:ptr[0x40]:u8{=0,0x41,0x5c}}")
