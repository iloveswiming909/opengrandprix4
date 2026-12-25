#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/ResourceCache.h>

#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5bc GP4_GLOBAL(int32_t, 0x009ed5bc)

#pragma pack(push, 1)
struct Unknown_005cd2c0 {
    uint32_t Value00;
    uint32_t Value04;
    float Width08;
    float Height0c;
    uint32_t Value10;
    int32_t Index14;
    uint32_t Colour18;
    uint32_t Buffer1c;
    float ScaleU20;
    float ScaleV24;
    uint32_t Value28;
    uint8_t Flag2c;
    uint8_t Pad2d[3];
    uint32_t Flags30;
    uint32_t Value34;
    uint32_t Value38;
    uint32_t Value3c;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005cd2c0
int32_t __fastcall FUN_005cd2c0(Unknown_005cd2c0* self, void* /*edx*/, uint32_t arg0, uint32_t arg1, uint32_t arg2, float arg3, float arg4, uint32_t arg5, int32_t arg6, uint32_t arg7, int32_t arg8, int32_t arg9) {
    ResourceCache* cache = &GP4_GLOBAL(ResourceCache, 0x00b2e5b0);
    self->Value3c = arg0;
    self->Value34 = arg1;
    self->Value10 = arg7;
    self->Width08 = arg3;
    self->Height0c = arg4;
    self->Value38 = arg2;
    self->Colour18 = arg5;
    self->Index14 = arg6;
    if (arg6 == 0) {
        int32_t buf = gp4::cdecl_<0x00446a40, int32_t>(0x10);
        self->Buffer1c = static_cast<uint32_t>(buf);
        *reinterpret_cast<uint32_t*>(buf + 8) = 0;
        *reinterpret_cast<uint32_t*>(buf) = 0;
        *reinterpret_cast<uint32_t*>(buf + 4) = 0;
        *reinterpret_cast<uint32_t*>(buf + 0xc) = 0;
    } else {
        self->Value04 = static_cast<uint32_t>(gp4::thiscall_<0x005b7db0, int32_t>(cache, self->Index14));
        self->Buffer1c = static_cast<uint32_t>(gp4::thiscall_<0x005b8140, int32_t>(cache, self->Index14, self->Value10));
        self->Value28 = static_cast<uint32_t>(gp4::thiscall_<0x005b81c0, int32_t>(cache, self->Index14));
        self->Flag2c = 1;
        if (arg8 == 0) {
            int32_t w = gp4::thiscall_<0x005b8180, int32_t>(cache, self->Index14);
            self->ScaleU20 = gp4::x87::narrow_f32(gp4::x87::ext_f32(arg3) / (gp4::x87::ext_i32(w) / gp4::x87::ext_i32(DAT_009ed5b8)));
        } else {
            self->Flag2c = 0;
            self->ScaleU20 = gp4::x87::narrow_f32(gp4::x87::ext_i32(arg8));
        }
        if (arg9 == 0) {
            int32_t h = gp4::thiscall_<0x005b81a0, int32_t>(cache, self->Index14);
            self->ScaleV24 = gp4::x87::narrow_f32(gp4::x87::ext_f32(arg4) / (gp4::x87::ext_i32(h) / gp4::x87::ext_i32(DAT_009ed5bc)));
        } else {
            self->Flag2c = 0;
            self->ScaleV24 = gp4::x87::narrow_f32(gp4::x87::ext_i32(arg9));
        }
    }
    gp4::thiscall_<0x005cd790, int32_t>(self);
    if ((self->Colour18 & 0xff000000u) == 0) {
        self->Flags30 = self->Flags30 | 1u;
    } else {
        self->Flags30 = self->Flags30 & 0xfffffffeu;
    }
    return 0;
}
GP4_IMPL(0x005cd2c0, FUN_005cd2c0, "thiscall(ptr[0x100]:{0x0:u32{=0},0x8:f32{=0.1,0.5,1.0,10.0},0xc:f32{=0.1,0.5,1.0,10.0},0x18:u32{0,0xff000000,0xffffffff},0x20:f32{=0.25,0.5,1.0},0x24:f32{=0.25,0.5,1.0},0x28:i32{=0},0x30:u32{=0,1,2,0xfffffffe}}, u32, u32, u32, f32{=0.1,0.5,1.0,10.0}, f32{=0.1,0.5,1.0,10.0}, u32{0,0xff000000,0xffffffff}, i32{=0,1}, i32{=0}, i32{=0,1}, i32{=0,1}) -> i32; globals=layout=d3ddev_00b2e808; gfields={0x00b2e5b4:ptr[0x120]:{0x0:u32{=0x1234},0x4:u32{=0},0x10c:i32{=0},0x114:i32{=1}},0x00b2e7c0:ptr[0x300]+0x80:{0x8:i32{=800},0xc:i32{=600},0x14:ptr[0x20]:f32{=0.0,0.5,1.0},0x24:i32{=0}}}; comfail=off")
