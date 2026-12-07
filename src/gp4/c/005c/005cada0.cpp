#include <gp4/gp4.h>

// Copies the NUL-terminated string at 0x009ed8d0 (terminator included) to the buffer argument; returns the
// number of bytes copied (the original leaves it in eax).
// FUNCTION: GP4 0x005cada0
int32_t __fastcall FUN_005cada0(void* /*self*/, void* /*edx*/, char* dest) {
    const char* source = GP4_ARRAY(const char, 0x009ed8d0);
    int32_t length = 0;
    while (source[length] != 0) {
        length++;
    }
    length++;
    for (int32_t i = 0; i < length; i++) {
        dest[i] = source[i];
    }
    return length;
}
GP4_IMPL(0x005cada0, FUN_005cada0, "thiscall(ptr[0x10]:bytes, ptr[0x80]:bytes) -> i32; gfields={0x009ed8d0*32/1:u8{=0x41,0x42,0x43,0}}")
