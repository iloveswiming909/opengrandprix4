#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c8f50 {
    uint8_t* Elements00;  // array of 0x5e4-byte elements
    uint32_t Unknown04;
    int32_t Current08;
    uint32_t Unknown0c;
    int32_t Count10;
    uint32_t Unknown14[2];
    uint32_t* Values1c;
    uint32_t Value20;
    uint32_t Value24;
};
#pragma pack(pop)

// Switches the current element (+8) to `index`: runs 0x005c8d10 / 0x005d27c0 on the old element, runs
// 0x005c8d10 on the new one (and 0x005d27c0 with the global 0x00b47630 if set) when index is in range,
// then stores index as current when it is below the count. Callers read ecx afterwards: it is threaded
// through the callees.
// FUNCTION: GP4 0x005c8f50
void __cdecl FUN_005c8f50(gp4::Regs* r, int32_t index) {
    Unknown_005c8f50* self = reinterpret_cast<Unknown_005c8f50*>(r->ecx);
    gp4::Regs c = *r;
    if (self->Current08 != -1) {
        uint8_t* old = self->Elements00 + self->Current08 * 0x5e4;
        {
            const uint32_t a[1] = {self->Values1c[self->Current08]};
            c.ecx = reinterpret_cast<uint32_t>(old);
            gp4::call_regs_stdcall(0x005c8d10, c, a);
        }
        {
            old = self->Elements00 + self->Current08 * 0x5e4;
            const uint32_t a[1] = {self->Value24};
            c.ecx = reinterpret_cast<uint32_t>(old);
            gp4::call_regs_stdcall(0x005d27c0, c, a);
        }
    }
    if (index != -1 && index < self->Count10) {
        uint8_t* elem = self->Elements00 + index * 0x5e4;
        {
            const uint32_t a[1] = {self->Value20};
            c.ecx = reinterpret_cast<uint32_t>(elem);
            gp4::call_regs_stdcall(0x005c8d10, c, a);
        }
        if (GP4_GLOBAL(uint32_t, 0x00b47630) != 0) {
            const uint32_t a[1] = {GP4_GLOBAL(uint32_t, 0x00b47630)};
            c.ecx = reinterpret_cast<uint32_t>(self->Elements00 + index * 0x5e4);
            gp4::call_regs_stdcall(0x005d27c0, c, a);
        }
    }
    if (index < self->Count10) {
        self->Current08 = index;
    }
    r->ecx = c.ecx;
}
GP4_IMPL(0x005c8f50, FUN_005c8f50, "regs(ecx:ptr[0x40]:{0:ptr[0x1800]:{0*4/0x5e4:ptr[0x80]:{0x20:u32{=0x005a8350},0x38:u32{=0x005a82a0}}}, 8:i32[-1..3], 0x10:i32[0..4], 0x1c:ptr[0x20]:i32[0..3]}, arg0:i32[-1..4]) -> (ecx); pop=4; gfields={0x00b47630:u32{=0,5}}")
