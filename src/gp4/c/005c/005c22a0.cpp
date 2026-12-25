#include <gp4/gp4.h>
#include <gp4/x87.h>

// Keeps the child rectangle (+0x1c) inside the parent gadget (index +0x44): moves it with 0x005d8a70 and
// refreshes with 0x005d8cd0 when it starts above 0 or ends past the parent's height.
// FUNCTION: GP4 0x005c22a0
void __cdecl FUN_005c22a0(gp4::Regs* r) {
    using namespace gp4::x87;
    uint8_t* self = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ecx));
    uint8_t* child = GP4_FIELD(uint8_t*, self, 0x1c);
    if (child == 0) return;
    gp4::Regs c = *r;
    int32_t index = GP4_FIELD(int32_t, self, 0x44);
    uint8_t* parent = GP4_ARRAY(uint8_t*, 0x00b3d52c)[index];
    uint32_t status = fcom(ext_f32(GP4_FIELD(float, parent, 0x114)) + ext_f32(GP4_FIELD(float, child, 0x88)),
                           ext_f32(GP4_GLOBAL(float, 0x005fa0c4)));
    c.eax = (static_cast<uint32_t>(index) & 0xffff0000u) | status;
    c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(parent));
    c.edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(child));
    if ((status & 0x100u) != 0) {
        const float move = narrow_f32(fchs(ext_f32(GP4_FIELD(float, child, 0x88))));
        const uint32_t args[3] = {0, *reinterpret_cast<const uint32_t*>(&move), 0};
        gp4::call_regs_stdcall(0x005d8a70, c, args);
        c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
            GP4_ARRAY(uint8_t*, 0x00b3d52c)[GP4_FIELD(int32_t, self, 0x44)]));
        gp4::call_regs(0x005d8cd0, c);
    }
    index = GP4_FIELD(int32_t, self, 0x44);
    parent = GP4_ARRAY(uint8_t*, 0x00b3d52c)[index];
    child = GP4_FIELD(uint8_t*, self, 0x1c);
    status = fcom(ext_f32(GP4_FIELD(float, parent, 0x114)) + ext_f32(GP4_FIELD(float, child, 0x90))
                      + ext_f32(GP4_FIELD(float, child, 0x88)),
                  ext_f32(GP4_FIELD(float, parent, 0x90)));
    c.eax = (c.eax & 0xffff0000u) | status;
    c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(parent));
    c.edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(child));
    if ((status & 0x4100u) == 0) {
        const float move = narrow_f32(ext_f32(GP4_FIELD(float, parent, 0x90))
            - (ext_f32(GP4_FIELD(float, child, 0x90)) + ext_f32(GP4_FIELD(float, child, 0x88))));
        const uint32_t args[3] = {0, *reinterpret_cast<const uint32_t*>(&move), 0};
        gp4::call_regs_stdcall(0x005d8a70, c, args);
        c.eax = static_cast<uint32_t>(GP4_FIELD(int32_t, self, 0x44));
        c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(uint8_t*, 0x00b3d52c)[c.eax]));
        gp4::call_regs(0x005d8cd0, c);
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
}
GP4_IMPL(0x005c22a0, FUN_005c22a0, "regs(eax:u32, ecx:ptr[0x100]:{0x1c:nptr[0x100]:{0x88:f32{=-50.0,-1.0,0.0,5.0,40.0}, 0x90:f32{=0.0,10.0,60.0,200.0}}, 0x44:u32{=1,2}}) -> (eax, ecx); gfields={0x00b3d52c*4/4:ptr[0x400]:{0x90:f32{=0.0,50.0,100.0}, 0x110:i32{=0,1065353216}, 0x114:f32{=-20.0,0.0,1.0,30.0}, 0xe0*4/4:nptr[0x200]:{0x168:i32[0..3], 0x170:i32{=0,1}, 0x1b4:i32{=0,1065353216}, 0x1b8:i32{=0,1065353216}, 0x1bc:i32{=0,1065353216}, 0x198:i32{=0,1}, 0x19c:i32{=0,1}}, 0xe4*4/4:nptr[0x200]:{0x168:i32[0..3], 0x170:i32{=0,1}, 0x1b4:i32{=0,1065353216}, 0x1b8:i32{=0,1065353216}, 0x1bc:i32{=0,1065353216}, 0x198:i32{=0,1}, 0x19c:i32{=0,1}}}}")
