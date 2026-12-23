#include <gp4/gp4.h>
#include <gp4/types/Class_005faacc.h>

// Writes the object to the stream: the base part (0x005ce320), then its own fields through 0x005c2910.
// FUNCTION: GP4 0x005d90d0
int32_t __fastcall FUN_005d90d0(Class_005faacc* self, void* /*edx*/, int32_t stream) {
    gp4::thiscall_<0x005ce320, int>(self, stream);
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    gp4::cdecl_<0x005c2910, int>(&self->field_120, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_130, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_134, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_128, 4, 1, stream);
    return gp4::cdecl_<0x005c2910, int>(base + 0x138, 1, 1, stream);
}
GP4_IMPL(0x005d90d0, FUN_005d90d0, "thiscall(ptr[0x140]:{*bytes, 0x9c*13/4:nptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
