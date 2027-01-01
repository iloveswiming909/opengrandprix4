#include <gp4/gp4.h>
#include <gp4/flags.h>
#include <gp4/types/Class_005fa228.h>

static inline uint32_t Bits(float& f) { return *reinterpret_cast<uint32_t*>(&f); }

// Sets the element's left/top (+0x84/+0x88) from the two float arguments (and, when the
// byte flag is set, the pair at +0x64/+0x68 in field_54), stores them into the members
// at +0x128 (0x005cd400) and +0x260 (0x005bc6e0), then runs the layout passes
// 0x005c6580, 0x005c69b0 (0 then 1) and the +0x104 list walk 0x005c5410, whose
// registers and flags are left as this routine's result. ebx/esi/edi are restored
// (pushed on entry), as on the original.
// FUNCTION: GP4 0x005c5460
void __cdecl FUN_005c5460(gp4::Regs* r, float left, float top, int32_t update) {
    Class_005fa228* self = reinterpret_cast<Class_005fa228*>(static_cast<uintptr_t>(r->ecx));
    const uint32_t selfAddr = r->ecx;

    gp4::Regs c = *r;
    c.eax = (c.eax & 0xffffff00u) | (uint32_t)(update & 0xff);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8((uint32_t)(update & 0xff)));
    c.esi = selfAddr;
    if ((update & 0xff) != 0) {
        self->field_54[4] = Bits(left);
        self->field_54[5] = Bits(top);
        c.eax = Bits(left);
        c.ecx = Bits(top);
    }
    c.eax = Bits(top);
    c.edx = Bits(left);
    c.edi = c.eax;
    c.ebx = c.edx;
    self->field_84 = left;
    self->field_88 = top;

    const uint32_t xy[2] = {Bits(left), Bits(top)};
    c.ecx = selfAddr + 0x128u;
    gp4::call_regs_stdcall(0x005cd400, c, xy);
    const uint32_t xy2[2] = {c.ebx, c.edi};
    c.ecx = c.esi + 0x260u;
    gp4::call_regs_stdcall(0x005bc6e0, c, xy2);
    c.ecx = c.esi;
    gp4::call_regs(0x005c6580, c);
    c.ecx = c.esi;
    const uint32_t which0[1] = {0u};
    gp4::call_regs_stdcall(0x005c69b0, c, which0);
    c.ecx = c.esi;
    const uint32_t which1[1] = {1u};
    gp4::call_regs_stdcall(0x005c69b0, c, which1);
    c.ecx = c.esi;
    gp4::call_regs(0x005c5410, c);

    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->ebp = c.ebp;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
#define F_ "f32{=0.0,0.25,0.5,1.0,-1.0,2.0,3.0}"
#define L_ "i32[-1..3]"
GP4_IMPL(0x005c5460, FUN_005c5460, "regs(eax:u32, ebx:u32, ecx:ptr[0x3e0]:{*bytes, 0x7c:u32[0..3], 0x84:f32{=0.5,10.0,100.0}, 0x88:f32{=0.25,20.0}, 0x8c:f32{=100.0,64.0,3.0}, 0x90:f32{=100.0,48.0,7.0}, 0xf8:u32{=1,2}, 0x104:nptr[0x50]:{0x3c:nptr[0x50]:{0x3c:u32{=0}}}, 0x114:u8{=0,1}, 0x168:nptr[16]:com=IDirect3DVertexBuffer8, 0x170:f32[-100..100], 0x174:f32[-100..100], 0x178:i32{=0,1,2}, 0x17c:i32{=0,1,2}, 0x180:u32{0,0xff000000,0xffffffff}, 0x184:nptr[0x10]:f32, 0x188:f32{=0.25,0.5,1.0}, 0x18c:f32{=0.25,0.5,1.0}, 0x190:u32{=0,64,128,512}, 0x1a8:" L_ ", 0x1bc:f32{=0.0,1.0,3.0,-7.0}, 0x1c0:f32{=0.0,1.0,3.0,-7.0}, 0x1c8:ptr[16]:com=IDirect3DVertexBuffer8, 0x1d4:" L_ ", 0x1e8:f32{=0.0,1.0,3.0,-7.0}, 0x1ec:f32{=0.0,1.0,3.0,-7.0}, 0x1f4:ptr[16]:com=IDirect3DVertexBuffer8, 0x200:" L_ ", 0x214:f32{=0.0,1.0,3.0,-7.0}, 0x218:f32{=0.0,1.0,3.0,-7.0}, 0x220:ptr[16]:com=IDirect3DVertexBuffer8, 0x22c:" L_ ", 0x240:f32{=0.0,1.0,3.0,-7.0}, 0x244:f32{=0.0,1.0,3.0,-7.0}, 0x24c:ptr[16]:com=IDirect3DVertexBuffer8, 0x25c:u32, 0x28c:u32{=0}, 0x290:u32{=0}, 0x294:f32{=8.0,4.0}, 0x298:f32{=0.0,1.0}, 0x2a4:f32{=10.0,3.0}, 0x2ac:f32{=0.75,1.0,2.0}, 0x2b0:f32{=-1.0,0.1,0.3}, 0x2b4:f32{=1.0,3.0}, 0x2b8:f32{=0.75,1.0,2.0}, 0x2bc:f32{=-1.0,0.1,0.3}, 0x2c0:f32{=1.0,3.0}, 0x2c4:" F_ ", 0x2c8:" F_ ", 0x2cc:" F_ ", 0x2d0:" F_ ", 0x2d4:" F_ ", 0x2d8:" F_ ", 0x2dc:" F_ ", 0x2e0:" F_ ", 0x384:u32{=1,2}, 0x388:i32[0..2], 0x38c:i32[0..2], 0x3c4:i32{=0,1,2}, 0x3cc:u8{=1}, 0x3d0:f32{=1.0,2.0,3.0}, 0x3d8:f32{=1.0,2.0,3.0}}, edx:u32, esi:u32, ebp:u32, edi:u32, arg0:f32[-100..100], arg1:f32[-100..100], arg2:i32{=0,1}) -> (eax, ebx, ecx, edx, ebp, esi, edi, cf, pf, af, zf, sf, of); pop=12; globals=layout=d3ddev_00b2e808+viewstack_00b475c8+rscache_00b2dd20+fontmgr_00b2ec28+fontstyles_00b36ab8; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=1,2,4}, 0x009ed5bc:i32{=1,2,4}, 0x00b3d530:ptr[0x200]:{0x110:u8{=0}}, 0x00b3d534:ptr[0x200]:{0x110:u8{=0}}}; comfail=off")
