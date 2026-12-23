#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>

// Passes the four saved values at +0x188..+0x194 back through the virtual methods at vtable slots +0x24
// and +0x28 (for index 0, then index 1), then runs 0x005ced00 on the object.
// FUNCTION: GP4 0x005d52c0
void __fastcall FUN_005d52c0(Class_005fa8cc* self, void* /*edx*/) {
    typedef void(__fastcall * Method)(void*, void*, int32_t, int32_t, int32_t);
    (*reinterpret_cast<Method**>(self))[0x24 / 4](self, nullptr, 0, self->field_188, 0);
    (*reinterpret_cast<Method**>(self))[0x28 / 4](self, nullptr, 0, self->field_18c, 0);
    (*reinterpret_cast<Method**>(self))[0x24 / 4](self, nullptr, 1, self->field_190, 0);
    (*reinterpret_cast<Method**>(self))[0x28 / 4](self, nullptr, 1, self->field_194, 0);
    gp4::thiscall_<0x005ced00, void>(self);
}
GP4_IMPL(0x005d52c0, FUN_005d52c0,
         "thiscall(ptr[0x200]:{*bytes, 0:ptr[0x40]:{4:u32{=0x005a8350}, 0xc:u32{=0x005a8350}, 0x20:u32{=0x005a8350}, 0x24:u32{=0x005a8350}, 0x28:u32{=0x005a8350}}, 0x74:i32, 0x78:i32, 0x7c:i32, 0x80:i32, 0x84:i32, 0x88:i32, 0x8c:i32, 0x90:i32}) -> void")
