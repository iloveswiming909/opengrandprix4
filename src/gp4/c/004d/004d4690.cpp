#include <gp4/gp4.h>

// Builds a path in a 200-byte buffer with ReplaceWildCards("%s%s", DAT_006604a8, name), then, by kind, calls
// 0x0046b1a0 on it with the string at 0x0063ea60 (kind 0) or 0x0063f5ac (kind 1); any other kind returns 0.
// FUNCTION: GP4 0x004d4690
int __cdecl SamplePath_Resolve(const char* name, char kind) {
    char path[200];
    gp4::cdecl_<0x005ae990, void>();
    gp4::cdecl_<0x005db088, int>(path, GP4_ARRAY(const char, 0x006604ac), GP4_GLOBAL(const char*, 0x006604a8), name);
    if (kind == 0) {
        return gp4::stdcall_<0x0046b1a0, int>(path, GP4_ARRAY(const char, 0x0063ea60));
    }
    if (kind == 1) {
        return gp4::stdcall_<0x0046b1a0, int>(path, GP4_ARRAY(const char, 0x0063f5ac));
    }
    return 0;
}
GP4_IMPL(0x004d4690, SamplePath_Resolve, "cdecl(ptr[0x40]:{0:u8[0x61..0x7a], 1:u8[0x61..0x7a], 2:u8[0x61..0x7a]}, i32[0..2]) -> i32")
