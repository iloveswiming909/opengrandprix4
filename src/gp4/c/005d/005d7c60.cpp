#include <gp4/gp4.h>
#include <gp4/types/Class_005fa9d4.h>

typedef void(__fastcall* SlotFn)(void* self, void* /*edx*/, uint32_t x, uint32_t y, uint32_t store);

// Vtable slot 3 of Class_005fa9d4: keeps (x, y) at +0x8c/+0x90 (and at +0x6c/+0x70, field_54[6..7],
// when the flag byte is nonzero), forwards all three arguments to slot 3 of the member at +0x120,
// then gives the member at +0xe0 the stored pair through 0x005cd420 (with 1, 1).
// FUNCTION: GP4 0x005d7c60
void __fastcall FUN_005d7c60(Class_005fa9d4* self, void* /*edx*/, uint32_t x, uint32_t y, uint32_t store) {
    if (static_cast<uint8_t>(store) != 0) {
        self->field_54[6] = x;
        self->field_54[7] = y;
    }
    *reinterpret_cast<uint32_t*>(&self->field_8c) = x;
    *reinterpret_cast<uint32_t*>(&self->field_90) = y;
    const uint32_t* vt = static_cast<const uint32_t*>(self->member_120.vtable);
    reinterpret_cast<SlotFn>(vt[3])(&self->member_120, nullptr, x, y, store);
    gp4::thiscall_<0x005cd420, void>(&self->member_0e0, *reinterpret_cast<uint32_t*>(&self->field_8c),
                                     *reinterpret_cast<uint32_t*>(&self->field_90), 1, 1);
}
// slot 3 of the +0x120 object is the accepted 0x005d8f60 (stores all three arguments)
GP4_IMPL(0x005d7c60, FUN_005d7c60, "thiscall(ptr[0x240]:{*bytes, 0xe0:ptr[16]:com=IDirect3DVertexBuffer8, 0xe8:f32[-100..100], 0xec:f32[-100..100], 0xf0:i32{=0,1,2}, 0xf4:i32{=0,1,2}, 0xf8:u32{0,0xff000000,0xffffffff}, 0xfc:nptr[0x40]:bytes, 0x100:f32{=0.25,0.5,1.0}, 0x104:f32{=0.25,0.5,1.0}, 0x108:i32{=0,64,128,512},0x120:ptr[0x40]:{0xc:u32{=0x005d8f60}}}, f32[-100..100], f32[-100..100], u32{=0,1,0x100,0xffffff00}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}}")
