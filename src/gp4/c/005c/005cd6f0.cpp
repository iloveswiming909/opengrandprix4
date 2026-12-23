#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cd6f0 {
    uint8_t Unknown00[0x10];
    int32_t Value10;
    int32_t Texture14;
    uint8_t Unknown18[4];
    int32_t Rect1c;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005cd6f0
void __cdecl FUN_005cd6f0(gp4::Regs* r, int32_t value) {
    Unknown_005cd6f0* self = reinterpret_cast<Unknown_005cd6f0*>(r->ecx);
    if (self->Value10 == value) {
        return;
    }
    self->Value10 = value;
    if (self->Texture14 != 0) {
        self->Rect1c = gp4::thiscall_<0x005b8140, int32_t>(
            reinterpret_cast<void*>(0x00b2e5b0), self->Texture14, value);
    }
    gp4::Regs cr{};
    cr.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    gp4::call_regs(0x005cd790, cr);
    r->eax = cr.eax;
    r->edx = cr.edx;
}
GP4_IMPL(0x005cd6f0, FUN_005cd6f0, "regs(eax:u32, ecx:ptr[0x100]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x8:f32{=-1.0,0.5,1.0,10.0}, 0xc:f32{=-1.0,0.5,1.0,10.0}, 0x10:i32{=0,1}, 0x14:i32[-2..5], 0x18:u32{0,0xff000000,0xffffffff}, 0x1c:nptr[0x10]:f32, 0x20:f32{=0.25,0.5,1.0}, 0x24:f32{=0.25,0.5,1.0}, 0x28:i32{=0,64,128,512}}, edx:u32, arg0:i32{=0,1,2}) -> (eax, edx); pop=4; globals=layout=d3ddev_00b2e808; gfields={0x009ed5b8:i32[64..4096], 0x009ed5bc:i32[64..4096], 0x00b2e7c0:ptr[0x300]+0x80:{0*192/4:i32[2..2048], 0x10:ptr[0x40]:f32, 0x3c:ptr[0x40]:f32, 0x68:ptr[0x40]:f32, 0x94:ptr[0x40]:f32, 0xc0:ptr[0x40]:f32, 0xec:ptr[0x40]:f32, 0x118:ptr[0x40]:f32, 0x144:ptr[0x40]:f32}}; comfail=off:IDirect3DVertexBuffer8::Lock")
