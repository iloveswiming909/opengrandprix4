#include <gp4/gp4.h>
#include <gp4/types/Class_005faa50.h>


// Copies the dword pair +0x108/+0x10c to +0x110/+0x114 and then tail-jumps to 0x005cecc0 (which copies
// the eight dwords +0x54..+0x73 to +0x74..+0x93).
// FUNCTION: GP4 0x005d8500
void __fastcall FUN_005d8500(Class_005faa50* self, void* /*edx*/)
{
    self->field_110 = self->field_108;
    self->field_114 = self->field_10c;
    gp4::thiscall_<0x005cecc0, void>(self);
}
GP4_IMPL(0x005d8500, FUN_005d8500, "thiscall(ptr[0x120]:bytes) -> void")
