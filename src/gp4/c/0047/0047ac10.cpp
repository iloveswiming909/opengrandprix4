#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Mesh_0047ac10 {
    uint8_t Pad00[0x2a0];
};
struct FontMgr_0047ac10 {
    uint8_t* Slots[3];
};
struct LcdEntry_0047ac10 {
    uint8_t Pad00[0x100];
};
struct Self_0047ac10 {
    Mesh_0047ac10* Mesh00;
    uint8_t Pad04[4];
    FontMgr_0047ac10* Fonts08;
    uint8_t Pad0c[0x19c - 0xc];
    LcdEntry_0047ac10* Slots19c[40];
};
#pragma pack(pop)

// Refreshes the "LCD" mesh object, resets the font slot state (centered/color
// cleared), runs the flagged LCD element entries, clears the on-screen flags
// at 0x00865fd4, then ends the font scene with the object's record matrix.
// FUNCTION: GP4 0x0047ac10
void __fastcall FUN_0047ac10(Self_0047ac10* self, void* /*edx*/) {
    uint32_t index = gp4::thiscall_<0x00457200, uint32_t>(self->Mesh00,
                                                          &GP4_ARRAY(const char, 0x006418bc)[0]);
    gp4::thiscall_<0x00457e70, void>(self->Mesh00, static_cast<int32_t>(index), 0);
    gp4::thiscall_<0x00477980, void>(self->Fonts08, static_cast<uint32_t>(0),
                                     static_cast<uint32_t>(0x4099999a), static_cast<uint32_t>(0));
    gp4::thiscall_<0x004779a0, void>(self->Fonts08, 0, 0);
    gp4::thiscall_<0x004778a0, void>(self->Fonts08, 0, 0);
    gp4::thiscall_<0x00477b60, void>(self->Fonts08);
    for (uint32_t i = 0; i < 40; i++) {
        if (self->Slots19c[i] != 0) {
            gp4::thiscall_<0x0047f2f0, void>(self->Slots19c[i]);
            gp4::thiscall_<0x0047ed90, void>(self->Slots19c[i]);
        }
    }
    uint32_t* flags = GP4_ARRAY(uint32_t, 0x00865fd4);
    for (uint32_t i = 0; i < 12; i++) {
        flags[i] = 0;
    }
    uint8_t* record = gp4::thiscall_<0x00457f10, uint8_t*>(self->Mesh00,
                                                           static_cast<int32_t>(index));
    gp4::thiscall_<0x00477b80, void>(self->Fonts08, static_cast<int32_t>(reinterpret_cast<uintptr_t>(record)));
}
GP4_IMPL(0x0047ac10, FUN_0047ac10, "thiscall(ptr[0x240]:{0:ptr[0x2a0]:{0x1b0:u32{=1,2,3,4},0x1b4:u32{=0},0x1c0:ptr[0x340]:bytes,0x1c4:ptr[0x40]:{0*4/12:i32{=-1,-1,0,3}},0x1d0:ptr[0x440]:{0:u8{=0x4c},1:u8{=0x43},2:u8{=0x44},3:u8{=0}},0x1f8:u8{=0,0,1},0x1fc:i32[0..4],0x294:u8{=0,1,1}},8:ptr[0xc]:{0:ptr[0xb30]:{*bytes,0:nptr[16]:bytes,4:nptr[16]:bytes,8:nptr[16]:bytes,0xc:nptr[16]:bytes,0x468:i32{=-1},0x470:ptr[16]:com=IDirect3DVertexBuffer8,0x474:ptr[0x2060]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x34*256/4:u32{=0,1},0x8c:i32{=0,1,2,3},0x434*256/1:u8{0,1,2,0xff},0x44a:u8{=0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*8/1:u8{0xff,0,1,2},0x58a:u8{=0xff,0xff,3},0x674*256/8:u32{=0,1},0xe74:u8[0..3],0xe78*256/4:u32{=0,1,2},0x1278*256/1:i8[-2..2],0x1378*256/4:u32{=0xffffffff,0,1,2},0x1778*256/8:u32{=0,1},0x1f78:u8[0..3],0x1f7c:u32{=0,1},0x1f80:u32{=0,1},0x1f9c:u8{0x80,0x80,1},0x1f9d:u8{=0,1,0x80},0x1fa8:u32{0xa4a218,0x1234,0},0x1fac:u8{=1,0x81},0x1fb0:u32{=0},0x1fc0:u32{=0x24,0}}},4:ptr[0xb30]:{*bytes,0:nptr[16]:bytes,4:nptr[16]:bytes,8:nptr[16]:bytes,0xc:nptr[16]:bytes,0x468:i32{=-1},0x470:ptr[16]:com=IDirect3DVertexBuffer8,0x474:ptr[0x2060]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x34*256/4:u32{=0,1},0x8c:i32{=0,1,2,3},0x434*256/1:u8{0,1,2,0xff},0x44a:u8{=0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*8/1:u8{0xff,0,1,2},0x58a:u8{=0xff,0xff,3},0x674*256/8:u32{=0,1},0xe74:u8[0..3],0xe78*256/4:u32{=0,1,2},0x1278*256/1:i8[-2..2],0x1378*256/4:u32{=0xffffffff,0,1,2},0x1778*256/8:u32{=0,1},0x1f78:u8[0..3],0x1f7c:u32{=0,1},0x1f80:u32{=0,1},0x1f9c:u8{0x80,0x80,1},0x1f9d:u8{=0,1,0x80},0x1fa8:u32{0xa4a218,0x1234,0},0x1fac:u8{=1,0x81},0x1fb0:u32{=0},0x1fc0:u32{=0x24,0}}},8:ptr[0xb30]:{*bytes,0:nptr[16]:bytes,4:nptr[16]:bytes,8:nptr[16]:bytes,0xc:nptr[16]:bytes,0x468:i32{=-1},0x470:ptr[16]:com=IDirect3DVertexBuffer8,0x474:ptr[0x2060]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x34*256/4:u32{=0,1},0x8c:i32{=0,1,2,3},0x434*256/1:u8{0,1,2,0xff},0x44a:u8{=0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*8/1:u8{0xff,0,1,2},0x58a:u8{=0xff,0xff,3},0x674*256/8:u32{=0,1},0xe74:u8[0..3],0xe78*256/4:u32{=0,1,2},0x1278*256/1:i8[-2..2],0x1378*256/4:u32{=0xffffffff,0,1,2},0x1778*256/8:u32{=0,1},0x1f78:u8[0..3],0x1f7c:u32{=0,1},0x1f80:u32{=0,1},0x1f9c:u8{0x80,0x80,1},0x1f9d:u8{=0,1,0x80},0x1fa8:u32{0xa4a218,0x1234,0},0x1fac:u8{=1,0x81},0x1fb0:u32{=0},0x1fc0:u32{=0x24,0}}}},0x19c*40/4:nptr[0x100]:{0x8:u8{=0,1},0xc*4/4:ptr[8]:{0:ptr[0x14]:{0x10:u32{=0x005cb680}}},0x5c:i32[-1..4],0x60:u32{=0,1},0x64:u32{=0,1}}}) -> void; gfields={0x00865fd4*12/4:u32,0x009fa9e0:u32{=0,1}}; comfail=off")
