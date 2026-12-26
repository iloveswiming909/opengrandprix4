#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;

#pragma pack(push, 1)
struct Unknown_005d4de0 {
    uint8_t Unknown00[0x120];
    uint8_t Sub120[0x40];
    void* Target160;
    void* Target164;
    uint8_t Unknown168[8];
    uint32_t Selector170;
    float Value174;
    uint8_t Unknown178[0x20];
    int32_t Value198;
    int32_t Value19c;
    uint8_t Unknown1a0[0x14];
    float Value1b4;
    float Value1b8;
    float Value1bc;
    uint8_t Unknown1c0[0x19];
    uint8_t Flag1d9;
};
#pragma pack(pop)

static __forceinline float AsFloat(uint32_t v) { return *reinterpret_cast<float*>(&v); }

static __forceinline void SetPosition(Unknown_005d4de0* self, uint32_t bits)
{
    const uint16_t sw = gp4::x87::fcom(gp4::x87::ext_f32(AsFloat(bits)),
                                       gp4::x87::ext(GP4_GLOBAL(double, 0x005fa948)));
    *reinterpret_cast<uint32_t*>(&self->Value174) = bits;
    if (sw & 0x100) {
        *reinterpret_cast<uint32_t*>(&self->Value174) = 0;
    } else if ((gp4::x87::fcom(gp4::x87::ext_f32(AsFloat(bits)),
                               gp4::x87::ext_f32(self->Value1bc)) & 0x4100) == 0) {
        *reinterpret_cast<uint32_t*>(&self->Value174) = *reinterpret_cast<uint32_t*>(&self->Value1bc);
    }
}

static __forceinline uint64_t Pair(uint32_t lo, uint32_t hi)
{
    return (static_cast<uint64_t>(hi) << 32) | lo;
}

// FUNCTION: GP4 0x005d4de0
static __forceinline uint64_t Update(Unknown_005d4de0* self, uint32_t edxIn, uint32_t position)
{
    const uint32_t previous = *reinterpret_cast<uint32_t*>(&self->Value174);
    if (self->Flag1d9) {
        SetPosition(self, position);
        gp4::thiscall_<0x005d50e0, void>(self);
        return gp4::thiscall_<0x005cd400, uint64_t>(self->Sub120, self->Value198, self->Value19c);
    }
    if (self->Target160 == 0)
        return Pair(0, edxIn);
    SetPosition(self, position);
    gp4::thiscall_<0x005d50e0, void>(self);
    const uint64_t sub = gp4::thiscall_<0x005cd400, uint64_t>(self->Sub120, self->Value198, self->Value19c);
    uint32_t rate;
    if ((gp4::x87::fcom(gp4::x87::ext_f32(self->Value1bc),
                        gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x4100) == 0) {
        const Ext range = gp4::x87::ext_f32(self->Value1b8) - gp4::x87::ext_f32(self->Value1b4);
        const Ext step = (gp4::x87::ext_f32(AsFloat(previous)) - gp4::x87::ext_f32(self->Value174))
                         / gp4::x87::ext_f32(self->Value1bc);
        const float value = gp4::x87::narrow_f32(range * step);
        rate = *reinterpret_cast<const uint32_t*>(&value);
    } else {
        rate = 0;
    }
    typedef uint64_t(__fastcall* SetRate)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const SetRate setRate = reinterpret_cast<SetRate>(0x005d86b0);
    uint64_t result = setRate(self->Target160, static_cast<uint32_t>(sub >> 32), self->Selector170, rate, 0);
    if (self->Target164 != 0) {
        const uint32_t selector = self->Selector170;
        result = setRate(self->Target164, selector, selector, rate, 0);
    }
    return result;
}

void __cdecl FUN_005d4de0(gp4::Regs* r, uint32_t position)
{
    const uint64_t result = Update(reinterpret_cast<Unknown_005d4de0*>(r->ecx), r->edx, position);
    r->eax = static_cast<uint32_t>(result);
    r->edx = static_cast<uint32_t>(result >> 32);
}
GP4_IMPL(0x005d4de0, FUN_005d4de0, "regs(ecx:ptr[0x240]:{*bytes, 0x160:nptr[0x120]:{0x11c:u32{=0,1}}, 0x164:nptr[0x120]:{0x11c:u32{=0,1}}, 0x170:i32{=0,1,2}, 0x174:f32{=0.0,0.5,1.0,-1.0,100.0}, 0x1b4:f32[-100..100], 0x1b8:f32[-100..100], 0x1bc:f32{=0.0,0.5,1.0,10.0,100.0}, 0x1d9:u8{=0,0,0,1}}, edx:u32, arg0:u32{=0,0x3f000000,0x3f800000,0xbf800000,0x42c80000,0x41200000,0x7fc00000}) -> (eax, edx); pop=4")
