#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>

// Stores the value into one of two channels (index 0 or 1) and passes it to 0x005cd6f0 on the
// channel's sub-object (+0xe0 or +0x120). A non-zero third argument writes the other field(s).
// FUNCTION: GP4 0x005d49a0
void __fastcall FUN_005d49a0(Class_005fa8cc* self, void* /*edx*/, int32_t index, int32_t value, uint8_t flag) {
    if (flag != 0) {
        if (index == 0) {
            self->field_17c = value;
            self->field_18c = value;
            gp4::thiscall_<0x005cd6f0, int32_t>(reinterpret_cast<uint8_t*>(self) + 0xe0, value);
            return;
        }
        if (index == 1) {
            self->field_184 = value;
            goto second;
        }
    }
    if (index == 0) {
        self->field_18c = value;
        gp4::thiscall_<0x005cd6f0, int32_t>(reinterpret_cast<uint8_t*>(self) + 0xe0, value);
        return;
    }
    if (index != 1) {
        return;
    }
second:
    self->field_194 = value;
    gp4::thiscall_<0x005cd6f0, int32_t>(reinterpret_cast<uint8_t*>(self) + 0x120, value);
}
GP4_IMPL(0x005d49a0, FUN_005d49a0, "thiscall(ptr[0x200]:{0xe0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0xe8:f32{=-1.0,0.5,1.0,10.0}, 0xec:f32{=-1.0,0.5,1.0,10.0}, 0xf0:i32{=0,1,2}, 0xf4:i32{=0},0xf8:u32{0,0xff000000,0xffffffff}, 0xfc:nptr[0x10]:f32, 0x100:f32{=0.25,0.5,1.0}, 0x104:f32{=0.25,0.5,1.0}, 0x108:i32{=0,64,128,512}, 0x120*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32{=-1.0,0.5,1.0,10.0}, 0x12c:f32{=-1.0,0.5,1.0,10.0}, 0x130:i32{=0,1,2}, 0x134:i32{=0},0x138:u32{0,0xff000000,0xffffffff}, 0x13c:nptr[0x10]:f32, 0x140:f32{=0.25,0.5,1.0}, 0x144:f32{=0.25,0.5,1.0}, 0x148:i32{=0,64,128,512}}, i32{=0,1,2,-1}, i32{=0,1,2}, u8{=0,1,0x80}) -> void; globals=layout=d3ddev_00b2e808; gfields={0x009ed5b8:i32[64..4096], 0x009ed5bc:i32[64..4096], 0x00b2e7c0:ptr[0x300]+0x80:i32[2..2048]}; comfail=off:IDirect3DVertexBuffer8::Lock")
