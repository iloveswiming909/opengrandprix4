#include <gp4/gp4.h>
#include <gp4/types/Class_005faacc.h>

// Notes a value in the table at +0x74 (and in the one at +0x54 when asked to), then gives the first entry of the table to
// the embedded object.
// FUNCTION: GP4 0x005d91d0
int __fastcall FUN_005d91d0(Class_005faacc* self, void* /*edx*/, int32_t index, int32_t value, uint8_t both)
{
    if (both != 0) self->field_54[index] = value;
    self->field_74[index] = value;
    return gp4::thiscall_<0x005ce020, int>(&self->member_0e0, self->field_74[0]);
}
GP4_IMPL(0x005d91d0, FUN_005d91d0, "thiscall(ptr[0x140]:{0xe0:nptr[16]:com=IDirect3DVertexBuffer8, 0x108:u32{=0,1}}, i32[0..7], i32{=0,1,0x01000000,0x7f000000,0xff000000}, u32{=0,1}) -> i32; comfail=off; globals=layout=d3ddev_00b2e808; model=0x5ce020")
