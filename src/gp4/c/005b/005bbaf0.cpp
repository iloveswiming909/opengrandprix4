#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005bbaf0 { int32_t Field00; int32_t Field04; };
#pragma pack(pop)

// Builds "<dir>MenuData.sav" and opens it into memory; the flag selects the mode string.
// FUNCTION: GP4 0x005bbaf0
bool __fastcall FUN_005bbaf0(Unknown_005bbaf0* self, void* /*edx*/, char flag) {
    char path[256];
    strcpy(path, GP4_GLOBAL(const char*, 0x009ed5d8));
    strcat(path, GP4_ARRAY(const char, 0x009ed71c));
    int result = gp4::cdecl_<0x005c27a0, int>(path, flag ? GP4_ARRAY(const char, 0x0063f5ac)
                                                          : GP4_ARRAY(const char, 0x0063ea60));
    self->Field04 = result;
    return result != 0;
}
GP4_IMPL(0x005bbaf0, FUN_005bbaf0, "thiscall(ptr[0x100]:bytes, i32) -> i32; gfields={0x009ed5d8:ptr[0x40]:{0*8/1:u8{0x41,0x5c,0x2e}}, 0x0063ea60:u8{=0x77}, 0x0063f5ac:u8{=0x77}}")
