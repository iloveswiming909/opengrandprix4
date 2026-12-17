// lead retry (ckpt6): block 0x5aa63b is dead (specs/coverage_exempt.json)
#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_005aa600 {
    uint8_t Unknown00[0x1c];
    const uint32_t* const* Sound1c;
    uint8_t Unknown20[0x1b];
    uint8_t Flag3b;
    uint8_t Unknown3c[0x18];
    int16_t Id54;
    uint8_t Unknown56;
};
#pragma pack(pop)

// If the flag at +0x3b is 1, forwards the id at +0x54 to the sound object's slot 0x3c. Otherwise calls
// 0x005aaf70; returns 0x1771 when that fails with no id set, 1 when no id is set, else passes the id to the
// sound object's slot 0x80 and clears the id (0xffff) and the byte at +0x56. Callers read eax, ecx and edx
// as the slot or helper left them.
// FUNCTION: GP4 0x005aa600
void __cdecl FUN_005aa600(gp4::Regs* r) {
    Object_005aa600* self = reinterpret_cast<Object_005aa600*>(r->ecx);
    if (self->Flag3b == 1) {
        gp4::Regs c = {};
        c.ecx = reinterpret_cast<uint32_t>(self->Sound1c);
        c.eax = reinterpret_cast<uint32_t>(*self->Sound1c);
        c.edx = (r->edx & 0xffff0000u) | (uint16_t)self->Id54;
        const uint32_t args[1] = {c.edx};
        gp4::call_regs_stdcall((*self->Sound1c)[0x3c / 4], c, args);
        r->eax = c.eax;
        r->ecx = c.ecx;
        r->edx = c.edx;
        return;
    }
    gp4::Regs h = {};
    h.eax = r->eax;
    h.edx = r->edx;
    h.ecx = r->ecx;
    gp4::call_regs(0x005aaf70, h);
    if ((uint8_t)h.eax == 0 && self->Id54 == -1) {
        r->eax = 0x1771;
        r->ecx = h.ecx;
        r->edx = h.edx;
        return;
    }
    if (self->Id54 == -1) {
        r->eax = 1;
        r->ecx = h.ecx;
        r->edx = h.edx;
        return;
    }
    gp4::Regs c = {};
    c.ecx = reinterpret_cast<uint32_t>(self->Sound1c);
    c.edx = reinterpret_cast<uint32_t>(*self->Sound1c);
    c.eax = (h.eax & 0xffff0000u) | (uint16_t)self->Id54;
    const uint32_t args[1] = {c.eax};
    gp4::call_regs_stdcall((*self->Sound1c)[0x80 / 4], c, args);
    self->Id54 = -1;
    self->Unknown56 = 0;
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x005aa600, FUN_005aa600, "regs(eax:u32, edx:u32, ecx:ptr[0x60]:{0x1c:ptr[0x40]:{0*4/4:ptr[0x100]:{0x3c:u32{=0x005a82b0}, 0x2c:u32{=0x005a82b0,0x005a8270}, 0x78:u32{=0x005a82b0,0x005a8270}, 0x80:u32{=0x005a82b0}}}, 0x3b:u8{=0,1}, 0x54:u16{=0xffff,1,2}, 0x56:u8{=0,1}}) -> (eax, ecx, edx)")
