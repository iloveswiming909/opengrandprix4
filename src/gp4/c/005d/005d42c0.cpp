#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d42c0 { uint8_t Unknown00[0x2bc]; const uint8_t* Cursor2bc; };
#pragma pack(pop)

// Runs 0x005ce320(handle) on the object, then calls 0x005c2910(p, 1, 1, handle) on the pointer at +0x2bc until the
// byte it points to is zero. Returns the callee's eax with its low byte replaced by that byte.
// FUNCTION: GP4 0x005d42c0
int32_t __fastcall FUN_005d42c0(Unknown_005d42c0* self, void* /*edx*/, int32_t handle) {
    gp4::thiscall_<0x005ce320, void>(self, handle);
    const uint8_t* p = self->Cursor2bc;
    int32_t result;
    uint8_t ch;
    do {
        result = gp4::cdecl_<0x005c2910, int32_t>((int32_t)p, 1, 1, handle);
        ch = *p++;
        result = (int32_t)(((uint32_t)result & 0xffffff00u) | ch);
    } while (ch != 0);
    return result;
}
GP4_IMPL(0x005d42c0, FUN_005d42c0, "thiscall(ptr[0x300]:{0x2bc:ptr[0x20]:{0:u8[1..255],1:u8{=0}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
