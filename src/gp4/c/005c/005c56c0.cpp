#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

static __forceinline int32_t Write(void* src, int32_t size, int32_t stream) {
    return gp4::cdecl_<0x005c2910, int32_t>(src, size, 1, stream);  // stream write
}

// Writes the object to the menu file stream: the base class part (0x005ce320), then this class's own fields.
// Counterpart of the loader at 0x005c5870.
// FUNCTION: GP4 0x005c56c0
int32_t __fastcall FUN_005c56c0(Class_005fa228* self, void* /*edx*/, int32_t stream) {
    gp4::thiscall_<0x005ce320, void>(self, stream);
    Write(&self->field_398, 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0xf0), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0xf4), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x294), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x298), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x29c), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x2a0), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x388), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x38c), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x390), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x394), 4, stream);
    Write(&self->field_3a8, 4, stream);
    Write(&self->field_398, 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x3b0), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x3ac), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x384), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x3b4), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x3b8), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x3bc), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x3c0), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x3c4), 4, stream);
    Write(&GP4_FIELD(int32_t, self, 0x3c8), 4, stream);
    return Write(&GP4_FIELD(uint8_t, self, 0x3cc), 1, stream);
}
GP4_IMPL(0x005c56c0, FUN_005c56c0, "thiscall(ptr[0x3e0]:{*bytes, 0x9c*13/4:nptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
