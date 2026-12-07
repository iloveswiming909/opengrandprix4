#include <gp4/gp4.h>

// Runs 0x005c1bb0 on the object stored at +0x11c, then returns with al = 1 (upper bits of eax are the callee's).
// FUNCTION: GP4 0x005d8d90
int32_t __fastcall FUN_005d8d90(uint8_t* self, void* /*edx*/) {
    uint32_t r = gp4::thiscall_<0x005c1bb0, uint32_t>(GP4_FIELD(void*, self, 0x11c));
    return static_cast<int32_t>((r & 0xffffff00u) | 1u);
}
GP4_IMPL(0x005d8d90, FUN_005d8d90, "thiscall(ptr[0x200]:{0x11c:ptr[0x100]:{0x1c:u32{=0}}}) -> i32; gfields={0x00b47654:u32{=0}}")
