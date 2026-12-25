#include <gp4/gp4.h>

// Forwards its object and argument to 0x004c50e0.
// FUNCTION: GP4 0x004bd030
int __fastcall FUN_004bd030(void* self, void* /*edx*/, int value)
{
    return gp4::thiscall_<0x004c50e0, int>(self, value);
}
GP4_IMPL(0x004bd030, FUN_004bd030, "thiscall(ptr[0x100]:{*bytes, 0x5c:u32{=0}}, i32) -> i32")
