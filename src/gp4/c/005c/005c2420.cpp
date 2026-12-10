#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c2420 {
    uint8_t Unknown00[4];
    uint32_t Arg6_04;
    uint32_t Arg7_08;
    uint32_t Arg1_0c;
    uint32_t Arg2_10;
    uint32_t Arg3_14;
    uint32_t Arg4_18;
    uint8_t Inner1c[0x40];
};
#pragma pack(pop)

// Forwards the object's fields to FUN_005cd2c0 on the embedded sub-object at +0x1c (stdcall arguments:
// 0, +0xc, +0x10, +0x14, +0x18, -1, +4, +8, 1, 1).
// FUNCTION: GP4 0x005c2420
int __fastcall FUN_005c2420(Unknown_005c2420* self, void* /*edx*/) {
    return gp4::thiscall_<0x005cd2c0, int>(&self->Inner1c, 0, self->Arg1_0c, self->Arg2_10, self->Arg3_14,
                                           self->Arg4_18, -1, self->Arg6_04, self->Arg7_08, 1, 1);
}
GP4_IMPL(0x005c2420, FUN_005c2420, "thiscall(ptr[0x100]:{4:u32{=0}, 8:i32[0..3], 0xc:i32[0..3], 0x10:i32[0..3], 0x14:i32[0..3], 0x18:i32[0..3], 0x1c:nptr[16]:com=IDirect3DVertexBuffer8}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")
