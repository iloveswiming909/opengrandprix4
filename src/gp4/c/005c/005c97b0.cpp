#include <gp4/gp4.h>
#include <gp4/types/Class_005fa2f8.h>

// Writes the object to a stream: the base class fields (0x005ce320), then this class's own fields,
// the entry count, and per entry the two dword arrays and the byte array (resized first to the
// count by 0x005ca040). Returns the last write's result. `ret 4`.
// FUNCTION: GP4 0x005c97b0
int __fastcall FUN_005c97b0(Class_005fa2f8* self, void* /*edx*/, int stream) {
    uint8_t* base = reinterpret_cast<uint8_t*>(self);

    gp4::thiscall_<0x005ce320, int>(self, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x360, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x364, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x370, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x374, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x380, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x384, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x390, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x3ac, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x3b8, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&self->field_3c4, 4, 1, stream);
    gp4::thiscall_<0x005ca040, void>(self, self->field_3c4);

    for (int i = 0; i < self->field_3c4; i++) {
        gp4::cdecl_<0x005c2910, int>(static_cast<int32_t*>(self->field_3c8) + i, 4, 1, stream);
        gp4::cdecl_<0x005c2910, int>(*reinterpret_cast<int32_t**>(base + 0x3cc) + i, 4, 1, stream);
        gp4::cdecl_<0x005c2910, int>(*reinterpret_cast<uint8_t**>(base + 0x3d0) + i, 1, 1, stream);
    }

    gp4::cdecl_<0x005c2910, int>(base + 0x3c0, 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(base + 0x3a4, 1, 1, stream);
    return gp4::cdecl_<0x005c2910, int>(base + 0x398, 4, 1, stream);
}
GP4_IMPL(0x005c97b0, FUN_005c97b0, "thiscall(ptr[0x3e0]:{*bytes, 0x9c*13/4:nptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}, 0x3c4:i32[0..8], 0x3c8:nptr[0x48]:bytes, 0x3cc:nptr[0x48]:bytes, 0x3d0:nptr[0x48]:bytes}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
