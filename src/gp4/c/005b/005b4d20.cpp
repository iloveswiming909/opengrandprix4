#include <gp4/gp4.h>

// When the object pointer at 0x00b2dd0c is set, tail-jumps to 0x005b7920 on it; returns 0 otherwise.
// FUNCTION: GP4 0x005b4d20
int32_t __cdecl FUN_005b4d20() {
    void* object = GP4_GLOBAL(void*, 0x00b2dd0c);
    if (object == nullptr) {
        return 0;
    }
    return gp4::thiscall_<0x005b7920, int32_t>(object);
}
GP4_IMPL(0x005b4d20, FUN_005b4d20, "cdecl() -> i32; gfields={0x00b2dd0c:nptr[0x700]:bytes}")
