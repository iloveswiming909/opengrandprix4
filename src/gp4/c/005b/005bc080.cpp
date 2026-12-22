#include <gp4/gp4.h>
#include <gp4/x87.h>

struct Object_005bc080;
typedef void(__fastcall* Slot18_005bc080)(Object_005bc080* self, void* /*edx*/, int32_t a, int32_t b, int32_t c);

#pragma pack(push, 1)
struct Object_005bc080 { const uint32_t* Vptr00; };
struct Unknown_005bc080 {
    float Factor00;
    float Scaled04;
    uint8_t Unknown08[8];
    float Factor10;
    float Scaled14;
    uint8_t Unknown18[8];
    int32_t Result20;
    uint8_t Unknown24[4];
    uint8_t Active28;
    uint8_t Unknown29[7];
    int32_t Slot30;
};
#pragma pack(pop)

static void queue(gp4::Regs* r, uint32_t id, const void* block) {
    const uint32_t args[5] = {id, 0, (uint32_t)(uintptr_t)block, 0, 0};
    gp4::call_regs_cdecl(0x005b4500, *r, args);
}

// Sibling of 0x005bc180 for a second object layout: stores (float)count * (float at 0x005fa12c) at +0x14 when
// `second` is set, else at +0x04 (and, when `notify` is set and the slot at +0x30 is nonzero, calls virtual method
// +0x18 of that table entry with (count, 1, 0)). A count below 1 stores 0x2710 in the result, which is then
// recomputed through 0x005bbea0 from the four floats; the result is queued (0x005b4500 id 0xd) and the active flag
// at +0x28 follows whether it equals 0x2710 (ids 0xb / 0xc). A regs routine: callers read edx as left here.
// FUNCTION: GP4 0x005bc080
void __cdecl MenuVolume_SetLevel(gp4::Regs* r, int32_t count, uint8_t second, uint8_t notify) {
    using namespace gp4::x87;
    Unknown_005bc080* self = reinterpret_cast<Unknown_005bc080*>(r->ecx);
    char text[0x100];
    const float scaled = narrow_f32(ext_i32(count) * ext_f32(GP4_GLOBAL(float, 0x005fa12c)));
    if (second != 0) {
        self->Scaled14 = scaled;
    } else {
        self->Scaled04 = scaled;
        if (notify != 0 && self->Slot30 != 0) {
            Object_005bc080* object = reinterpret_cast<Object_005bc080*>(
                gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), self->Slot30));
            reinterpret_cast<Slot18_005bc080>(object->Vptr00[0x18 / 4])(object, nullptr, count, 1, 0);
        }
    }
    if (count < 1) {
        self->Result20 = 0x2710;
    }
    gp4::cdecl_<0x005db088, int>(text, &GP4_ARRAY(const char, 0x009ed72c)[0], count);
    const float product = narrow_f32(ext_f32(self->Scaled14) * ext_f32(self->Factor10) * ext_f32(self->Scaled04) * ext_f32(self->Factor00));
    self->Result20 = gp4::stdcall_<0x005bbea0, int32_t>(product);
    queue(r, 0xd, &self->Result20);
    if (self->Result20 == 0x2710) {
        if (self->Active28 != 0) {
            queue(r, 0xc, nullptr);
            self->Active28 = 0;
        }
    } else if (self->Active28 == 0) {
        queue(r, 0xb, nullptr);
        self->Active28 = 1;
    }
    queue(r, 0xd, &self->Result20);
}
GP4_IMPL(0x005bc080, MenuVolume_SetLevel, "regs(ecx:ptr[0x100]:{0:f32, 4:f32, 0x10:f32, 0x14:f32, 0x28:u8{=0,1}, 0x30:i32{=0,1,2,3}}, arg0:i32{=-1,0,1,2,0x100,0x301}, arg1:u8{=0,1}, arg2:u8{=0,1}) -> (edx); pop=12; gfields={0x00b471c4:ptr[0x100]:{0x14*3/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:i32{=4,4,3}, 8:i32[0..7], 0x20:i32[-1..4], 0x28:nptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x00b36b0c*8/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3ab10:i32[0..40], 0x00b2dce8:nptr[0x40]:{0:u32{=0}}, 0x00b2dce4:nptr[0x40]:{0:u32{=0}}, 0x00b2f494*8/4:u32, 0x00b47670:nptr[0x18]:{0:u32{=0}, 4:u32, 8:u32, 0xc:u32, 0x10:u32, 0x14:u32}}")
