#include <gp4/gp4.h>
#include <gp4/types/Class_005fa5b8.h>


// Passes the object to FUN_005cae10, then hands its fields one after another to FUN_005c2910 with the
// same stream handle: +0x1c, +0x20, +0x24, +0x18 (dwords), the +0x18 dwords behind +0x28, +0x2c and the
// byte at +0x0c.
// FUNCTION: GP4 0x005cbc70
int32_t __fastcall FUN_005cbc70(Class_005fa5b8* self, void* /*edx*/, int32_t stream) {
    gp4::thiscall_<0x005cae10, int32_t>(self, stream);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_1c, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_20, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_24, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_18, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int32_t>(self->field_28, 4, self->field_18, stream);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_2c, 4, 1, stream);
    return gp4::cdecl_<0x005c2910, int32_t>(reinterpret_cast<uint8_t*>(self) + 0xc, 1, 1, stream);
}
GP4_IMPL(0x005cbc70, FUN_005cbc70, "thiscall(ptr[0x100]:{*bytes, 0x18:u32[0..4], 0x28:ptr[0x40]:bytes}, i32[0..7]) -> i32; globals=layout=crt_stream_table_00b476f8")
