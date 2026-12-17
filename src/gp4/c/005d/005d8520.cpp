#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005faa50.h>

typedef void(__fastcall* Slot30Fn)(void* self, void* edx);

// Per-frame layout update (vtable slot 17 of the 0x005faa50 class): runs slot 0x30, then, when the holder
// 0x00b35afc[+0xfc] exists, links it (+0x11c), refreshes it (0x005c12c0), picks the two gadgets +0xe0/+0xe4 from
// 0x00b3d52c by the indexes +0x100/+0x104, copies +0x28 into holder+0x44, stores the rectangle origin minus the
// offset (+0x84-+0x110, +0x88-+0x114) into holder+0x30/+0x34 and sets the flag +0x118 from the holder's +0x28
// and +0x24 against +0x90 and +0x8c. Always ends with 0x005ced80, whose x87 result it leaves in st0.
// FUNCTION: GP4 0x005d8520
double __fastcall FUN_005d8520(Class_005faa50* self, void* /*edx*/) {
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    reinterpret_cast<Slot30Fn>(reinterpret_cast<const uint32_t*>(self->vtable)[0x30 / 4])(self, nullptr);
    uint8_t* holder = GP4_ARRAY(uint8_t*, 0x00b35afc)[self->field_0fc];
    if (holder != nullptr) {
        self->field_11c = holder;
        gp4::thiscall_<0x005c12c0, int>(GP4_ARRAY(uint8_t*, 0x00b35afc)[self->field_0fc]);
        GP4_FIELD(uint32_t, self, 0xe0) = GP4_ARRAY(uint32_t, 0x00b3d52c)[GP4_FIELD(uint32_t, self, 0x100)];
        GP4_FIELD(uint32_t, self, 0xe4) = GP4_ARRAY(uint32_t, 0x00b3d52c)[GP4_FIELD(uint32_t, self, 0x104)];
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self->field_11c) + 0x44) = self->field_28;
        uint8_t* h = reinterpret_cast<uint8_t*>(self->field_11c);
        if (h != nullptr) {
            using namespace gp4::x87;
            float v34 = narrow_f32(ext_f32(self->field_88) - ext_f32(*reinterpret_cast<float*>(&self->field_114)));
            *reinterpret_cast<float*>(GP4_ARRAY(uint8_t*, 0x00b35afc)[self->field_0fc] + 0x34) = v34;
            float v30 = narrow_f32(ext_f32(self->field_84) - ext_f32(*reinterpret_cast<float*>(&self->field_110)));
            *reinterpret_cast<float*>(GP4_ARRAY(uint8_t*, 0x00b35afc)[self->field_0fc] + 0x30) = v30;
            h = reinterpret_cast<uint8_t*>(self->field_11c);
            if (*reinterpret_cast<float*>(h + 0x28) > self->field_90) {
                base[0x118] = 0;
                return gp4::thiscall_<0x005ced80, double>(self);
            }
            if (*reinterpret_cast<float*>(h + 0x24) > self->field_8c) {
                base[0x118] = 1;
            }
        }
    }
    return gp4::thiscall_<0x005ced80, double>(self);   // 0x005ced80's x87 result is passed through
}
GP4_IMPL(0x005d8520, FUN_005d8520, "thiscall(ptr[0x140]:{0:u32{=0x005faa50}, 0xfc:u32[0..1], 0x100:u32[0..3], 0x104:u32[0..3], 0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x108:f32[-100..100], 0x10c:f32[-100..100]}) -> f64; gfields={0x00b35afc*2/4:nptr[0x80]:{0x1c:u32{=0}, 0x24:f32[-100..100], 0x28:f32[-100..100]}, 0x00b3d52c*4/4:nptr[0x200]:layout=gadget_005ce930}")
