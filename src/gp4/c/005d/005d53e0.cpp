#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d53e0 {
    uint8_t Unknown00[0x120];
    uint8_t Sub120[0x78];
    int32_t Value198;
    int32_t Value19c;
    int32_t Value1a0;
    int32_t Value1a4;
    uint8_t Unknown1a8[0xc];
    int32_t Value1b4;
    int32_t Value1b8;
    uint8_t Unknown1bc[4];
};
#pragma pack(pop)

// Stores the two values at +0x1b4/+0x1b8, refreshes via 0x005d5140 and 0x005d50e0, then forwards the
// +0x198/+0x19c and +0x1a0/+0x1a4 pairs to the sub-object at +0x120 (0x005cd400, 0x005cd420).
// FUNCTION: GP4 0x005d53e0
void __fastcall Gadget_SetSplitRatio(Unknown_005d53e0* self, void* /*edx*/, int32_t a, int32_t b) {
    self->Value1b8 = b;
    self->Value1b4 = a;
    gp4::thiscall_<0x005d5140, void>(self);
    gp4::thiscall_<0x005d50e0, void>(self);
    gp4::thiscall_<0x005cd400, int32_t>(self->Sub120, self->Value198, self->Value19c);
    gp4::thiscall_<0x005cd420, void>(self->Sub120, self->Value1a0, self->Value1a4, 1, 1);
}
GP4_IMPL(0x005d53e0, Gadget_SetSplitRatio, "thiscall(ptr[0x1c0]:{0x120:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32[-100..100], 0x12c:f32[-100..100], 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}, 0x148:u32{=0,1}, 0x84:f32, 0x88:f32, 0x8c:f32, 0x90:f32, 0x170:i32{=0,1}, 0x174:f32, 0x198:f32[-100..100], 0x19c:f32[-100..100], 0x1a0:f32[-100..100], 0x1a4:f32[-100..100], 0x1a8:f32, 0x1ac:f32}, f32[-100..100], f32[-100..100]) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}}")
