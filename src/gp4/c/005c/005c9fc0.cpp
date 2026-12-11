#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

// Copies the current value of each of the six (value, value) pairs at +0x360..+0x390 to the pair
// after it (+0x368..+0x394), then stores the int at +0x3ac divided by the ints at 0x009ed5b8 and
// 0x009ed5bc (quotient taken in extended precision, stored as float) at +0x3b0 and +0x3b4, and
// finishes with the accepted routine 0x005cecc0 (jump).
// FUNCTION: GP4 0x005c9fc0
void __fastcall FUN_005c9fc0(Class_005fa2f8* self) {
    uint32_t* w = reinterpret_cast<uint32_t*>(self);
    w[0x368 / 4] = w[0x360 / 4];
    w[0x36c / 4] = w[0x364 / 4];
    w[0x378 / 4] = w[0x370 / 4];
    w[0x37c / 4] = w[0x374 / 4];
    w[0x388 / 4] = w[0x380 / 4];
    w[0x38c / 4] = w[0x384 / 4];
    w[0x394 / 4] = w[0x390 / 4];
    gp4::x87::Ext n = gp4::x87::ext((double)(int32_t)w[0x3ac / 4]);
    gp4::x87::Ext d0 = gp4::x87::ext((double)GP4_GLOBAL(int32_t, 0x009ed5b8));
    GP4_FIELD(float, self, 0x3b0) = gp4::x87::narrow_f32(n / d0);
    gp4::x87::Ext d1 = gp4::x87::ext((double)GP4_GLOBAL(int32_t, 0x009ed5bc));
    GP4_FIELD(float, self, 0x3b4) = gp4::x87::narrow_f32(n / d1);
    gp4::thiscall_<0x005cecc0, void>(self);
}
GP4_IMPL(0x005c9fc0, FUN_005c9fc0, "thiscall(ptr[0x400]:{0x3ac:i32[-1000..1000]}) -> void; gfields={0x009ed5b8:i32{=1,2,3,7,100,-5,0}, 0x009ed5bc:i32{=1,2,3,9,640,-3,0}}")
