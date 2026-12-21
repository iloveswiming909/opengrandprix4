#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d1fa0 {
    uint8_t Unknown00[8];
    uint8_t Value08;
    uint8_t Flag09;
    uint8_t Flag0a;
    uint8_t Unknown0b;
    uint32_t Head0c;
};
#pragma pack(pop)

// Stores the two byte arguments at +9 and +0xa, then calls 0x005d1e30 on the head (+0xc) and on each result until
// it returns 0. eax is the byte at +8; ecx and edx are what the last call left (or the caller's when it did not run).
// FUNCTION: GP4 0x005d1fa0
void __cdecl FUN_005d1fa0(gp4::Regs* r, int32_t arg0, int32_t arg1) {
    Unknown_005d1fa0* self = reinterpret_cast<Unknown_005d1fa0*>(r->ecx);
    self->Flag09 = static_cast<uint8_t>(arg1);
    uint32_t node = self->Head0c;
    self->Flag0a = static_cast<uint8_t>(arg0);
    while (node != 0) {
        gp4::Regs c = *r;
        c.ecx = reinterpret_cast<uint32_t>(self);
        const uint32_t args[4] = {node, 1u, static_cast<uint32_t>(arg0), static_cast<uint32_t>(arg1)};
        gp4::call_regs_stdcall(0x005d1e30, c, args);
        r->ecx = c.ecx;
        r->edx = c.edx;
        node = c.eax;
    }
    r->eax = (node & 0xffffff00u) | self->Value08;
}
GP4_IMPL(0x005d1fa0, FUN_005d1fa0, "regs(ecx:ptr[0x40]:{0xc:nptr[0x100]:{0x8:u32{=0}, 0x10:u32{=0x10,0x11,0x12,0x13,0x16}, 0x1c:u32{=0,1}, 0x79:u8{=0,1}}}, eax:u32, edx:u32, arg0:i32{=0,1}, arg1:i32{=0,1}) -> (eax, ecx, edx); pop=8")
