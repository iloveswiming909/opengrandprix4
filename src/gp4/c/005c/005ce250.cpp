#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa228.h>

// Calls FUN_005bb540 on the object at 0x00b2ee40 with a position taken from the object at
// 0x00b4763c (its +0x4c and +0x50 floats plus two constants; zero when there is none) and this->field_34.
// FUNCTION: GP4 0x005ce250
int __fastcall FUN_005ce250(Class_005fa228* self, void* /*edx*/) {
    using namespace gp4::x87;
    float first = 0.0f;
    float second = 0.0f;
    uint8_t* anchor = GP4_GLOBAL(uint8_t*, 0x00b4763c);
    if (anchor != nullptr) {
        first = to_f32(narrow(ext_f32(GP4_FIELD(float, anchor, 0x4c)) + ext_f32(GP4_GLOBAL(float, 0x005fa118))));
        second = to_f32(narrow(ext_f32(GP4_FIELD(float, anchor, 0x50)) + ext_f32(GP4_GLOBAL(float, 0x005fa114))));
    }
    return gp4::thiscall_<0x005bb540, int>(&GP4_GLOBAL(uint8_t, 0x00b2ee40), first, second, self->field_34);
}
GP4_IMPL(0x005ce250, FUN_005ce250,
         "thiscall(ptr[0x40]:{0x34:u32{=0}}) -> i32; globals=fuzz:i32; gfields={0x00b2f460:u32{=0}, 0x00b4763c:nptr[0x60]:{0x4c:f32[-100..100], 0x50:f32[-100..100]}}")
