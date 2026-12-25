#include <gp4/gp4.h>
#include <gp4/x87.h>

// FUNCTION: GP4 0x005c9f00
void __fastcall FUN_005c9f00(void* self, void* /*edx*/) {
    uint8_t* b = reinterpret_cast<uint8_t*>(self);
    if (b[0x17c] != 0) {
        uint8_t* view = b + 0x180;
        typedef void(__fastcall * Fn)(void*, void*, int32_t, int32_t);
        reinterpret_cast<Fn>((*reinterpret_cast<void***>(view))[0x58 / 4])(view, nullptr, 0, 0);
        int32_t best = 0;
        GP4_FIELD(int32_t, self, 0x178) = 0;
        for (int32_t i = 0; i < GP4_FIELD(int32_t, self, 0x3c4); i++) {
            int32_t id = GP4_FIELD(int32_t*, self, 0x3c8)[i];
            if (id != 0) {
                int32_t entry = gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), id);
                int32_t n = GP4_FIELD(int32_t, reinterpret_cast<void*>(entry), 0x18);
                if (n > best) {
                    best = n;
                }
            }
        }
        gp4::thiscall_<0x005ca440, void>(self, best);
        gp4::thiscall_<0x005c9e90, void>(self);
        gp4::thiscall_<0x005c9c90, void>(self);
    }
    if (GP4_FIELD(float, self, 0x170) > GP4_FIELD(float, self, 0x90)) {
        double ratio = gp4::thiscall_<0x005d4fe0, double>(b + 0x180);
        GP4_FIELD(float, self, 0x178) = static_cast<float>(
            -((GP4_FIELD(float, self, 0x170) -
               (GP4_FIELD(float, self, 0x90) -
                (static_cast<double>(GP4_FIELD(float, self, 0x3b4)) + GP4_FIELD(float, self, 0x3b4)))) *
              ratio));
    }
}
GP4_IMPL(0x005c9f00, FUN_005c9f00, "thiscall(ptr[0x400]:{0x7c:u32[0..3], 0x8c:f32{=100.0,37.5,3.0}, 0x90:f32{=1.0,50.0,1000.0}, 0x164:i32[4..8], 0x168:f32{=1.0,16.0,2.5}, 0x170:f32{=2.0,60.0,900.0}, 0x17c:u8{=0,1,1}, 0x180:ptr[0x60]:{0x58:u32{=0x005a82a0}}, 0x2a0:nptr[16]:com=IDirect3DVertexBuffer8, 0x2a8:f32[-100..100], 0x2ac:f32[-100..100], 0x2b0:i32{=0,1,2}, 0x2b4:i32{=0,1,2}, 0x2c8:u32{=0,1}, 0x2f0:i32{=0,1}, 0x2f4:f32{=3.0,7.0,1.0},0x33c:f32{=3.0,7.0,0.5}, 0x394:u32[0..3], 0x398:u32[0..3], 0x3b0:f32{=1.0,2.0}, 0x3b4:f32{=0.3,2.1,5.0}, 0x3bc:f32{=1.0,4.0}, 0x3c4:i32[0..3], 0x3c8:ptr[0x40]:{0*4/4:u32[0..3]}, 0x3cc:ptr[0x40]:{0*4/4:f32{=0.25,0.5}}, 0x3d0:ptr[0x40]:u8{=0,1}, 0x3d4:ptr[0x80]:u32[0..3]}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}, 0x00b471c4:ptr[0x100]:{0x10*4/4:ptr[0x40]:{0x18:i32[-1..6], 0x1c:i32{=1}, 0x20:i32{=0}, 0x28:ptr[0x40]:bytes}}}")
