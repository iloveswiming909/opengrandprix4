#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cd650 {
    uint8_t Unknown00[4];
    int32_t Value04;
    uint8_t Unknown08[0xc];
    int32_t Texture14;
    uint8_t Unknown18[4];
    int32_t* Rect1c;
};
#pragma pack(pop)

// Changes the texture id at +0x14: releases the old one from the resource cache, then either
// allocates a zeroed 16-byte rectangle (id 0) or fetches the new texture's data.
// The oracle keeps images 1 and 2 loaded: loading one from a file is 0x005b7db0's own proof.
// FUNCTION: GP4 0x005cd650
void __cdecl FUN_005cd650(gp4::Regs* r, int32_t texture) {
    Unknown_005cd650* self = reinterpret_cast<Unknown_005cd650*>(r->ecx);
    if (self->Texture14 == texture) {
        return;
    }
    if (self->Texture14 == 0 && self->Rect1c != 0) {
        gp4::cdecl_<0x00446a60, int32_t>(self->Rect1c);
        self->Rect1c = 0;
    }
    gp4::thiscall_<0x005b7f30, int32_t>(reinterpret_cast<void*>(0x00b2e5b0), self->Texture14);
    self->Value04 = 0;
    self->Texture14 = texture;
    gp4::Regs c = *r;
    if (texture == 0) {
        self->Rect1c = reinterpret_cast<int32_t*>(gp4::cdecl_<0x00446a40, int32_t>(0x10));
        self->Rect1c[2] = 0;
        self->Rect1c[0] = 0;
        c.edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->Rect1c));
        self->Rect1c[1] = 0;
        self->Rect1c[3] = 0;
    } else {
        self->Value04 =
            gp4::thiscall_<0x005b7db0, int32_t>(reinterpret_cast<void*>(0x00b2e5b0), texture);
        const uint32_t args[2] = {static_cast<uint32_t>(self->Texture14), 0};
        c.ecx = 0x00b2e5b0;
        gp4::call_regs_stdcall(0x005b8140, c, args);
        self->Rect1c = reinterpret_cast<int32_t*>(c.eax);
    }
    c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    gp4::call_regs(0x005cd790, c);
    r->edx = c.edx;
}
GP4_IMPL(0x005cd650, FUN_005cd650, "regs(ecx:ptr[0x100]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x8:f32{=-1.0,0.5,1.0,10.0}, 0xc:f32{=-1.0,0.5,1.0,10.0}, 0x10:i32{=0,1}, 0x14:i32{=0,1,2}, 0x18:u32{0,0xff000000,0xffffffff}, 0x1c:nptr[0x10]:f32, 0x20:f32{=0.25,0.5,1.0}, 0x24:f32{=0.25,0.5,1.0}, 0x28:i32{=0,64,128,512}}, edx:u32, arg0:i32{=0,1,2}) -> (edx); pop=4; globals=layout=d3ddev_00b2e808; gfields={0x009ed5b8:i32[64..4096], 0x009ed5bc:i32[64..4096], 0x00b2e7c0:ptr[0x300]+0x80:{0x58:u8{=9,0x20}, 0x5c:i32[2..2048], 0x60:i32[2..2048], 0x68:ptr[0x80]:f32[-4..4], 0x7c:u8{=0,1}, 0x84:u8{=9,0x20}, 0x88:i32[2..2048], 0x8c:i32[2..2048], 0x94:ptr[0x80]:f32[-4..4], 0xa8:u8{=0,1}, 0xb0:u8{=9,0x20}, 0xb4:i32[2..2048], 0xb8:i32[2..2048], 0xc0:ptr[0x80]:f32[-4..4], 0xd4:u8{=0,1}, 0xdc:u8{=9,0x20}, 0xe0:i32[2..2048], 0xe4:i32[2..2048], 0xec:ptr[0x80]:f32[-4..4], 0x100:u8{=0,1}, 0x108:u8{=9,0x20}, 0x10c:i32[2..2048], 0x110:i32[2..2048], 0x118:ptr[0x80]:f32[-4..4], 0x12c:u8{=0,1}}, 0x00b2e594:u32{=0x1a,0x15}, 0x00b2e5b4:ptr[0x120]:{0:u32, 8:u32{=0}, 0x10c:i32[2..9], 0x114:i32{=1}, 4:ptr[0x120]:{0:u32, 4:u32{=0}, 0x10c:i32[2..9], 0x114:i32{=2}}}}; comfail=off:IDirect3DVertexBuffer8::Lock")
