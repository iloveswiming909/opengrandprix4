#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005fa2ac GP4_GLOBAL(float, 0x005fa2ac)
#define DAT_005fa2d0 GP4_GLOBAL(float, 0x005fa2d0)

// Rebuilds the widget at ecx when both of its ranges (+0x2b8 minus +0x2bc, +0x2ac minus +0x2b0) reach their minimums:
// stores the two extents at +0x2c0 and +0x2b4, then runs the layout steps and the node list at +0x104.
// A nonzero argument also calls 0x005c6030.
// FUNCTION: GP4 0x005c6350
uint64_t __fastcall FUN_005c6350(uint8_t* self, uint32_t edx, int flag) {
    using namespace gp4::x87;
    Ext extent = ext_f32(*(float*)(self + 0x2b8)) - ext_f32(*(float*)(self + 0x2bc));
    if (fcom(extent, ext_f32(DAT_005fa2ac)) & 0x100) return (uint64_t)edx << 32;
    Ext range = ext_f32(*(float*)(self + 0x2ac)) - ext_f32(*(float*)(self + 0x2b0));
    if (fcom(range, ext_f32(DAT_005fa2d0)) & 0x100) return (uint64_t)edx << 32;
    *(float*)(self + 0x2b4) = narrow_f32(range);
    *(float*)(self + 0x2c0) = narrow_f32(extent);
    // Callers read edx: it is carried from each callee into the next.
    gp4::Regs regs{};
    regs.edx = edx;
    regs.ecx = (uint32_t)self;
    gp4::call_regs(0x005c6580, regs);
    for (uint32_t pass = 0; pass < 2; ++pass) {
        regs.ecx = (uint32_t)self;
        const uint32_t passArgs[1] = {pass};
        gp4::call_regs_stdcall(0x005c69b0, regs, passArgs);
    }
    regs.ecx = (uint32_t)self;
    gp4::call_regs(0x005c53d0, regs);
    for (uint8_t* node = *(uint8_t**)(self + 0x104); node != nullptr; node = *(uint8_t**)(node + 0x3c)) {
        regs.ecx = (uint32_t)node;
        const uint32_t args[1] = {(uint32_t)self};
        gp4::call_regs_stdcall(0x005c4760, regs, args);
    }
    regs.ecx = (uint32_t)self;
    gp4::call_regs(0x005c6f50, regs);
    if ((char)flag != 0) {
        regs.ecx = (uint32_t)self;
        gp4::call_regs(0x005c6030, regs);
    }
    regs.ecx = (uint32_t)self;
    gp4::call_regs(0x005c60a0, regs);
    return (uint64_t)regs.edx << 32;
}

#define F_ "f32{=0.0,0.25,0.5,1.0,-1.0,2.0,3.0}"
#define L_ "i32[-1..3]"
#define N_ "0:u32{=0}, 0xc:f32{=0.0}, 0x10:f32{=0.0}, 0x1c:f32{=0.0}, 0x20:f32{=0.0}, 0x30:ptr[16]:{*bytes, 15:u8{=0}}, 0x34:u32{=0}"
GP4_IMPL(0x005c6350, FUN_005c6350, "fastcall(ptr[0x400]:{*bytes, 0x7c:u32{=0}, 0x84:f32{=1.0,2.0}, 0x88:f32{=1.0,2.0}, 0x8c:f32{=1.0,2.0}, 0x90:f32{=640.0}, 0xf8:u32{=1,2}, 0x104:nptr[0x44]:{" N_ ", 0x3c:nptr[0x44]:{" N_ ", 0x3c:u32{=0}}}, 0x168:nptr[16]:com=IDirect3DVertexBuffer8, 0x170:f32[-100..100], 0x174:f32[-100..100], 0x178:i32{=0,1,2}, 0x17c:i32{=0,1,2}, 0x180:u32{0,0xff000000,0xffffffff}, 0x184:nptr[0x10]:f32, 0x188:f32{=0.25,0.5,1.0}, 0x18c:f32{=0.25,0.5,1.0}, 0x190:u32{=0,64,128,512}, 0x1a8:" L_ ", 0x1bc:f32{=0.0,1.0,3.0,-7.0}, 0x1c0:f32{=0.0,1.0,3.0,-7.0}, 0x1c8:ptr[16]:com=IDirect3DVertexBuffer8, 0x1d4:" L_ ", 0x1e8:f32{=0.0,1.0,3.0,-7.0}, 0x1ec:f32{=0.0,1.0,3.0,-7.0}, 0x1f4:ptr[16]:com=IDirect3DVertexBuffer8, 0x200:" L_ ", 0x214:f32{=0.0,1.0,3.0,-7.0}, 0x218:f32{=0.0,1.0,3.0,-7.0}, 0x220:ptr[16]:com=IDirect3DVertexBuffer8, 0x22c:" L_ ", 0x240:f32{=0.0,1.0,3.0,-7.0}, 0x244:f32{=0.0,1.0,3.0,-7.0}, 0x24c:ptr[16]:com=IDirect3DVertexBuffer8, 0x28c:u32{=0}, 0x290:u32{=0}, 0x2ac:f32{=1.0,2.0,3.0,0.0}, 0x2b0:f32{=0.0,0.5,-1.0,4.0}, 0x2b4:" F_ ", 0x2b8:f32{=1.0,2.0,0.0}, 0x2bc:f32{=0.0,-1.0,3.0}, 0x2c0:" F_ ", 0x2c4:" F_ ", 0x2c8:" F_ ", 0x2cc:" F_ ", 0x2d0:" F_ ", 0x2d4:" F_ ", 0x2d8:" F_ ", 0x2dc:" F_ ", 0x2e0:" F_ ", 0x2e4*9/0xc:nptr[0x5e0]:{0:u32{=0x005fa138}}, 0x2e8*9/0xc:nptr[0x5e0]:{0:u32{=0x005fa138}}, 0x2ec*9/0xc:u32{=0,1}, 0x384:u32{=0,1}, 0x388:u32{=0}, 0x38c:u32{=0}, 0x3ac:u32{=0}, 0x3b0:u32{=0}, 0x3b4:u32{=0,1,2}, 0x3b8:u32{=0,1,2}, 0x3bc:u32{=0}, 0x3c0:u32{=0}, 0x3c4:i32{=0,1,2}, 0x3cc:u8{=1}}, u32, i32{=0,1,0x100}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8+rscache_00b2dd20+fontmgr_00b2ec28+fontstyles_00b36ab8; gfields={0x00b3d52c*4/4:ptr[0x1f60]:{0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x120*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32[-100..100], 0x12c:f32[-100..100], 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}, 0x148:u32{=0,1}, 0x1ed4:i32{=0,1}, 0x1f34:f32[-10..10], 0x1f38:f32[-10..10], 0x1f44:i32[-5..100], 0x1f4c:i32[1..100]}, 0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=1,2,4}, 0x009ed5bc:i32{=1,2,4}}; comfail=off")
