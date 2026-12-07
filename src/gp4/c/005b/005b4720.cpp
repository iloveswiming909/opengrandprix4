#include <gp4/gp4.h>

// When the object pointer at 0x00b2dd0c is set, forwards both arguments to 0x005b5ba0 (stdcall on that
// object: ecx is the pointer, the callee adds 0x18 itself).
// FUNCTION: GP4 0x005b4720
void __cdecl FUN_005b4720(int32_t first, int32_t second) {
    void* object = GP4_GLOBAL(void*, 0x00b2dd0c);
    if (object != nullptr) {
        gp4::thiscall_<0x005b5ba0, int32_t>(object, first, second);
    }
}
GP4_IMPL(0x005b4720, FUN_005b4720, "cdecl(i32, i32) -> void; gfields={0x00b2dd0c:nptr[0x700]:{0x40:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:u32{=0}}}}}}")
