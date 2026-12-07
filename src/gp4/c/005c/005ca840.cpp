#include <gp4/gp4.h>
#include <gp4/flags.h>

#pragma pack(push, 1)
struct Unknown_005ca840 {
    uint8_t Unknown00[0x28];
    uint32_t Value28;
    uint8_t Unknown2c[0x174 - 0x2c];
    uint8_t Flag174;
    uint8_t Flag175;
    uint8_t Unknown176[0x180 - 0x176];
    const uint32_t* Vptr180;
};
#pragma pack(pop)

// When the flag at +0x174 is set, calls virtual method +0x50 of the sub-object at +0x180 and copies +0x28 to
// the global 0x00b4764c. Always sets the flag at +0x175 and leaves al = 0 (upper eax bits are the callee's / caller's).
// FUNCTION: GP4 0x005ca840
void __cdecl FUN_005ca840(gp4::Regs* r) {
    auto* self = reinterpret_cast<Unknown_005ca840*>(r->ecx);
    uint32_t eax = r->eax;
    if (self->Flag174 != 0) {
        gp4::Regs c = *r;
        eax = reinterpret_cast<uint32_t>(self->Vptr180);
        c.eax = eax;
        c.ecx = reinterpret_cast<uint32_t>(self) + 0x180;
        gp4::call_regs(self->Vptr180[0x50 / 4], c);
        eax = c.eax;
        r->edx = c.edx;
        r->ecx = self->Value28;
        GP4_GLOBAL(uint32_t, 0x00b4764c) = r->ecx;
    }
    self->Flag175 = 1;
    r->eax = eax & 0xffffff00u;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(0));
}
GP4_IMPL(0x005ca840, FUN_005ca840, "regs(ecx:ptr[0x200]:{0x174:u8{=0,1,2}, 0x180:ptr[0x60]:{0x50:u32{=0x005cb680}}}, eax:u32, edx:u32) -> (eax, ecx, edx)")
