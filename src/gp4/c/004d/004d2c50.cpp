#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004d2c50 {
    uint8_t Unknown00[0x68];
    uint16_t Unknown68;
    uint16_t Unknown6a;
    uint16_t Unknown6c;
    uint16_t Unknown6e;
    uint16_t Unknown70;
    uint16_t Unknown72;
    uint16_t Unknown74;
    uint16_t Unknown76;
    uint16_t Unknown78;
    uint16_t Unknown7a;
    uint16_t Unknown7c;
    uint16_t Unknown7e;
    uint16_t Unknown80;
    uint16_t Unknown82;
    uint16_t Unknown84;
    uint16_t Unknown86;
    uint16_t Unknown88[8];
    float Unknown98;
    void* Held9c;
    void* HeldA0;
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0ddc GP4_GLOBAL(float, 0x005f0ddc)
#define DAT_005f0e98 GP4_GLOBAL(float, 0x005f0e98)

// __ftol (0x005daabc, excluded CRT): truncates st0 to int32, returns it in eax.
static int32_t ftol_005daabc(const gp4::x87::Ext& v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Writes the u16 argument into +0x6a, forwards it to entry 6 of the two entry lists at +0x9c and
// +0xa0, then fills eight per-slot entries ((i % 4) * 7 + 0xc) with the scaled ratio w6a / w88[i]
// (0 where the slot word is 0). Two piecewise interpolations of the argument across the
// (7a,7c,7e) and (6c,6e,70) bands are truncated by __ftol, folded with the w74-w86 fields (the
// +0x82/+0x74 pair when arg2 >= 300, +0x84/+0x76 otherwise), the +0x98 slope folded through
// DAT_005f0428/DAT_005f0ddc into one of them, both bumped by +0x68, and pushed to entry 1 of
// each list (+0x9c gets the 6e-70 band, +0xa0 the 7c-7e band).
// FUNCTION: GP4 0x004d2c50
void __fastcall Gadget_FillBandSlots(Unknown_004d2c50* self, void* /*edx*/, int32_t arg1, int32_t arg2) {
    gp4::cdecl_<0x005ae990, void>();
    const uint16_t v = static_cast<uint16_t>(arg1);
    self->Unknown6a = v;

    void* entry = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(self->Held9c, 6u));
    if (entry != nullptr) {
        gp4::thiscall_<0x005ab5e0, uint32_t>(entry, static_cast<float>(v));
    }
    entry = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(self->HeldA0, 6u));
    if (entry != nullptr) {
        gp4::thiscall_<0x005ab5e0, uint32_t>(entry, static_cast<float>(v));
    }

    for (int i = 0; i < 8; ++i) {
        float ratio = 0.0f;
        const uint16_t w = self->Unknown88[i];
        if (w != 0) {
            ratio = gp4::x87::narrow_f32(gp4::x87::ext_i32(self->Unknown6a)
                / gp4::x87::ext_i32(w) * gp4::x87::ext_f32(DAT_005f0e98));
        }
        void* holder = (i < 4) ? self->Held9c : self->HeldA0;
        entry = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(
            holder, static_cast<uint32_t>((i % 4) * 7 + 0xc)));
        if (entry != nullptr) {
            gp4::thiscall_<0x005ab5e0, uint32_t>(entry, ratio);
        }
    }

    const float a7a = gp4::x87::narrow_f32(gp4::x87::ext_i32(self->Unknown7a));
    float first = a7a;
    if (v > self->Unknown7c) {
        if (v >= self->Unknown7e) {
            first = 0.0f;
        } else {
            first = gp4::x87::narrow_f32(gp4::x87::ext_f32(a7a)
                / gp4::x87::ext_i32(static_cast<int32_t>(self->Unknown7e) - self->Unknown7c)
                * gp4::x87::ext_i32(static_cast<int32_t>(self->Unknown7e) - v));
        }
    }

    const gp4::x87::Ext w6c = gp4::x87::ext_i32(self->Unknown6c);
    const float w6c_f32 = gp4::x87::narrow_f32(w6c);
    gp4::x87::Ext second;
    if (v <= self->Unknown6e) {
        second = w6c;
    } else if (v >= self->Unknown70) {
        second = gp4::x87::ext_f32(DAT_005f0420);
    } else {
        second = gp4::x87::ext_f32(w6c_f32)
            / gp4::x87::ext_i32(static_cast<int32_t>(self->Unknown70) - self->Unknown6e)
            * gp4::x87::ext_i32(static_cast<int32_t>(self->Unknown70) - v);
    }

    uint32_t acc1 = static_cast<uint16_t>(ftol_005daabc(gp4::x87::ext_f32(first)));
    uint32_t acc2 = static_cast<uint16_t>(ftol_005daabc(second));
    if (static_cast<uint32_t>(arg2) >= 300u) {
        acc1 += self->Unknown82;
        acc2 += self->Unknown74;
    } else {
        acc1 += self->Unknown84;
        acc2 += self->Unknown76;
    }
    acc1 += self->Unknown86;
    acc2 += self->Unknown78;
    if (gp4::x87::fcom(gp4::x87::ext_f32(self->Unknown98), gp4::x87::ext_f32(DAT_005f0428)) & 0x100) {
        acc2 += static_cast<uint32_t>(ftol_005daabc(gp4::x87::ext_f32(DAT_005f0428)
            / gp4::x87::ext_f32(self->Unknown98) * gp4::x87::ext_f32(DAT_005f0ddc)));
    } else {
        acc1 += static_cast<uint32_t>(ftol_005daabc(gp4::x87::ext_f32(self->Unknown98)
            * gp4::x87::ext_f32(DAT_005f0ddc)));
    }
    acc1 += self->Unknown68;
    acc2 += self->Unknown68;

    entry = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(self->Held9c, 1u));
    if (entry != nullptr) {
        gp4::thiscall_<0x005ab5e0, uint32_t>(entry, static_cast<float>(acc2));
    }
    entry = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(self->HeldA0, 1u));
    if (entry != nullptr) {
        gp4::thiscall_<0x005ab5e0, uint32_t>(entry, static_cast<float>(acc1));
    }
    gp4::cdecl_<0x005ae990, void>();
}
GP4_IMPL(0x004d2c50, Gadget_FillBandSlots, "thiscall(ptr[0x100]:{*bytes, 0x98:f32, 0x88*8/2:u16{0,1,4000}, 0x9c:ptr[0x20]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16, 6:u16{=34}, 8:ptr[0x88]:{4:nptr[0x100]:bytes, 0x18:nptr[0x100]:bytes, 0x30:nptr[0x100]:bytes, 0x4c:nptr[0x100]:bytes, 0x68:nptr[0x100]:bytes, 0x84:nptr[0x100]:bytes}, 0xc:ptr[0x44]:bytes}}, 0xa0:ptr[0x20]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16, 6:u16{=34}, 8:ptr[0x88]:{4:nptr[0x100]:bytes, 0x18:nptr[0x100]:bytes, 0x30:nptr[0x100]:bytes, 0x4c:nptr[0x100]:bytes, 0x68:nptr[0x100]:bytes, 0x84:nptr[0x100]:bytes}, 0xc:ptr[0x44]:bytes}}}, i32, i32[0..600]) -> void")
