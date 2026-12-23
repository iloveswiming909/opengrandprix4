#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa7d4.h>

// Moves the gadget to (x, y): optionally records it at +0x6c/+0x70, stores it at +0x8c/+0x90, repositions the
// members at +0x124, +0xe4 and +0x164 (0x005cd420, 0x005cd400) and runs GadgetText_UpdateLabel (0x005d2af0).
// FUNCTION: GP4 0x005d3210
void __fastcall FUN_005d3210(Class_005fa7d4* self, void* /*edx*/, float x, float y, uint8_t save) {
    using namespace gp4::x87;
    if (save != 0) {
        self->field_54[6] = *reinterpret_cast<uint32_t*>(&x);  // +0x6c: x bits
        self->field_54[7] = *reinterpret_cast<uint32_t*>(&y);  // +0x70: y bits
    }
    self->field_8c = x;
    self->field_90 = y;
    gp4::thiscall_<0x005cd420, void>(&self->member_124,
                                     narrow_f32(ext_f32(x) - ext_f32(GP4_FIELD(float, self, 0x7b0))), y, 1, 1);
    gp4::thiscall_<0x005cd420, void>(&self->member_0e4, GP4_FIELD(float, self, 0x7b0), self->field_90, 1, 1);
    gp4::thiscall_<0x005cd400, int32_t>(
        &self->member_0e4,
        narrow_f32(ext_f32(self->field_8c) - ext_f32(GP4_FIELD(float, self, 0x7b0)) + ext_f32(self->field_84)),
        self->field_88);
    gp4::thiscall_<0x005cd400, int32_t>(&self->member_164, self->field_84,
                                        narrow_f32(ext_f32(self->field_90) + ext_f32(self->field_88)));
    gp4::thiscall_<0x005cd420, void>(&self->member_164, self->field_8c, GP4_FIELD(float, self, 0x790), 1, 1);
    gp4::thiscall_<0x005d2af0, void>(self);
}
GP4_IMPL(0x005d3210, FUN_005d3210, "thiscall(ptr[0x820]:{*bytes, 0x28:i32[0..3], 0x6c:f32, 0x70:f32, 0x74:u32{=0,1}, 0x78:u32{=0,1,7}, 0x7c:i32{=0,1,3}, 0x84:f32{=0,10.5,-3.0,100.0}, 0x88:f32{=0,7.25,50.0}, 0x8c:f32{=1.0,20.0}, 0x90:f32{=1.0,30.0}, 0xe4:nptr[16]:com=IDirect3DVertexBuffer8, 0xf4:i32{=0,1}, 0xf8:i32{=0}, 0x104:f32{=0.5,2.0}, 0x108:f32{=0.5,2.0}, 0x100:nptr[0x10]:f32, 0x10c:i32{=0}, 0x124:nptr[16]:com=IDirect3DVertexBuffer8, 0x134:i32{=0,1}, 0x138:i32{=0}, 0x140:nptr[0x10]:f32, 0x144:f32{=0.5,2.0}, 0x148:f32{=0.5,2.0}, 0x14c:i32{=0},0x164*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x178:u32{=0}, 0x180:nptr[0x40]:bytes, 0x1a8:u32{=0x005fa138}, 0x29c:u32{=0}, 0x2a4:u32{=0}, 0x2e0:u32[0..3], 0x2e8:u32{=0,1,2,0x10000,0x10001}, 0x2f8:nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3], 0x1c:u32{=0}}, 0x2fc:nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3], 0x1c:u32{=0}}, 0x304:u8{=0,1}, 0x318:nptr[0x40]:{0x20:nptr[0x40]:{0x20:u32{=0}}}, 0x340:u8{=0,1}, 0x770:u32{=0}, 0x774:u32{=0}, 0x77c:u32{=0}, 0x78c:i32{=-1,0,0x7fffffff}, 0x790:f32{=1.0,20.0,-5.0}, 0x798:nptr[0xbf4]+4:{0:u32{=2}, 4:u32{=0x005fa138}, 0xd4:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x13c:u32{=0}, 0x15c:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x604:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0xbe4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x11c4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x17a4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, 0x160:u8{=0}, 0x174:u32{=0}, 0x178:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:u32{=0}}}, 0x5d0:u32{=0}, 0x5e8:u32{=0x005fa138}, 0x6b8:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x720:u32{=0}, 0x740:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x604:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0xbe4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x11c4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x17a4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, 0x744:u8{=0}, 0x758:u32{=0}, 0x75c:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:u32{=0}}}, 0xbb4:u32{=0}}, 0x7a0:i32{=0,2}, 0x7a4:f32{=0,1.0,4.0}, 0x7a8:u8{=0,1}, 0x7a9:u8{=0,1}, 0x7b0:f32{=0,2.0,5.0}, 0x7b8:f32{=0,1.0,4.0}, 0x7bc:f32{=0,0.5,8.0}, 0x7c0:f32{=0.25,1.0,4.0}, 0x7c4:i32{=0,1,2,3}, 0x7cc:f32{=0,-40.0,4.0,20.0}, 0x7f0:i32{=0}, 0x7f8:i32{=0,1,2}, 0x18c:u32{=0}, 0x814:i32{=1,2}, 0x818:u8{=0,1}}, f32{=-3.0,1.0,20.0,100.5}, f32{=-2.0,4.0,30.0}, u32{=0,1,0x100,0x101}) -> void; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b471c4:ptr[0x20]:{0x10*4/4:nptr[0x40]:{0x18:u32{=0,1}, 0x1c:i32{=0}, 0x20:i32{=-1,0,1,2}, 0x24:i32{=-1,0,3}, 0x28:ptr[0x40]:{0*4/4:u32{=0}}}}, 0x009ed5b8:i32{=480,600}, 0x00b2e5b4:u32{=0}, 0x00b2e7c0:ptr[0x1700]+0x80:bytes, 0x009ed5bc:i32{=480,600}}")
