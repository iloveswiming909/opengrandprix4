#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d4f80_Obj { uint32_t* Vtable00; };
struct Unknown_004d4f80 {
    uint32_t Vptr00;
    uint8_t Unknown04[0xa];
    uint8_t Byte0e;
    uint8_t Unknown0f[0x131 - 0xf];
    uint8_t Flag131;
    uint8_t Unknown132[0x14c - 0x132];
    Unknown_004d4f80_Obj* Obj14c;
};
#pragma pack(pop)

// Resets the vptr, then when the object at +0x14c exists notifies 0x005a9d70 with the byte at +0xe and, when
// the flag at +0x131 is 1, calls its slot +0x74 and then its deleting destructor (slot +0x18, argument 1).
// Callers read ecx and edx afterwards, so the register file is carried through every call.
// FUNCTION: GP4 0x004d4f80
void __cdecl FUN_004d4f80(gp4::Regs* r) {
    Unknown_004d4f80* self = reinterpret_cast<Unknown_004d4f80*>(r->ecx);
    self->Vptr00 = 0x005f0f48;
    r->ecx = reinterpret_cast<uint32_t>(self->Obj14c);
    if (self->Obj14c != nullptr) {
        r->eax = (r->eax & 0xffffff00u) | self->Byte0e;
        const uint32_t a1[1] = {r->eax};
        gp4::call_regs_stdcall(0x005a9d70, *r, a1);
        if (self->Flag131 == 1) {
            Unknown_004d4f80_Obj* o = self->Obj14c;
            r->ecx = reinterpret_cast<uint32_t>(o);
            r->edx = o->Vtable00[0];
            gp4::call_regs(o->Vtable00[0x74 / 4], *r);
            o = self->Obj14c;
            r->ecx = reinterpret_cast<uint32_t>(o);
            if (o != nullptr) {
                r->eax = o->Vtable00[0];
                const uint32_t one[1] = {1};
                gp4::call_regs_stdcall(o->Vtable00[0x18 / 4], *r, one);
            }
        }
    }
}
GP4_IMPL(0x004d4f80, FUN_004d4f80, "regs(ecx:ptr[0x160]:{0xe:u8, 0x131:u8{=0,1}, 0x14c:nptr[0x80]:{0:ptr[0x80]:{0x18:u32{=0x0046b3c0}, 0x74:u32{=0x005cb680}}}}, eax:u32, edx:u32) -> (ecx, edx)")
