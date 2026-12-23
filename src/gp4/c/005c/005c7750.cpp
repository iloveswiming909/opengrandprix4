#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa228.h>

static int32_t Ftol_005c7750(gp4::x87::Ext v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Once only (flag +0x380): sends four scaled values to 0x005c5eb0 (channels 0/0, 0/1, 1/0, 1/1),
// records +0x28 in 0x00b4764c and clears the bytes +0x381 and +0x382. Always returns 1.
// FUNCTION: GP4 0x005c7750
uint8_t __fastcall FUN_005c7750(Class_005fa228* self) {
    using namespace gp4::x87;
    if (!self->field_380) {
        const float scale = GP4_FIELD(float, self, 0xfc);
        (void)scale;
        gp4::thiscall_<0x005c5eb0, int>(self, 0, 0, Ftol_005c7750(
            ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)) * ext_f32(GP4_FIELD(float, self, 0xfc))));
        gp4::thiscall_<0x005c5eb0, int>(self, 0, 1, Ftol_005c7750(
            ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)) * ext_f32(GP4_FIELD(float, self, 0xfc))));
        if (GP4_FIELD(uint8_t, self, 0x383)) {
            gp4::thiscall_<0x005c5eb0, int>(self, 1, 0, Ftol_005c7750(
                ext_f32(self->field_90) * ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc))));
            gp4::thiscall_<0x005c5eb0, int>(self, 1, 1, 0);
        } else {
            gp4::thiscall_<0x005c5eb0, int>(self, 1, 0, Ftol_005c7750(
                (ext_f32(self->field_90) - ext_f32(GP4_FIELD(float, self, 0x100))) *
                ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc))));
            gp4::thiscall_<0x005c5eb0, int>(self, 1, 1, Ftol_005c7750(
                (ext_f32(self->field_90) - ext_f32(GP4_FIELD(float, self, 0x100))) *
                ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc))));
        }
        const int32_t v = self->field_28;
        self->field_380 = 1;
        GP4_GLOBAL(int32_t, 0x00b4764c) = v;
        GP4_FIELD(uint8_t, self, 0x381) = 0;
        GP4_FIELD(uint8_t, self, 0x382) = 0;
    }
    return 1;
}
GP4_IMPL(0x005c7750, FUN_005c7750,
    "thiscall(ptr[0x400]:{0x28:i32,0x178:u32{=0},0x17c:u32{=1},0x190:ptr[16]:com=IDirect3DDevice8,0x1c8:ptr[16]:com=IDirect3DVertexBuffer8,0x1f4:ptr[16]:com=IDirect3DVertexBuffer8,0x220:ptr[16]:com=IDirect3DVertexBuffer8,0x24c:ptr[16]:com=IDirect3DVertexBuffer8,0x90:f32{=1.0,0.5,100.25,-3.5},0xfc:f32{=1.0,0.75,-2.5},0x100:f32{=0.25,7.5,-1.0},0x380:u8{=0,0,0,1},0x383:u8{=0,1}}) -> u8; gfields={0x009ed5b8:i32[-1000..1000], 0x009ed5bc:i32[-1000..1000], 0x00b4764c:i32, 0x00b2e7c0:ptr[0x100]:{8:u32{=64,128},12:u32{=32,256},20:ptr[0x40]:f32{=0.0,0.25,0.5,1.0}}}; globals=layout=d3ddev_00b2e808; comfail=off")
