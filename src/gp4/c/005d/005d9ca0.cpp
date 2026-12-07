#include <gp4/gp4.h>

// Forwards its single stack argument (a path string) to 0x005d9320 on the same object (ecx passes through untouched).
// FUNCTION: GP4 0x005d9ca0
int32_t __fastcall FUN_005d9ca0(void* self, void* /*edx*/, const char* arg) {
    return gp4::thiscall_<0x005d9320, int32_t>(self, arg);
}
// The argument is the string "None" (0x656e6f4e little endian) so the callee takes its short path.
GP4_IMPL(0x005d9ca0, FUN_005d9ca0, "thiscall(ptr[0x200]:bytes, ptr[8]:{0:u32{=0x656e6f4e}, 4:u32{=0}}) -> i32; gfields={0x009ed5d4:ptr[0x40]:u8{=0x41,0x5c,0x2e,0}}")
