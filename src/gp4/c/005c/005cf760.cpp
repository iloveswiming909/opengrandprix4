#include <gp4/gp4.h>

// FUNCTION: GP4 0x005cf760
int32_t __fastcall FUN_005cf760(uint32_t* self, void* /*edx*/, int32_t arg1, int32_t arg2) {
    self[0] = arg2;
    self[2] = 0;
    self[6] = 0;
    void* a = gp4::cdecl_<0x00446a40, void*>(0x14);
    uint32_t r1 = 0;
    if (a) r1 = gp4::thiscall_<0x005d1da0, uint32_t>(a, arg1);
    self[4] = r1;
    void* b = gp4::cdecl_<0x00446a40, void*>(0x14);
    uint32_t r2 = 0;
    if (b) r2 = gp4::thiscall_<0x005d1da0, uint32_t>(b, arg1);
    self[5] = r2;
    *(uint8_t*)(self + 3) = 0;
    self[1] = (self[0] + 1) * 0x10000 + arg1;
    return (int32_t)(uintptr_t)self;
}
GP4_IMPL(0x005cf760, FUN_005cf760, "thiscall(ptr[0x100]:bytes, i32, i32) -> i32; allocfail=2")
