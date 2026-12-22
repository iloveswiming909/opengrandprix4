#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004d2510 {
    uint8_t Unknown00[0x68];
    uint16_t Value68;
    uint16_t Value6a;
    uint16_t Value6c;
    uint16_t Value6e;
    uint16_t Value70;
    uint8_t Unknown72[2];
    uint16_t Value74;
    uint16_t Value76;
    uint16_t Value78;
    uint16_t Divisor7a[2];
    uint8_t Unknown7e[0xe];
    void* Held8c;
};
#pragma pack(pop)

// Stores the first argument at +0x6a and publishes it (entry 6 of the object at +0x8c), then its ratio to each
// of the two values at +0x7a (entries 0xc and 0x13), then a total built from a ramp over the argument plus
// the offsets at +0x68, +0x74 or +0x76 (second argument >= 300 or not) and +0x78 (entry 1).
// FUNCTION: GP4 0x004d2510
void __fastcall FUN_004d2510(Unknown_004d2510* self, void* /*edx*/, uint32_t value, uint32_t level) {
    gp4::cdecl_<0x005ae990, void>();
    self->Value6a = static_cast<uint16_t>(value);
    void* entry = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(self->Held8c, 6u));
    if (entry != nullptr) {
        float number = static_cast<float>(static_cast<int32_t>(value & 0xffff));
        gp4::thiscall_<0x005ab5e0, uint32_t>(entry, number);
    }
    for (int i = 0; i < 2; ++i) {
        float ratio = 0.0f;
        if (self->Divisor7a[i] != 0) {
            ratio = gp4::x87::narrow_f32(gp4::x87::ext_i32(self->Value6a) / gp4::x87::ext_i32(self->Divisor7a[i]) *
                                         gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0e98)));
        }
        void* item = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(self->Held8c, i * 7 + 0xc));
        if (item != nullptr) {
            gp4::thiscall_<0x005ab5e0, uint32_t>(item, ratio);
        }
    }
    bool high = level >= 300;
    uint16_t position = static_cast<uint16_t>(value);
    uint16_t start = self->Value6e;
    gp4::x87::Ext ramp = gp4::x87::ext_i32(self->Value6c);
    float peak = static_cast<float>(self->Value6c);
    if (position > start) {
        uint16_t end = self->Value70;
        if (position < end) {
            ramp = gp4::x87::ext_f32(peak) / gp4::x87::ext_i32(end - start) * gp4::x87::ext_i32(end - position);
        } else {
            ramp = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420));
        }
    }
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, ramp);
    gp4::call_regs(0x005daabc, c);
    uint32_t total = c.eax & 0xffff;
    if (high) {
        total += self->Value74;
    } else {
        total += self->Value76;
    }
    total = self->Value68 + total + self->Value78;
    void* last = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(self->Held8c, 1u));
    if (last != nullptr) {
        float sum = gp4::x87::narrow_f32(gp4::x87::ext_i64(total));
        gp4::thiscall_<0x005ab5e0, uint32_t>(last, sum);
    }
}
GP4_IMPL(0x004d2510, FUN_004d2510, "thiscall(ptr[0x98]:{0x68:u16, 0x6a:u16, 0x6c:u16, 0x6e:u16{0,100,200,300}, 0x70:u16{0,100,200,300,400}, 0x74:u16, 0x76:u16, 0x78:u16, 0x7a*2/2:u16{0,1,2,1000}, 0x8c:ptr[0x20]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16, 6:u16[0..32], 8:ptr[0x80]:{0*32/4:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}}}, u32{0,1,100,150,200,250,300,400,0x10064}, u32{0,299,300,301,0xffffffff}) -> void")
