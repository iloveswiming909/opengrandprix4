#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>

// Slot 5 of Class_005fa8cc: runs the base writer 0x005ce320, then writes this class's fields to the stream
// through 0x005c2910 (size 4, count 1). Returns the last write's result.
// FUNCTION: GP4 0x005d4a40
int __fastcall FUN_005d4a40(Class_005fa8cc* self, void* /*edx*/, int stream) {
    gp4::thiscall_<0x005ce320, int>(self, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_178, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_17c, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_180, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_184, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1c4), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1b8), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x1b4), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x168), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_170, 4, 1, stream);
    return gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x16c), 4, 1, stream);
}
GP4_IMPL(0x005d4a40, FUN_005d4a40, "thiscall(ptr[0x1e0]:{*bytes, 0x9c*13/4:nptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
