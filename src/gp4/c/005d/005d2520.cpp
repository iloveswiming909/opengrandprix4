#include <gp4/gp4.h>
#include <gp4/types/Class_005fa754.h>

// Slot 5 of Class_005fa754: runs the base writer 0x005ce320, then writes the string at +0x39c (each character,
// then the terminator) and four dword fields to the stream through 0x005c2910. Returns the last write's result.
// FUNCTION: GP4 0x005d2520
int __fastcall FUN_005d2520(Class_005fa754* self, void* /*edx*/, int stream) {
    gp4::thiscall_<0x005ce320, int>(self, stream);
    char* p = GP4_FIELD(char*, self, 0x39c);
    while (*p != 0) {
        gp4::cdecl_<0x005c2910, int>(p, 1, 1, stream);
        ++p;
    }
    gp4::cdecl_<0x005c2910, int>(p, 1, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x3a8), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x3b8), 4, 1, stream);
    gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x3bc), 4, 1, stream);
    return gp4::cdecl_<0x005c2910, int>(&GP4_FIELD(uint32_t, self, 0x3c0), 4, 1, stream);
}
GP4_IMPL(0x005d2520, FUN_005d2520, "thiscall(ptr[0x3c8]:{*bytes, 0x9c*13/4:nptr[0x100]:{*bytes, 0x10:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:nptr[0x100]:{*bytes, 0:u32[0..12], 0xe8:u32{=0}}}}, 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}, 0x39c:ptr[0x10]:{0:u8{=0,65,66}, 1:u8{=0,67}, 2:u8{=0,68}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
