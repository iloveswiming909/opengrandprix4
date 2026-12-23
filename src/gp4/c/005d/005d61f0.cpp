#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Vtable slot 5 of Class_005fa958: writes the base class's fields (0x005ce320), then this class's own
// dwords to the stream through 0x005c2910 (size 4, count 1). Returns the last write's result.
// FUNCTION: GP4 0x005d61f0
int __fastcall FUN_005d61f0(Class_005fa958* self, void* /*edx*/, int stream) {
    gp4::thiscall_<0x005ce320, int>(self, stream);

    gp4::cdecl_<0x005c2910, int>(&self->field_1ed8, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_1edc, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_1ee0, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_1ee4, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1f1c), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1f20), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1f40), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1ed4), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1f4c), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1f48), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1f50), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_1ef8, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_1f08, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_1f00, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_1f10, 4, 1, stream);
    return gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1f18), 4, 1, stream);
}
GP4_IMPL(0x005d61f0, FUN_005d61f0, "thiscall(ptr[0x1f54]:{*bytes, 0x9c*13/4:nptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
