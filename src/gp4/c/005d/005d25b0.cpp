#include <gp4/gp4.h>

// Loads the object (this) from the menu file stream: the base fields (0x005ce4e0), then a zero-terminated
// string read byte by byte into the buffer at +0x39c, four dwords at +0x3a8, +0x3b8, +0x3bc and +0x3c0,
// and finally the virtual method at vtable slot +0x30.
// FUNCTION: GP4 0x005d25b0
int32_t __fastcall FUN_005d25b0(uint8_t* self, void* /*edx*/, int32_t stream) {
    gp4::thiscall_<0x005ce4e0, void>(self, stream);
    char* p = GP4_FIELD(char*, self, 0x39c) - 1;
    do {
        ++p;
        gp4::cdecl_<0x005c2890, void>(p, 1, 1, stream);  // Stream_ReadBuffer
    } while (*p != '\0');
    gp4::cdecl_<0x005c2890, void>(self + 0x3a8, 4, 1, stream);
    gp4::cdecl_<0x005c2890, void>(self + 0x3b8, 4, 1, stream);
    gp4::cdecl_<0x005c2890, void>(self + 0x3bc, 4, 1, stream);
    gp4::cdecl_<0x005c2890, void>(self + 0x3c0, 4, 1, stream);
    typedef int32_t(__fastcall * Method)(void*, void*);
    return (*reinterpret_cast<Method**>(self))[0x30 / 4](self, nullptr);
}
GP4_IMPL(0x005d25b0, FUN_005d25b0,
         "thiscall(ptr[0x400]:{*bytes, 0:ptr[0x40]:{0x30:u32{=0x005cb680}}, 0x39c:ptr[0x400]:bytes}, i32[0..3]) -> i32; gfields={0x00b2ec24:i32{=0x3e9,0x3ea,0x3f2}, 0x00b4771b*4/1:u8{=0}, 0x00b476b0*4/4:i32{=0x1000}, 0x00b476d0*4/4:i32{=0,4,8}, 0x00b47670*4/4:ptr[0x1000]:u8{=0,0x41,0x42}}")
