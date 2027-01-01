#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Matrix4x4 { float M[16]; };
#pragma pack(pop)

// Forwards its 18 stack arguments to one of three methods, chosen by the flag bytes at +0x180 and
// +0x181; returns E_FAIL (0x80004005) when that method returns non-zero, else 0.
// FUNCTION: GP4 0x004f73b0
int __fastcall FUN_004f73b0(uint8_t* self, void* /*edx*/, Matrix4x4 block, uint32_t arg17, uint32_t arg18) {
    if (self[0x180] != 0) {
        if (gp4::thiscall_<0x004f6e80, int>(self, block, arg17, arg18) != 0) return 0x80004005;
    } else if (self[0x181] != 0) {
        if (gp4::thiscall_<0x004f6090, int>(self, block, arg17, arg18) != 0) return 0x80004005;
    } else {
        if (gp4::thiscall_<0x004f6470, int>(self, block, arg17, arg18) != 0) return 0x80004005;
    }
    return 0;
}
GP4_IMPL(0x004f73b0, FUN_004f73b0,
         "thiscall(ptr[0x660]:{0xc4:u32, 0xe8:ptr[0x2060]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8,"
         " 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1778*256/8:u32{=0,1},"
         " 0x1fa8:ptr[0x50]:bytes, 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1f9c*8/1:u8[0..3],"
         " 0x1fa4:u8[0..1], 0x1fac:u8[0..1], 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7],"
         " 0x177d*256/8:u8[0..31], 0x1f7c:u32{=0,0x1234}, 0x1f9c:u8{=0,1,0x80}, 0x1fc0:u32{=0,0x20}, 0x1fd0:u32{=0,"
         "0x1000}, 0x1fd4:u32{=0,1}}, 0xec*32/4:f32[-4..4], 0x188:ptr[0x160]:{0*3/0x74:u32[0..2],"
         "4*3/0x74:i32[0..2],8*3/0x74:u32[0..3],0xc*3/0x74:ptr[0x10]:i32[0..2],"
         "0x10*3/0x74:ptr[0x10]:{0*4/4:ptr[0x30]:f32{=0.0,1.0,-1.0,0.1,3.3,0.7}},"
         "0x1c*3/0x74:ptr[0x10]:{0*4/4:ptr[0x10]:i32{=0,1}},0x20*3/0x74:ptr[0x10]:{0*4/4:ptr[0x10]:f32{=0.3,1.0,"
         "0.7,0.1}},0x24*3/0x74:ptr[0x80]:bytes,0x38*3/0x74:ptr[0xc0]:f32{=0.0,1.0,-1.0,0.3,3.7},"
         "0x40*3/0x74:u32[0..2],0x44*3/0x74:ptr[0x10]:u32[0..3],0x48*3/0x74:ptr[0x30]:f32{=0.0,1.0,-1.0,0.3,3.7},"
         "0x50*3/0x74:ptr[0x10]:{0*4/4:ptr[0x30]:f32{=0.0,1.0,-1.0,0.3,3.7}},"
         "0x58*3/0x74:ptr[0x10]:{0*4/4:ptr[0x10]:f32{=0.0,1.0,0.3,0.7}},"
         "0x5c*3/0x74:ptr[0x10]:{0*4/4:ptr[0x10]:u32[0..1]},0x60*3/0x74:ptr[0x10]:u32[0..3],"
         "0x64*3/0x74:ptr[16]:com=IDirect3DVertexBuffer8,0x68*3/0x74:u32{=0,0x1000}}, 0x1e8:ptr[8]:u32{=0,0x1234},"
         " 0x1ec:ptr[0x100]:f32{=0.0,1.0,-1.0,0.1,3.3,0.7}, 0x198:ptr[0x89fc]:{0xc:u32{=0},"
         " 0x18:ptr[0x40]:{0*16/4:u32{=0xffffffff}}, 0x44:ptr[0x280]:bytes}, 0x214:ptr[8]:bytes,"
         " 0x218:ptr[0x280]:{0x24*4/0xa0:u32{=1,2}, 0x38*4/0xa0:i32[0..10]}, 0x650:ptr[0x80]:{0xd*4/0x20:u8{=0,1},"
         " 0x1c*4/0x20:ptr[8]:{4:ptr[0x140]:{8*3/0x50:i32[0..10], 0xf8:i32{=100}, 0x1c*4/0x50:ptr[8]:{0:u32{=0,"
         "1}}}}}, 0x180:u8{=0,0,1}, 0x181:u8{=0,1}}, f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4],"
         " f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4],"
         " f32[-4..4], f32[-4..4], f32[-4..4], i32{=0,1}, i32{=0,"
         "1}) -> i32; gfields={0x00a539bc:ptr[0x40]:{0x18:ptr[0x10]:u32{=0,1}}, 0x00aa1b54:u8{=0}}")
