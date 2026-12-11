#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005cd420 {
    uint8_t Unknown00[8];
    uint32_t Value08;
    uint32_t Value0c;
    int32_t Value10;
    int32_t Resource14;
    uint8_t Unknown18[4];
    int32_t Value1c;
    float Scale20;
    float Scale24;
    uint8_t Unknown28[4];
    uint8_t Flag2c;
    uint8_t Unknown2d[0x13];
};
#pragma pack(pop)

#define g_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define g_009ed5bc GP4_GLOBAL(int32_t, 0x009ed5bc)

// FUNCTION: GP4 0x005cd420
void __fastcall FUN_005cd420(Unknown_005cd420* self, void* /*edx*/, uint32_t first, uint32_t second, int32_t width, int32_t height) {
    if (self->Resource14 != 0) {
        self->Value1c = gp4::thiscall_<0x005b8140, int32_t>(reinterpret_cast<void*>(0x00b2e5b0), self->Resource14, self->Value10);
    }
    self->Value0c = second;
    self->Value08 = first;
    self->Flag2c = 1;
    if (width == 0) {
        int32_t w = gp4::thiscall_<0x005b8180, int32_t>(reinterpret_cast<void*>(0x00b2e5b0), self->Resource14);
        gp4::x87::Ext d = gp4::x87::ext_i32(w) / gp4::x87::ext_i32(g_009ed5b8);
        self->Scale20 = gp4::x87::narrow_f32(gp4::x87::ext_f32(*reinterpret_cast<float*>(&self->Value08)) / d);
    } else {
        self->Flag2c = 0;
        self->Scale20 = gp4::x87::narrow_f32(gp4::x87::ext_i32(width));
    }
    if (height == 0) {
        int32_t h = gp4::thiscall_<0x005b81a0, int32_t>(reinterpret_cast<void*>(0x00b2e5b0), self->Resource14);
        gp4::x87::Ext d = gp4::x87::ext_i32(h) / gp4::x87::ext_i32(g_009ed5bc);
        self->Scale24 = gp4::x87::narrow_f32(gp4::x87::ext_f32(*reinterpret_cast<float*>(&self->Value0c)) / d);
    } else {
        self->Flag2c = 0;
        self->Scale24 = gp4::x87::narrow_f32(gp4::x87::ext_i32(height));
    }
    gp4::thiscall_<0x005cd790, int32_t>(self);
}
GP4_IMPL(0x005cd420, FUN_005cd420, "thiscall(ptr[0x40]:{0:nptr[16]:com=IDirect3DVertexBuffer8, 0x10:i32{=0,1,2}, 0x28:u32{=0,1}, 0x14:i32{=0,1,2}, 0x08:f32[-100..100], 0x0c:f32[-100..100]}, f32[-100..100], f32[-100..100], i32{=0,1,2}, i32{=0,1,2}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}}")
