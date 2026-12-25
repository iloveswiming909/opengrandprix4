#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0048a880 {
    uint8_t Unknown00[0x30];
    uint32_t Words30[25];
    uint8_t Unknown94[0x4f];
    uint8_t Bytes0e3[26];
    uint8_t Unknown0fd[3];
    uint32_t Words100[26];
};
struct Unknown_shader4 { uint8_t Unknown00[0x60]; uint8_t Flag60; };
#pragma pack(pop)

// Draws with the three staged values in 0x00a4d68c / 0x00a4d690 / 0x00644bac: flags shader 4, runs
// 0x0048a5c0 and 0x00489a10, copies the pending staged tables into the object and clears the flag and
// 0x00a4d68c.
// The spec pins the object bytes at 0x174 + k * 0x2a0 to 1, so 0x00489a10 never reparents a node.
// FUNCTION: GP4 0x0048a880
void __fastcall FUN_0048a880(Unknown_0048a880* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2,
                             uint32_t a3, uint32_t a4, uint32_t a5, float a6, uint32_t a7) {
    GP4_GLOBAL(uint32_t, 0x00a4d68c) = a0;
    GP4_GLOBAL(uint32_t, 0x00a4d690) = a1;
    GP4_GLOBAL(uint32_t, 0x00644bac) = a2;
    gp4::cdecl_<0x0045ee70, Unknown_shader4*>(4)->Flag60 = 1;
    gp4::thiscall_<0x0048a5c0, void>(self, a6, 0);
    gp4::thiscall_<0x00489a10, void>(self, a3, a4, a5, a7);
    if (GP4_GLOBAL(uint8_t, 0x00a4d694) != 0) {
        int i = 0;
        uint32_t* out = self->Words100;
        do {
            out[-0x34] = GP4_ARRAY(uint32_t, 0x00a4d460)[i];
            ++i;
            self->Bytes0e3[i] = GP4_ARRAY(uint8_t, 0x00a4d42b)[i];
            *out = GP4_ARRAY(uint32_t, 0x00a4d3c4)[i];
            ++out;
        } while (i < 0x19);
        GP4_GLOBAL(uint8_t, 0x00a4d694) = 0;
    }
    gp4::cdecl_<0x0045ee70, Unknown_shader4*>(4)->Flag60 = 0;
    GP4_GLOBAL(uint32_t, 0x00a4d68c) = 0;
}
GP4_IMPL(0x0048a880, FUN_0048a880, "thiscall(ptr[0x4b60]:{0x18:ptr[0xe80]:{8:ptr[16]:com=IDirect3DDevice8,0x34*8/4:i32{=0,1,2},0x434*8/1:u8,0x574*8/1:u8{0xff,0xff,0,1,2},0xe74:u8},0xe4*0x1a/1:u8{=0},0xe4:u8{0,1},0x100*25/4:f32[-2..2],0x174*25/0x2a0:u8{=1},0x178*25/0x2a0:ptr[0x100]:{4*1/4:ptr[0x200]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}},0x1b0:i32{=1,2},0x1b4:ptr[0x68]:{8*2/0x34:ptr[0x20]:{0:ptr[0x40]:bytes,4:ptr[0x200]:bytes,8:ptr[0x260]:{0x8c*4/0x94:ptr[0x48]:f32,0x90*4/0x94:u8{=0,1}},0x14:ptr[0x80]:bytes,0x18:ptr[0x230]:bytes},0xc*2/0x34:i32[0..3]},0x1bc:ptr[0x100]:bytes,0x1c0:ptr[0x130]:bytes,0x1c4:ptr[0x40]:{0*6/4:i32{=-1}},0x1ec:u32[0..3],0x1f0:ptr[0x600]:{0x14c*3/0x1cc:u32{=0}},0x1f8:u8{=0,1},0x1fc:i32[0..1]},0x2c*3/4:i32{=-1},0x40*3/4:i32{=-1},0x54*8/4:i32{=-1},0xbc*4/1:u8{4,5}},0x17c*25/0x2a0:i32{=1,2,3,5,0x12,0x14,0x19},0x180*25/0x2a0:i32{=-1,-2,0,1,2},0x184*25/0x2a0:f32[-3..3],0x188*25/0x2a0:f32[-3..3],0x18c*25/0x2a0:f32[-3..3],0x190*25/0x2a0:u8{1,0,0,0},0x2d4*25/0x2a0:u8{0,1,1,1},0x2d5*25/0x2a0:u8{1,0,0,0},0x2d4:u8{0,1},0x2d5:u8{0,0,0,1},0x344:f32{=0.0,0.01},0x348:f32{=1.0,0.99,0.5},0x34c:f32{=0.0,-0.01},0x364:f32[-41000..41000],0x368:f32[-3..3],0x36c:f32[-41000..41000],0x370:f32{=1.0},0x3f4*25/0x2a0:f32[0..2],0x4a04:u8{=0,1,1,1},0x4a30:ptr[0x40]:{0x24:f32,0x28:f32,0x2c:f32,0x30:u32{=0,0x404040,0x7f},0x34:u32{=0,0x00ff8040,0x123456}},0x4a34:u8{=0xff,0},0x4a4c:u8{0,1},0x4b5c:u8{0,1}}, nptr[0x100]:{4:ptr[0xe80]:{8:ptr[16]:com=IDirect3DDevice8,0x34*8/4:i32{=0,1,2},0x434*8/1:u8,0x574*8/1:u8{0xff,0xff,0,1,2},0xe74:u8}}, i32, i32{=0,1,0x19}, ptr[0x100]:f32[-10..10], i32[0..0x1ffffff], ptr[0x100]:f32[-10..10], f32{=-2.0,-0.5,0.0,0.25,1.0,3.0}, i32{=0,1,2}) -> void; gfields={0x00644ba8:i32{=0,0x19},0x006444d0*25/4:u32{=0,1},0x00644374*4/1:u8{=1},0x00a4d684:ptr[0x100]:{4*1/4:ptr[0x200]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}},0x1b0:i32{=1,2},0x1b4:ptr[0x68]:{8*2/0x34:ptr[0x20]:{0:ptr[0x40]:bytes,4:ptr[0x200]:bytes,8:ptr[0x260]:{0x8c*4/0x94:ptr[0x48]:f32,0x90*4/0x94:u8{=0,1}},0x14:ptr[0x80]:bytes,0x18:ptr[0x230]:bytes},0xc*2/0x34:i32[0..3]},0x1bc:ptr[0x100]:bytes,0x1c0:ptr[0x130]:bytes,0x1c4:ptr[0x40]:{0*6/4:i32{=-1}},0x1ec:u32[0..3],0x1f0:ptr[0x600]:{0x14c*3/0x1cc:u32{=0}},0x1f8:u8{=0,1},0x1fc:i32[0..1]},0x2c*3/4:i32{=-1},0x40*3/4:i32{=-1},0x54*8/4:i32{=-1},0xbc*4/1:u8{4,5}},0x00a4d518:u32{=0,1,2},0x00a4d5e8:f32{=-2.0,0.0,0.5,1.0,2.0},0x00a4d694:u8{=0,1},0x00a4d460*25/4:u32,0x00a4d3c8*25/4:u32,0x00a4d42c*25/1:u8,0x00a4fcc8:ptr[0xd90]:f32[-100..100],0x00a4d5ec:ptr[0x200]:{0x1b0:u32{=2},0x1b4:ptr[0x70]:{0x8:ptr[0x20]:{0x14:ptr[0x100]:bytes},0xc:u32[0..3],0x3c:ptr[0x20]:{0x14:ptr[0x100]:bytes},0x40:u32[0..3]}},0x00644280:u32{=0,1},0x00644284:u32{=0,1},0x009fb3f8*32/4:ptr[0x100]:bytes,0x00a4dc28:ptr[0x2148]:{8:ptr[16]:com=IDirect3DDevice8}}")
