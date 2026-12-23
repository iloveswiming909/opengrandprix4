#include <gp4/gp4.h>
#include <gp4/types/Class_005faa50.h>

// Slot 5 of Class_005faa50: runs the base writer 0x005ce320, then writes this class's fields to the stream
// through 0x005c2910 (size, count 1). Returns the last write's result.
// FUNCTION: GP4 0x005d8ac0
int __fastcall FUN_005d8ac0(Class_005faa50* self, void* /*edx*/, int stream) {
    gp4::thiscall_<0x005ce320, int>(self, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_0fc, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->pad_100[0], 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->pad_100[4], 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_108, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_10c, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_120, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_124, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_128, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_12c, 4, 1, stream);
    return gp4::cdecl_<0x005c2910, int>(&self->pad_130[1], 1, 1, stream);
}
GP4_IMPL(0x005d8ac0, FUN_005d8ac0, "thiscall(ptr[0x140]:{*bytes, 0x9c*13/4:nptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
