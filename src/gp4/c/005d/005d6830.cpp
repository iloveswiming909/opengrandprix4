#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

typedef void(__fastcall* Slot0c_005d6830)(void* self, void* edx, float x, float y, int32_t flag);

static inline void SetChildPosition(uint8_t* child, float x, float y, int32_t flag) {
    Slot0c_005d6830 slot = (*reinterpret_cast<Slot0c_005d6830**>(child))[3];
    slot(child, nullptr, x, y, flag);
}

// Moves the object to (x, y): stores the position (also at +0x6c/+0x70 when the flag's low byte is set), updates
// the layout rectangle, forwards the call to the children at +0x160 and +0x740 and repositions the two quads.
// FUNCTION: GP4 0x005d6830
void __fastcall FUN_005d6830(Class_005fa958* self, void* /*edx*/, float x, float y, int32_t flag) {
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    if (static_cast<uint8_t>(flag)) {
        *reinterpret_cast<float*>(&self->field_54[6]) = x;
        *reinterpret_cast<float*>(&self->field_54[7]) = y;
    }
    self->field_8c = x;
    self->field_90 = y;
    gp4::thiscall_<0x005d6690, void>(self);  // Gadget_UpdateLayoutRect
    SetChildPosition(base + 0x160, x, y, flag);
    SetChildPosition(base + 0x740, x, y, flag);
    gp4::thiscall_<0x005cd420, void>(base + 0xe0, self->field_8c, self->field_90, 1, 1);
    gp4::thiscall_<0x005cd420, void>(base + 0x120, GP4_FIELD(float, self, 0x1f2c), GP4_FIELD(float, self, 0x1f30), 1, 1);
}
GP4_IMPL(0x005d6830, FUN_005d6830, "thiscall(ptr[0x2700]:{0*0x9c0:u32, 0x84:f32[-100..100], 0x88:f32[-100..100], 0x1ed4:i32{=0,1}, 0x1f34:f32[-10..10], 0x1f38:f32[-10..10], 0x1f3c:f32[-4..4], 0xe0:nptr[16]:com=IDirect3DVertexBuffer8, 0xe8:f32[-100..100], 0xec:f32[-100..100], 0xf0:i32{=0,1,2}, 0xf4:i32{=0,1,2}, 0x108:u32{=0,1}, 0xfc:nptr[0x10]:f32[-10..10], 0x13c:nptr[0x10]:f32[-10..10], 0x120:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32[-100..100], 0x12c:f32[-100..100], 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}, 0x148:u32{=0,1}, 0x160:ptr[0x10]:{0xc:u32{=0x005d60b0}}, 0x740:ptr[0x10]:{0xc:u32{=0x005d6150}}}, u32{0,1,2,3,0x3f800000,0x42280000}, f32[-100..100], i32{=0,1,0x100,0x101}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x68:ptr[0x60]:f32[-10..10], 0x94:ptr[0x60]:f32[-10..10], 0xc0:ptr[0x60]:f32[-10..10]}, 0x009ed5b8:i32{=1,2,4}, 0x009ed5bc:i32{=1,2,4}}")
