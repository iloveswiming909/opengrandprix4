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
    do {
        result = gp4::cdecl_<0x005c2910, int32_t>((int32_t)p, 1, 1, handle);
    } while (*p != 0);
    return (int32_t)(((uint32_t)result & 0xffffff00u) | *p);
}
GP4_IMPL(0x005d42c0, FUN_005d42c0, "thiscall(ptr[0x300]:{0x2bc:ptr[0x20]:u8{=0}}, i32[0..7]) -> i32; gfields={0x00b476f8*8/4:ptr[0x60]:{0:ptr[0x40]:bytes, 4:i32{=0,2,8}, 8:ptr[0x40]:bytes, 0xc:u32{=0x1,0x9}, 0x10:i32{=0,1,2}, 0x18:i32{=0x1000}, 0x20:nptr[0x20]:bytes}}; emu=skip:win32 EnterCriticalSection+LeaveCriticalSection")
