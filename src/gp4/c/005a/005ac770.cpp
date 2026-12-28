#include <gp4/gp4.h>

typedef int32_t (__thiscall* Unknown_005ac770_Method)(void*, uint32_t, uint32_t*, uint32_t**);

// The third virtual argument points to the wrapper's second argument slot.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005ac770
uint64_t __fastcall FUN_005ac770(void* self, uint32_t edx, uint32_t index, uint32_t* out)  {
    typedef uint64_t(__fastcall* Method)(void*, uint32_t, uint32_t, uint32_t*, uint32_t**);
    return (*static_cast<Method**>(self))[2](self, index, index, out, &out);
}
GP4_IMPL(0x005ac770, FUN_005ac770, "thiscall(ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16, 6:u16[0..8], 8:ptr[0x40]:bytes, 0xc:ptr[0x20]:bytes}, u32{=0,1,2,3,4,5,6,7,8,9,0x10001,0xffff0008}, ptr[8]:bytes) -> i32")
