#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c0330 {
    uint8_t Unknown00[0x40];
    uint8_t Member40[8];
    float Value48;
    uint8_t Flag4c;
};
#pragma pack(pop)

// Resets via 0x005cd2c0 (white, scale 1.0), then stores the 0x005c0260 result at +0x48 and the flag at +0x4c.
// FUNCTION: GP4 0x005c0330
void __fastcall FUN_005c0330(Unknown_005c0330* self, void* /*edx*/, int flag) {
    gp4::thiscall_<0x005cd2c0, int>(self, 0, 0, 0, 0x3f800000, 0x3f800000, 0xff000000, 0, 0, 0, 0);
    double v = gp4::cdecl_<0x005c0260, double>();
    self->Value48 = static_cast<float>(v);
    self->Flag4c = static_cast<uint8_t>(flag);
}
GP4_IMPL(0x005c0330, FUN_005c0330, "thiscall(ptr[0x100]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x38:ptr[16]:com=IDirect3DVertexBuffer8, 0x44:u32{=1,2}}, i32{=0,1}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
