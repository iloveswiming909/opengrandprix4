#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)
#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)
#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5bc GP4_GLOBAL(int32_t, 0x009ed5bc)

#define F_ "f32{=0.25,0.5,1.0,2.0}"
#define L_ "i32[-1..3]"

// Moves one of two ranged values (axis 0 or 1; end 0 or 1) by delta scaled to the object size,
// clamps it against the other end and [0, 1], then calls the three refresh methods.
// FUNCTION: GP4 0x005c5ce0
uint64_t __fastcall FUN_005c5ce0(uint8_t* self, void* /*edx*/, int32_t axis, int32_t end, int32_t delta) {
    namespace x = gp4::x87;
    if (axis == 0) {
        x::Ext value = x::ext_i32(delta) / (x::ext_i32(DAT_009ed5b8) * x::ext_f32(GP4_FIELD(float, self, 0x8c))) *
                       x::ext_f32(GP4_FIELD(float, self, 0x2b4));
        if (end == 0) {
            value = value + x::ext_f32(GP4_FIELD(float, self, 0x2c8));
            const uint32_t status = x::fcom(value, x::ext_f32(DAT_005fa0c4));
            GP4_FIELD(float, self, 0x2c8) = x::narrow_f32(value);
            if (status & 0x100) {
                GP4_FIELD(uint32_t, self, 0x2c8) = 0;
                GP4_FIELD(uint32_t, self, 0x2d8) = 0;
            } else {
                if (!(x::fcom(value, x::ext_f32(GP4_FIELD(float, self, 0x2c4))) & 0x4100)) {
                    GP4_FIELD(uint32_t, self, 0x2c8) = GP4_FIELD(uint32_t, self, 0x2c4);
                }
                GP4_FIELD(uint32_t, self, 0x2d8) = GP4_FIELD(uint32_t, self, 0x2c8);
            }
        } else if (end == 1) {
            value = value + x::ext_f32(GP4_FIELD(float, self, 0x2c4));
            const uint32_t status = x::fcom(value, x::ext_f32(GP4_FIELD(float, self, 0x2c8)));
            GP4_FIELD(float, self, 0x2c4) = x::narrow_f32(value);
            if (status & 0x100) {
                const uint32_t other = GP4_FIELD(uint32_t, self, 0x2c8);
                GP4_FIELD(uint32_t, self, 0x2c4) = other;
                GP4_FIELD(uint32_t, self, 0x2d4) = other;
            } else {
                if (!(x::fcom(value, x::ext_f32(DAT_005fa0d0)) & 0x4100)) {
                    GP4_FIELD(uint32_t, self, 0x2c4) = 0x3f800000;
                }
                GP4_FIELD(uint32_t, self, 0x2d4) = GP4_FIELD(uint32_t, self, 0x2c4);
            }
        }
    } else if (axis == 1) {
        x::Ext value = x::ext_i32(delta) / (x::ext_i32(DAT_009ed5bc) * x::ext_f32(GP4_FIELD(float, self, 0x90))) *
                       x::ext_f32(GP4_FIELD(float, self, 0x2c0));
        if (end == 1) {
            value = x::ext_f32(GP4_FIELD(float, self, 0x2d0)) - value;
            const uint32_t status = x::fcom(value, x::ext_f32(DAT_005fa0c4));
            GP4_FIELD(float, self, 0x2d0) = x::narrow_f32(value);
            if (status & 0x100) {
                GP4_FIELD(uint32_t, self, 0x2d0) = 0;
            } else if (!(x::fcom(value, x::ext_f32(GP4_FIELD(float, self, 0x2cc))) & 0x4100)) {
                GP4_FIELD(uint32_t, self, 0x2d0) = GP4_FIELD(uint32_t, self, 0x2cc);
            }
            GP4_FIELD(uint32_t, self, 0x2e0) = GP4_FIELD(uint32_t, self, 0x2d0);
        } else if (end == 0) {
            value = x::ext_f32(GP4_FIELD(float, self, 0x2cc)) - value;
            const uint32_t status = x::fcom(value, x::ext_f32(GP4_FIELD(float, self, 0x2d0)));
            GP4_FIELD(float, self, 0x2cc) = x::narrow_f32(value);
            if (status & 0x100) {
                const uint32_t other = GP4_FIELD(uint32_t, self, 0x2d0);
                GP4_FIELD(uint32_t, self, 0x2cc) = other;
                GP4_FIELD(uint32_t, self, 0x2dc) = other;
            } else {
                if (!(x::fcom(value, x::ext_f32(DAT_005fa0d0)) & 0x4100)) {
                    GP4_FIELD(uint32_t, self, 0x2cc) = 0x3f800000;
                }
                GP4_FIELD(uint32_t, self, 0x2dc) = GP4_FIELD(uint32_t, self, 0x2cc);
            }
        }
    }
    gp4::thiscall_<0x005c6460, void>(self);
    // Callers read edx, which 0x005c6f50 passes through on its short path: carry it across.
    const uint64_t refreshed = gp4::thiscall_<0x005c6580, uint64_t>(self);
    gp4::Regs regs{};
    regs.ecx = reinterpret_cast<uint32_t>(self);
    regs.edx = static_cast<uint32_t>(refreshed >> 32);
    gp4::call_regs(0x005c6f50, regs);
    return static_cast<uint64_t>(regs.edx) << 32;
}
GP4_IMPL(0x005c5ce0, FUN_005c5ce0, "thiscall(ptr[0x400]:{*bytes,0x28c:u32{=0}, 0x290:u32{=0}, 0x3ac:u32{=0}, 0x3b0:u32{=0}, 0x3cc:u8{=1}, 0x388:u32{=0}, 0x38c:u32{=0}, 0x25c:u32{=0}, 0x260:u32{=0}, 0x104:u32{=0}, 0x2e4*48/4:u32{=0},0x84:f32[-1000..1000], 0x88:f32[-1000..1000], 0x8c:f32{=1.0,2.0,100.0,-3.0}, 0x90:f32{=1.0,2.0,100.0,-3.0}, 0x168:nptr[16]:com=IDirect3DVertexBuffer8, 0x170:f32[-100..100], 0x174:f32[-100..100], 0x178:i32{=0,1,2}, 0x17c:i32{=0,1,2}, 0x180:u32{0,0xff000000,0xffffffff}, 0x184:nptr[0x10]:f32, 0x188:f32{=0.25,0.5,1.0}, 0x18c:f32{=0.25,0.5,1.0}, 0x190:u32{=0,64,128,512},0x1a8:" L_ ", 0x1bc:f32{=0.0,1.0,3.0,-7.0}, 0x1c0:f32{=0.0,1.0,3.0,-7.0}, 0x1c8:ptr[16]:com=IDirect3DVertexBuffer8, 0x1d4:" L_ ", 0x1e8:f32{=0.0,1.0,3.0,-7.0}, 0x1ec:f32{=0.0,1.0,3.0,-7.0}, 0x1f4:ptr[16]:com=IDirect3DVertexBuffer8, 0x200:" L_ ", 0x214:f32{=0.0,1.0,3.0,-7.0}, 0x218:f32{=0.0,1.0,3.0,-7.0}, 0x220:ptr[16]:com=IDirect3DVertexBuffer8, 0x22c:" L_ ", 0x240:f32{=0.0,1.0,3.0,-7.0}, 0x244:f32{=0.0,1.0,3.0,-7.0}, 0x24c:ptr[16]:com=IDirect3DVertexBuffer8, 0x2ac:" F_ ", 0x2b0:" F_ ", 0x2b4:" F_ ", 0x2b8:" F_ ", 0x2bc:" F_ ", 0x2c0:" F_ ", 0x2c4:" F_ ", 0x2c8:" F_ ", 0x2cc:" F_ ", 0x2d0:" F_ ", 0x2d4:" F_ ", 0x2d8:" F_ ", 0x2dc:" F_ ", 0x2e0:" F_ ", 0x3c4:i32{=0,1,2}}, i32{=0,1,2}, i32{=0,1,2}, i32{=0,1,-1,2,4,-4,100,-2000,2000}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8+rscache_00b2dd20; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=1,2,4}, 0x009ed5bc:i32{=1,2,4}, 0x00b3d530:ptr[0x200]:{0x110:u8{=0}}, 0x00b3d534:ptr[0x200]:{0x110:u8{=0}}}; comfail=off")
