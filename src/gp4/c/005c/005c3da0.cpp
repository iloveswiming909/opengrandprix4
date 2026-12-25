#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c3da0 {
    uint8_t Base00[0x40];
    uint8_t Member40[0x5e0];
    float Value620;
    float Value624;
    int32_t Value628;
    uint8_t Flags62c;
    uint8_t Flags62d;
};
#pragma pack(pop)

#define DAT_005fa204 GP4_GLOBAL(float, 0x005fa204)
#define DAT_005fa208 GP4_GLOBAL(float, 0x005fa208)
#define DAT_005fa20c GP4_GLOBAL(float, 0x005fa20c)

// FUNCTION: GP4 0x005c3da0
void __fastcall FUN_005c3da0(Unknown_005c3da0* self, void* /*edx*/, float x, float y, float w, float h,
                             int32_t text) {
    if (text != 0 && self->Flags62d == 0) {
        gp4::thiscall_<0x005bd760, int32_t>(
            self->Member40, 0, 0, w * self->Value620 + x - DAT_005fa204 - DAT_005fa208,
            h * self->Value624 + y - DAT_005fa20c - DAT_005fa208, 0x3e800000, 0x3e800000, 2, 0x3f19999a, 0,
            self->Value628, self->Value628, self->Value628, 0x22, 0, text, 2, 0);
        self->Flags62c = 1;
    } else {
        gp4::thiscall_<0x005cd2c0, int32_t>(self, 0, w * self->Value620 + x - DAT_005fa204,
                                            h * self->Value624 + y - DAT_005fa20c, 0x3bcccccd, 0x3c087a8d,
                                            self->Value628, 0, 0, 0, 0);
        self->Flags62c = 0;
    }
}
GP4_IMPL(0x005c3da0, FUN_005c3da0, "thiscall(ptr[0x638]:{*bytes, 0:nptr[16]:com=IDirect3DVertexBuffer8, 0x1c:u8{=0,1}, 0x40:u32{=0x005fa138}, 0xda:u8{=0,1}, 0x88:u32{=0,2,10}, 0x8c:u32{=0,2,10}, 0xe0:u32{=0}, 0xe4:u32{=0}, 0x108:u32{=0}, 0xc4:f32{=0,10.5,-3.0,100.0}, 0xc8:f32{=0,7.25,50.0}, 0xcc:f32{=1.0,20.0}, 0xd0:f32{=1.0,30.0}, 0x134:nptr[16]:com=IDirect3DVertexBuffer8, 0x13c:u32{=0}, 0x178:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x180:u32{=0,1,2,0x10000,0x10001}, 0x19c:u8{=0,1}, 0x1a4:f32, 0x1c4:f32{=1.0,0.5}, 0x1cc:i32{=1}, 0x1d0:i32[0..3], 0x1d4:i32[0..3], 0x1d8:u8{=0,1}, 0x1fc:f32, 0x608:nptr[0x100]:bytes, 0x60c:u32{=0,0,1}, 0x614:u32{=0,1}, 0x620:f32[-10..10], 0x624:f32[-10..10], 0x628:i32, 0x62d:u8{=0,0,1}}, f32[-100..100], f32[-100..100], f32[-100..100], f32[-100..100], nptr[0x20]:{0:u16{=0x41,0x61}, 2:u16{=0x42,0x30}, 4:u16{=0}}) -> void; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}, 0x009ed5bc:i32{=480,600}, 0x00b2e7c0:ptr[0x300]+0x80:i32[2..2048]}")
