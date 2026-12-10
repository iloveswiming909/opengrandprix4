#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005aaf70 {
    uint8_t Unknown00[0x1c];
    uint32_t** Device1c;
    uint8_t Unknown20[0x1b];
    uint8_t Flag3b;
    uint8_t Unknown3c[0x18];
    uint16_t Id54;
    uint8_t Active56;
};
#pragma pack(pop)

static inline uint32_t parityFlag(uint32_t value) {
    value &= 0xffu;
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return (value & 1u) == 0u ? 4u : 0u;
}

// Flags of `cmp a, b` on an operand of `bits` width.
static inline uint32_t cmpFlags(uint32_t a, uint32_t b, uint32_t bits) {
    const uint32_t mask = bits == 8 ? 0xffu : 0xffffu;
    const uint32_t sign = bits == 8 ? 0x80u : 0x8000u;
    a &= mask;
    b &= mask;
    const uint32_t res = (a - b) & mask;
    return (a < b ? 1u : 0u) | parityFlag(res) | ((a ^ b ^ res) & 0x10u) | (res == 0u ? 0x40u : 0u)
        | ((res & sign) != 0u ? 0x80u : 0u) | (((a ^ b) & (a ^ res) & sign) != 0u ? 0x800u : 0u);
}

// Flags of `test al, al`.
static inline uint32_t testFlags(uint32_t al) {
    al &= 0xffu;
    return parityFlag(al) | (al == 0u ? 0x40u : 0u) | ((al & 0x80u) != 0u ? 0x80u : 0u);
}

// Polls the object's handle (+0x54, 0xffff = none): while the active flag (+0x56) is 1 it asks the
// device at +0x1c (vtable slot 0x2c when +0x3b is 1, else slot 0x78) and, when that answers 0,
// clears the flag and calls slot 0x80 with the handle. Returns the flag in al; the upper bits of
// eax and the flags are what the last writer left (hidden input eax, vtable-call results).
// FUNCTION: GP4 0x005aaf70
void __cdecl FUN_005aaf70(gp4::Regs* r) {
    Unknown_005aaf70* self = reinterpret_cast<Unknown_005aaf70*>(static_cast<uintptr_t>(r->ecx));
    uint32_t eax = r->eax;
    if (self->Id54 == 0xffffu) {
        r->eax = (eax & 0xffff0000u) | 0xff00u;
        r->eflags = cmpFlags(0xffffu, 0xffffu, 16);
        return;
    }
    eax = (eax & 0xffff0000u) | self->Id54;
    uint32_t flags = cmpFlags(self->Active56, 1, 8);
    r->ecx = (r->ecx & 0xffffff00u) | 1u;
    r->edx = (r->edx & 0xffffff00u) | self->Active56;
    if (self->Active56 == 1) {
        uint32_t* vtbl = *self->Device1c;
        gp4::Regs c = {};
        c.ecx = reinterpret_cast<uintptr_t>(self->Device1c);
        c.edx = reinterpret_cast<uintptr_t>(vtbl);
        const uint32_t args1[1] = {eax};
        gp4::call_regs_stdcall(self->Flag3b == 1 ? vtbl[0x2c / 4] : vtbl[0x78 / 4], c, args1);
        eax = c.eax;
        r->ecx = c.ecx;
        r->edx = c.edx;
        flags = testFlags(eax);
        if ((eax & 0xffu) == 0u) {
            self->Active56 = static_cast<uint8_t>(eax);
            c.ecx = reinterpret_cast<uintptr_t>(self->Device1c);
            c.edx = (c.edx & 0xffff0000u) | self->Id54;
            const uint32_t args2[1] = {c.edx};
            gp4::call_regs_stdcall((*self->Device1c)[0x80 / 4], c, args2);
            eax = c.eax;
            flags = c.eflags;
            r->ecx = c.ecx;
            r->edx = c.edx;
        }
    }
    r->eax = (eax & 0xffffff00u) | self->Active56;
    r->eflags = flags;
}
GP4_IMPL(0x005aaf70, FUN_005aaf70, "regs(eax:u32, edx:u32, ecx:ptr[0x60]:{0x1c:ptr[0x40]:{0*4/4:ptr[0x100]:{0x2c:u32{=0x005a82b0,0x005a8270}, 0x78:u32{=0x005a82b0,0x005a8270}, 0x80:u32{=0x005a82b0}}}, 0x3b:u8{=0,1}, 0x54:u16{=0xffff,1,2}, 0x56:u8{=0,1}}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of)")
