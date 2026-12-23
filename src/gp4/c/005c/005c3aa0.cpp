#include <gp4/gp4.h>
#include <gp4/x87.h>

static __declspec(noinline) float ReadClock(gp4::Regs* c) {
    c->ecx = 0x00b47724u;
    c->st_in = 0;
    c->st_out = 1;
    gp4::call_regs(0x005d92a0, *c);
    return 0.0f;
}

// FUNCTION: GP4 0x005c3aa0
void __cdecl FUN_005c3aa0(gp4::Regs* r, int32_t arg0, int32_t arg1) {
    uint8_t* self = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ecx));
    gp4::Regs c = *r;
    uint8_t result = 0;
    c.eax = (c.eax & 0xffffff00u) | self[8];
    c.edi = r->ecx;
    if (self[8] != 0) {
        ReadClock(&c);
        *reinterpret_cast<float*>(self + 4) = gp4::x87::narrow_f32(gp4::x87::out_st(c, 0));
        self[8] = 0;
    }
    ReadClock(&c);
    const float delta = gp4::x87::narrow_f32(gp4::x87::out_st(c, 0) -
                                             gp4::x87::ext_f32(*reinterpret_cast<float*>(self + 4)));
    c.st_out = 0;
    uint32_t node = *reinterpret_cast<uint32_t*>(self + 0x10);
    while (node != 0) {
        uint32_t args[3];
        args[0] = *reinterpret_cast<const uint32_t*>(&delta);
        args[1] = static_cast<uint32_t>(arg0);
        args[2] = static_cast<uint32_t>(arg1);
        c.eax = static_cast<uint32_t>(arg1);
        c.ecx = node;
        c.esi = node;
        gp4::call_regs_stdcall(0x005c2b80, c, args);
        node = *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(node + 0xe8));
    }
    const uint32_t status = gp4::x87::fcom(gp4::x87::ext_f32(delta),
                                           gp4::x87::ext_f32(*reinterpret_cast<float*>(self + 0xc)));
    if (status & 0x100u) {
        r->eax = (c.eax & 0xffff0000u) | (status & 0xff00u) | result;
        r->edx = c.edx;
        return;
    }
    const int32_t mode = *reinterpret_cast<int32_t*>(self + 0x1c);
    if (mode == 0) {
        self[8] = 1;
        self[0x14] = 1;
        result = 1;
    } else if (mode == 1) {
        ReadClock(&c);
        *reinterpret_cast<float*>(self + 4) = gp4::x87::narrow_f32(gp4::x87::out_st(c, 0));
    }
    for (uint32_t n = *reinterpret_cast<uint32_t*>(self + 0x10); n != 0;
         n = *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(n + 0xe8)))
        *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(n + 0x18)) = 0;
    r->eax = result;
    r->edx = c.edx;
}
GP4_IMPL(0x005c3aa0, FUN_005c3aa0, "regs(ecx:ptr[0x100]:{*bytes, 4:f32{=0.0,1.5,100.0}, 8:u8{=0,1}, 0xc:f32{=0.0,-1000000000.0,1000000000.0}, 0x10:nptr[0x100]:{*bytes, 0xe8:nptr[0x100]:{*bytes, 0xe8:u32{=0}}}, 0x1c:u32{=0,1,2}}, edx:u32, eax:u32, arg0:i32, arg1:i32{0,1}) -> (eax, edx); pop=8; globals=fuzz:i32")
