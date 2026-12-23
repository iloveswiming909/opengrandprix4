#include <gp4/gp4.h>
#include <gp4/types/Class_005fa6b0.h>

// Vtable slot 5 of Class_005fa6b0: writes the object's fields to the stream through 0x005c2910 (size, count 1),
// then each of the 13 objects at +0x9c (0x005c3b70) and the four children at +0xd0 (0x005d2020), with a zero
// dword in place of each missing one. Returns the last write's result.
// FUNCTION: GP4 0x005ce320
int __fastcall FUN_005ce320(Class_005fa6b0* self, void* /*edx*/, int stream) {
    uint32_t zero = 0;

    gp4::cdecl_<0x005c2910, int>(&self->field_28, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->pad_2c, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_48, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_54[4], 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_54[5], 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_54[6], 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_54[7], 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_54[0], 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_54[1], 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_54[2], 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_54[3], 4, 1, stream);

    for (int i = 0; i < 13; i++) {
        if (self->field_9c[i] != 0) {
            gp4::thiscall_<0x005c3b70, void>(reinterpret_cast<void*>(self->field_9c[i]), stream);
        } else {
            gp4::cdecl_<0x005c2910, int>(&zero, 4, 1, stream);
        }
    }

    for (int j = 0; j < 4; j++) {
        if (self->field_d0[j] != nullptr) {
            gp4::thiscall_<0x005d2020, int>(self->field_d0[j], stream);
        } else {
            gp4::cdecl_<0x005c2910, int>(&zero, 4, 1, stream);
        }
    }

    gp4::cdecl_<0x005c2910, int>(&self->field_38, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_94, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_14, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_18, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_1c, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_20, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_24, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_34, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_98, 1, 1, stream);
    return gp4::cdecl_<0x005c2910, int>(&self->field_50, 4, 1, stream);
}
GP4_IMPL(0x005ce320, FUN_005ce320, "thiscall(ptr[0x100]:{*bytes, 0x9c*13/4:nptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
