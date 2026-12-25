#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d38b0_Item { uint8_t Unknown00[0x5e4]; };
struct Unknown_005d38b0 {
    uint8_t Unknown00[0x7c];
    uint32_t Field7c;
    uint8_t Unknown80[0x60];
    uint8_t FlagE0;
    uint8_t UnknownE1[0x6a7];
    int32_t Field788;
    int32_t Current78c;
    uint8_t Unknown790[8];
    Unknown_005d38b0_Item* Items798;
    uint8_t Unknown79c[4];
    int32_t Count7a0;
    uint8_t Unknown7a4[0x70];
    uint32_t Field814;
};
#pragma pack(pop)

#define DAT_00b47630 GP4_GLOBAL(uint32_t, 0x00b47630)

// Steps the current item of a widget list down (1) or up (2) and moves the highlight to it.
// al is 1 unless a direction was handled; the upper bits of eax are whatever was last there.
// FUNCTION: GP4 0x005d38b0
void __cdecl FUN_005d38b0(gp4::Regs* r, int32_t direction) {
    Unknown_005d38b0* self = reinterpret_cast<Unknown_005d38b0*>(r->ecx);
    uint8_t result = 1;
    if (self->FlagE0 != 0) {
        gp4::Regs call = *r;
        if (self->Current78c == -1) {
            int32_t start = self->Field788;
            self->Current78c = start;
            call.eax = start * 377;
            call.edx = start * 47;
            call.ecx = reinterpret_cast<uint32_t>(&self->Items798[start]);
            const uint32_t show[1] = { DAT_00b47630 };
            gp4::call_regs_stdcall(0x005d27c0, call, show);
            start = self->Current78c;
            call.ecx = reinterpret_cast<uint32_t>(&self->Items798[start]);
            call.edx = start * 377;
            call.eax = reinterpret_cast<uint32_t>(self->Items798);
            const uint32_t text[1] = { self->Field7c };
            gp4::call_regs_stdcall(0x005c8d10, call, text);
            r->ecx = call.ecx;
        }
        int32_t index = self->Current78c;
        if (direction == 1) {
            if (--index < 0) index = 0;
            result = 0;
        } else if (direction == 2) {
            const int32_t count = self->Count7a0;
            if (++index >= count) index = count - 1;
            result = 0;
        }
        const int32_t current = self->Current78c;
        r->eax = current;
        if (index != current) {
            if (current != -1) {
                call.eax = current * 377;
                call.edx = current * 47;
                call.ecx = reinterpret_cast<uint32_t>(&self->Items798[current]);
                const uint32_t hide[1] = { self->Field814 };
                gp4::call_regs_stdcall(0x005d27c0, call, hide);
            }
            self->Current78c = index;
            call.eax = index * 47;
            call.edx = reinterpret_cast<uint32_t>(self->Items798);
            call.ecx = reinterpret_cast<uint32_t>(&self->Items798[index]);
            const uint32_t text[1] = { self->Field7c };
            gp4::call_regs_stdcall(0x005c8d10, call, text);
            const uint32_t show[1] = { DAT_00b47630 };
            const int32_t now = self->Current78c;
            call.edx = now * 377;
            call.eax = reinterpret_cast<uint32_t>(self->Items798);
            call.ecx = reinterpret_cast<uint32_t>(&self->Items798[now]);
            gp4::call_regs_stdcall(0x005d27c0, call, show);
            r->eax = call.eax;
            r->ecx = call.ecx;
        }
    }
    r->eax = (r->eax & 0xffffff00u) | result;
}
GP4_IMPL(0x005d38b0, FUN_005d38b0, "regs(eax:u32, ecx:ptr[0x820]:{*bytes, 0xe0:u8{=0,1}, 0x788:i32{=0,1,2}, 0x78c:i32{=0xffffffff,0,1,2}, 0x798:ptr[0x1800]:{0*4/0x5e4:ptr[0x40]:{0x20:u32{=0x005a8350}, 0x38:u32{=0x005a82a0}}}, 0x7a0:i32{=1,2,3}}, arg0:i32{0,1,2}) -> (eax, ecx); pop=4")
