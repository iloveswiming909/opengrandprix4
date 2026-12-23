#include <gp4/gp4.h>
#include <gp4/types/Class_005fa7d4.h>

// Vtable slot 5 of Class_005fa7d4: runs the base class's writer (0x005ce320), then writes its own fields to the
// stream through 0x005c2910 (size, count). Returns the last write's result.
// FUNCTION: GP4 0x005d3310
int __fastcall FUN_005d3310(Class_005fa7d4* self, void* /*edx*/, int stream) {
    gp4::thiscall_<0x005ce320, int>(self, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x7ac), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x7b4), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_7c4, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x7d0), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x7d8), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x7e0), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x7e8), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x7f0), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x7f8), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x810), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint8_t, self, 0x818), 1, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint8_t, self, 0x7c0), 1, 4, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x800), 4, 1, stream);
    return gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x808), 4, 1, stream);
}
GP4_IMPL(0x005d3310, FUN_005d3310, "thiscall(ptr[0x820]:{*bytes, 0x9c*13/4:nptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
