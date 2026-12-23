#include <gp4/gp4.h>
#include <gp4/types/Class_005fa9d4.h>

// Writes the object to the stream: the base part (0x005ce320), the "any child is active" flag from 0x005d8380
// (stored at +0x700), then its own fields through 0x005c2910.
// FUNCTION: GP4 0x005d7d10
int32_t __fastcall FUN_005d7d10(Class_005fa9d4* self, void* /*edx*/, int32_t stream) {
    gp4::thiscall_<0x005ce320, int>(self, stream);
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    base[0x700] = gp4::thiscall_<0x005d8380, uint8_t>(self);
    gp4::cdecl_<0x005c2910, int>(&self->field_710, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x734, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x704, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_718, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_708, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_720, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x730, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_728, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_738, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x73c, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x740, 1, 1, stream);
    return gp4::cdecl_<0x005c2910, int>(base + 0x700, 1, 1, stream);
}
GP4_IMPL(0x005d7d10, FUN_005d7d10, "thiscall(ptr[0x800]:{*bytes, 0x9c*13/4:nptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{0x8:nptr[0x20]:{0x8:u32{=0}, 0x10:u32{0x9,0xa,0xb}}, 0x10:u32{0x9,0xa,0xb}}, 0x10:u32{0x9,0xa,0xb}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
