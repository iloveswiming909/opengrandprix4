#include <gp4/gp4.h>
#include <gp4/x87.h>

struct SoundBufferObj_00468790;
struct SoundBufferVtbl_00468790 {
    uint8_t pad00[0x60];
    void(__stdcall* Slot60)(SoundBufferObj_00468790* self, uint32_t value);
    void(__stdcall* Slot64)(SoundBufferObj_00468790* self, uint32_t value);
};
struct SoundBufferObj_00468790 {
    const SoundBufferVtbl_00468790* vtbl;
};

#pragma pack(push, 1)
struct Unknown_00468790 {
    uint8_t Unknown00[0x130];
    SoundBufferObj_00468790* Buffer130;
    uint8_t Unknown134[0x14];
    uint32_t Current148;
    uint32_t Mode14c;
    float Scale150;
    uint32_t Max154;
    uint32_t Min158;
};
#pragma pack(pop)

// Scales the unsigned maximum (+0x154) by `scale`, converts it with __ftol (0x005daabc), passes the
// result to slot 0x64 (mode 1) or slot 0x60 (other non-zero modes) of the object at +0x130, and
// stores the value clamped into [min +0x158, max +0x154] at +0x148 (divided by 3 in mode 1).
// FUNCTION: GP4 0x00468790
void __fastcall FUN_00468790(Unknown_00468790* self, void* /*edx*/, float scale) {
    using namespace gp4::x87;
    if (self->Mode14c == 0)
        return;
    self->Scale150 = scale;
    gp4::Regs c = {};
    c.st_in = 1;
    set_in_st(c, 0, ext_i64((int64_t)(uint32_t)self->Max154) * ext_f32(scale));
    gp4::call_regs(0x005daabc, c);
    uint32_t v = c.eax;
    if (self->Mode14c == 1) {
        self->Buffer130->vtbl->Slot64(self->Buffer130, v);
        uint32_t hi = self->Min158 > v ? self->Min158 : v;
        if (self->Max154 < hi)
            self->Current148 = self->Max154 / 3;
        else
            self->Current148 = hi / 3;
    } else {
        self->Buffer130->vtbl->Slot60(self->Buffer130, v);
        uint32_t hi = self->Min158 > v ? self->Min158 : v;
        if (self->Max154 < hi)
            self->Current148 = self->Max154;
        else
            self->Current148 = hi;
    }
}
GP4_IMPL(0x00468790, FUN_00468790, "thiscall(ptr[0x170]:{0x130:ptr[0x10]:{0:ptr[0x70]:{0x60:u32{=0x005a82a0}, 0x64:u32{=0x005a82a0}}}, 0x14c:u32{=0,1,2}, 0x150:f32[0..2], 0x154:u32, 0x158:u32}, f32[0..2]) -> void")
