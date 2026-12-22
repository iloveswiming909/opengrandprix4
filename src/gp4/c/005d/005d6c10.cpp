#include <gp4/gp4.h>
#include <gp4/x87.h>

// Sets the stored maximum at +0x1f4c, clamps the current value at +0x1f44 to it, recomputes the ratio at
// +0x1f3c (current / maximum), then refreshes the layout rectangle (0x005d6690) and pushes it into the
// member at +0x120 (0x005cd420, and 0x005cd400 when the flag at +0x1ed4 is 1).
// FUNCTION: GP4 0x005d6c10
void __fastcall Gadget_SetMaxValue(uint8_t* self, void* /*edx*/, int32_t maximum) {
    using namespace gp4::x87;
    int32_t& current = *reinterpret_cast<int32_t*>(self + 0x1f44);
    *reinterpret_cast<int32_t*>(self + 0x1f4c) = maximum;
    if (current > maximum) {
        current = maximum;
    }
    *reinterpret_cast<float*>(self + 0x1f3c) = narrow_f32(ext_i32(current) / ext_i32(maximum));
    gp4::thiscall_<0x005d6690, int>(self);
    void* member = self + 0x120;
    gp4::thiscall_<0x005cd420, int>(member, *reinterpret_cast<uint32_t*>(self + 0x1f2c),
                                    *reinterpret_cast<uint32_t*>(self + 0x1f30), 1, 1);
    if (*reinterpret_cast<int32_t*>(self + 0x1ed4) == 1) {
        gp4::thiscall_<0x005cd400, int>(member, *reinterpret_cast<uint32_t*>(self + 0x1f24),
                                        *reinterpret_cast<uint32_t*>(self + 0x1f28));
    }
}
GP4_IMPL(0x005d6c10, Gadget_SetMaxValue, "thiscall(ptr[0x1f60]:{0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x120*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32[-100..100], 0x12c:f32[-100..100], 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}, 0x148:u32{=0,1}, 0x1ed4:i32{=0,1}, 0x1f34:f32[-10..10], 0x1f38:f32[-10..10], 0x1f44:i32[0..100]}, i32[1..100]) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}}")
