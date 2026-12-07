#include <gp4/gp4.h>

// Forwards its single stack argument to 0x005c1b10 on the object stored at +0x11c and returns its result.
// FUNCTION: GP4 0x005d8d60
int32_t __fastcall FUN_005d8d60(uint8_t* self, void* /*edx*/, int32_t arg) {
    return gp4::thiscall_<0x005c1b10, int32_t>(GP4_FIELD(void*, self, 0x11c), arg);
}
GP4_IMPL(0x005d8d60, FUN_005d8d60, "thiscall(ptr[0x200]:{0x11c:ptr[0x100]:{0x1c:u32{=0}}}, i32) -> i32")
