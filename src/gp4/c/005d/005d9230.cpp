#include <gp4/gp4.h>
#include <gp4/types/Class_005faacc.h>

typedef void(__fastcall* SlotFn)(void* self, void* /*edx*/, uint32_t x, uint32_t y, uint32_t store);

// Vtable slot 13 of Class_005faacc: calls slot 9 with (0, field_124, 0) and slot 10 with
// (0, field_12c, 0), then re-applies the stored state through 0x005ced00.
// FUNCTION: GP4 0x005d9230
void __fastcall FUN_005d9230(Class_005faacc* self, void* /*edx*/) {
    reinterpret_cast<SlotFn>(static_cast<const uint32_t*>(self->vtable)[9])(self, nullptr, 0, self->field_124, 0);
    reinterpret_cast<SlotFn>(static_cast<const uint32_t*>(self->vtable)[10])(
        self, nullptr, 0, static_cast<uint32_t>(self->field_12c), 0);
    gp4::thiscall_<0x005ced00, void>(self);
}
// slots 9/10 are the accepted 0x005d9080 and 0x005d8f60, which store their arguments
GP4_IMPL(0x005d9230, FUN_005d9230, "thiscall(ptr[0x140]:{0:ptr[0x80]:{0x4:u32{=0x005a8350}, 0xc:u32{=0x005a8350}, 0x20:u32{=0x005a8350}, 0x24:u32{=0x005d9080}, 0x28:u32{=0x005d8f60}}, 0x74:u32, 0x78:u32, 0x7c:u32, 0x80:u32, 0x84:u32, 0x88:u32, 0x8c:u32, 0x90:u32, 0xe0:ptr[16]:com=IDirect3DVertexBuffer8, 0xe8:f32{=-1.0,0.5,1.0,10.0}, 0xec:f32{=-1.0,0.5,1.0,10.0}, 0xf0:i32{=0,1,2}, 0xf4:i32{=0}, 0xf8:u32{0,0xff000000,0xffffffff}, 0x100:f32{=0.25,0.5,1.0}, 0x104:f32{=0.25,0.5,1.0}, 0x108:i32{=0,64,128,512}, 0x124:u32{=0,1,2}, 0x12c:i32{=0,1,2}}) -> void; globals=layout=d3ddev_00b2e808; gfields={0x009ed5b8:i32[64..4096], 0x009ed5bc:i32[64..4096], 0x00b2e7c0:ptr[0x300]+0x80:i32[2..2048]}; comfail=off:IDirect3DVertexBuffer8::Lock")
