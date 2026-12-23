#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

typedef void(__fastcall* Slot1c_005d6040)(Class_005fa138* self);
typedef float(__fastcall* Slot44_005d6040)(Class_005fa138* self);

static __forceinline void Refresh(Class_005fa138* member) {
    ((Slot1c_005d6040)(*(void***)member)[7])(member);
    ((Slot44_005d6040)(*(void***)member)[17])(member);
}

// Stores the first argument at +0x1f20, then calls virtual slots +0x1c and +0x44 (which returns a value on the
// x87 stack, discarded) on the first three embedded Class_005fa138 members. The second argument is not used.
// FUNCTION: GP4 0x005d6040
void __fastcall FUN_005d6040(Class_005fa958* self, void* /*edx*/, int32_t value, int32_t /*unused*/) {
    GP4_FIELD(int32_t, self, 0x1f20) = value;
    Refresh(&self->member_160[0]);
    Refresh(&self->member_160[1]);
    Refresh(&self->member_160[2]);
}
#define VB_ "nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3]}"
#define M0_ "0x160:u32{=0x005fa138}, 0x254:nptr[16]:com=IDirect3DVertexBuffer8, 0x25c:nptr[0x58]:{0x50:u32{=0}}, 0x188:i32[0..3], 0x1a8:u32{=0,2,10}, 0x1ac:u32{=0,2,10}, 0x1e4:f32{=0,10.5,-3.0,100.0}, 0x1e8:f32{=0,7.25,50.0}, 0x1ec:f32{=1.0,20.0}, 0x1f0:f32{=1.0,30.0}, 0x1fa:u8{=0,1}, 0x200:u32{=0}, 0x204:u32{=0}, 0x228:u32{=0}, 0x298:u32[0..3], 0x2a0:u32{=0,0x10000,1}, 0x2b0:" VB_ ", 0x2b4:" VB_ ", 0x2bc:u8{=0,1}, 0x2c4:f32, 0x2d0:u32{=0}, 0x2d8:i32[0..3], 0x2e4:f32{=1.0,0.5}, 0x2ec:i32{=1}, 0x2f0:i32[0..3], 0x2f4:i32[0..3], 0x31c:f32, 0x72c:nptr[0x5d0]:bytes, 0x734:u32{=0,1}"
#define M1_ "0x740:u32{=0x005fa138}, 0x834:nptr[16]:com=IDirect3DVertexBuffer8, 0x83c:nptr[0x58]:{0x50:u32{=0}}, 0x768:i32[0..3], 0x788:u32{=0,2,10}, 0x78c:u32{=0,2,10}, 0x7c4:f32{=0,10.5,-3.0,100.0}, 0x7c8:f32{=0,7.25,50.0}, 0x7cc:f32{=1.0,20.0}, 0x7d0:f32{=1.0,30.0}, 0x7da:u8{=0,1}, 0x7e0:u32{=0}, 0x7e4:u32{=0}, 0x808:u32{=0}, 0x878:u32[0..3], 0x880:u32{=0,0x10000,1}, 0x890:" VB_ ", 0x894:" VB_ ", 0x89c:u8{=0,1}, 0x8a4:f32, 0x8b0:u32{=0}, 0x8b8:i32[0..3], 0x8c4:f32{=1.0,0.5}, 0x8cc:i32{=1}, 0x8d0:i32[0..3], 0x8d4:i32[0..3], 0x8fc:f32, 0xd0c:nptr[0x5d0]:bytes, 0xd14:u32{=0,1}"
#define M2_ "0xd20:u32{=0x005fa138}, 0xe14:nptr[16]:com=IDirect3DVertexBuffer8, 0xe1c:nptr[0x58]:{0x50:u32{=0}}, 0xd48:i32[0..3], 0xd68:u32{=0,2,10}, 0xd6c:u32{=0,2,10}, 0xda4:f32{=0,10.5,-3.0,100.0}, 0xda8:f32{=0,7.25,50.0}, 0xdac:f32{=1.0,20.0}, 0xdb0:f32{=1.0,30.0}, 0xdba:u8{=0,1}, 0xdc0:u32{=0}, 0xdc4:u32{=0}, 0xde8:u32{=0}, 0xe58:u32[0..3], 0xe60:u32{=0,0x10000,1}, 0xe70:" VB_ ", 0xe74:" VB_ ", 0xe7c:u8{=0,1}, 0xe84:f32, 0xe90:u32{=0}, 0xe98:i32[0..3], 0xea4:f32{=1.0,0.5}, 0xeac:i32{=1}, 0xeb0:i32[0..3], 0xeb4:i32[0..3], 0xedc:f32, 0x12ec:nptr[0x5d0]:bytes, 0x12f4:u32{=0,1}"
#define FONT_ "ptr[0x21520]:{0x21480:f32{=1.0,2.0}, 0x21490:u8{=0x46}, 0x21491:u8{=0x6f}, 0x21492:u8{=0x6e}, 0x21493:u8{=0x74}, 0x21494:u8{=0x73}, 0x21495:u8{=0x5c}, 0x21496:u8{=0x30}, 0x21497:u8{=0x2e}, 0x21498:u8{=0x67}, 0x21499:u8{=0x70}, 0x2149a:u8{=0x66}, 0x2149b:u8{=0}, 0x21510:u32[0..9], 0x21514:u32{=0}}"
#define NAME_ "ptr[0x90]:{0x80:ptr[16]:u8{=0}, 0x84:ptr[8]:{0:i32{=0}, 4:u32{=0}}, 0x88:u32{=0}}"
#define TEXT_ "ptr[0x10c]:{0:u32{=1}, 4:ptr[16]:u8{=0}, 0x108:u32{=0}}"
GP4_IMPL(0x005d6040, FUN_005d6040, "thiscall(ptr[0x1f30]:{*bytes, " M0_ ", " M1_ ", " M2_ "}, i32, i32) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b3d52c*4/4:nptr[0x5d0]:bytes, 0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36ab8:" TEXT_ ", 0x00b36abc:u32{=0}, 0x00b2ec28:" FONT_ ", 0x00b2ec2c:u32{=0}, 0x00b2ec30:" NAME_ ", 0x00b2ec34:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5b8:i32{=480,600}}")
