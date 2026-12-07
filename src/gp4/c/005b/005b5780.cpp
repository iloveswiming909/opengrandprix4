#include <gp4/gp4.h>

// Forwards its two stack arguments to 0x005bcae0 on the same object (ecx is passed through untouched) and
// returns its eax (the node the callee appends to the list at +0x28).
// FUNCTION: GP4 0x005b5780
int32_t __fastcall FUN_005b5780(void* self, void* /*edx*/, int32_t first, int32_t second) {
    return gp4::thiscall_<0x005bcae0, int32_t>(self, first, second);
}
GP4_IMPL(0x005b5780, FUN_005b5780, "thiscall(ptr[0x40]:{0x28:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:u32{=0}}}}}, i32, i32) -> i32")
