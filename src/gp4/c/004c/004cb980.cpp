#include <gp4/gp4.h>
#include <gp4/types/Class_005f0db8.h>

// Destructor body: stores the class's two vtables, then runs the base destructor 0x004d4990.
// FUNCTION: GP4 0x004cb980
int __fastcall FUN_004cb980(Class_005f0db8* self, void* /*edx*/) {
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f0db8);
    self->vtable_00c = GP4_ARRAY(const uint32_t, 0x005f0db0);
    return gp4::thiscall_<0x004d4990, int>(self);
}
GP4_IMPL(0x004cb980, FUN_004cb980, "thiscall(ptr[0x80]:{0x54:u32{=0}, 0x5c:u32{=0}, 0x60:ptr[0x40]:bytes}) -> i32")
