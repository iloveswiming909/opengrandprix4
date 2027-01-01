#include <gp4/gp4.h>

#pragma pack(push, 1)
struct MenuAction_005d1810 {
    uint8_t Unknown00[0x10];
    int32_t Kind10;
    uint8_t Unknown14[0x64];
    uint8_t Negate78;
};
#pragma pack(pop)

// Classifies an action record for the walker 0x005d1e30: 1 or 2 for an "if" (kind 0x10) whose condition
// (0x005d13e0, inverted by the flag at +0x78) holds or fails, 3 for "else" (0x11), 4 for "end" (0x12), 5 or 6
// for "else if" (0x13), 0 for any other kind. Callers read edx: the condition's, with the flag in dl where the
// original loads it there.
// FUNCTION: GP4 0x005d1810
void __cdecl FUN_005d1810(gp4::Regs* r) {
    const MenuAction_005d1810* self = reinterpret_cast<const MenuAction_005d1810*>(r->ecx);
    switch (self->Kind10) {
    case 0x10:
    case 0x13: {
        gp4::Regs c = *r;
        gp4::call_regs(0x005d13e0, c);
        const uint32_t first = self->Kind10 == 0x10 ? 1 : 5;
        const uint8_t negate = self->Negate78;
        r->edx = c.edx;
        if (static_cast<uint8_t>(c.eax) != 0) {
            r->edx = (c.edx & 0xffffff00u) | negate;
            r->eax = first + (negate != 0 ? 1 : 0);
        } else {
            r->eax = first + (negate != 0 ? 0 : 1);
        }
        break;
    }
    case 0x11:
        r->eax = 3;
        break;
    case 0x12:
        r->eax = 4;
        break;
    default:
        r->eax = 0;
        break;
    }
}
GP4_IMPL(0x005d1810, FUN_005d1810, "regs(ecx:ptr[0x100]:{0x10:u32{=0x10,0x10,0x10,0x11,0x12,0x13,0x13,0x13,0x14,0}, 0x60:u32{=1,1,2,3,4,5}, 0x64:i32{=1,2}, 0x68:i32{=0,1,-1,2}, 0x6c:i32{=0,1,-1,2}, 0x70:u8{=0,1,2}, 0x74:i32{=0,0,1,2}, 0x78:u8{=0,1}}, edx:u32) -> (eax, edx); gfields={0x00b471c4:ptr[0x40]:{0x14*2/4:ptr[0x40]:{0:u32{=0x005fa374,0x005fa3e8,0x005fa45c,0x005fa4d0,0x005fa544,0x005fa5b8,0x005fa62c}, 4:u32{=1,2,4,5,1,2,3,0,6}, 0x18:i32{=0,1,-1,2}, 0x20:i32{=0,1,-1,2}, 0x24:i32{=0,1,-1,2}}}}")
