#include <gp4/gp4.h>
#include <gp4/x87.h>

namespace {

using gp4::x87::Ext;

#pragma pack(push, 1)
// Provisional layout of the object this method updates (sound/voice parameter block).
struct Unknown_005d4c80 {
    uint8_t Unknown00[0x84];
    float Value84;
    float Value88;
    uint8_t Unknown8c[0xd4];
    struct Target_005d86b0* Target160;   // 0x160
    struct Target_005d86b0* Target164;   // 0x164
    uint8_t Unknown168[8];
    uint32_t Selector170;
    float Value174;            // 0x174: accumulated position
    uint8_t Unknown178[0x20];
    int32_t Value198;
    int32_t Value19c;
    uint8_t Unknown1a0[8];
    float Value1a8;
    float Value1ac;
    uint8_t Unknown1b0[4];
    float Value1b4;            // 0x1b4: range low
    float Value1b8;            // 0x1b8: range high
    float Value1bc;            // 0x1bc: range length / cap
    uint8_t Unknown1c0[0x19];
    uint8_t Flag1d9;           // 0x1d9
    uint8_t Unknown1da[0x46];
};

// The sub-object at +0x120 handed to FUN_005cd400.
struct Sub_005d4c80 {
    uint8_t Unknown00[0x34];
    int32_t Value34;
    int32_t Value38;
    uint8_t Unknown3c[0xc4];
};

// The object at +0x160 / +0x164 handed to FUN_005d86b0.
struct Target_005d86b0 {
    uint8_t Unknown00[0x108];
    uint32_t Value108;
    uint32_t Value10c;
    uint32_t Value110;
    uint32_t Value114;
    uint8_t Unknown118[4];
    uint32_t Flag11c;
};
#pragma pack(pop)

static_assert(offsetof(Unknown_005d4c80, Selector170) == 0x170, "Selector170");
static_assert(offsetof(Unknown_005d4c80, Value174) == 0x174, "Value174");
static_assert(offsetof(Unknown_005d4c80, Value198) == 0x198, "Value198");
static_assert(offsetof(Unknown_005d4c80, Value19c) == 0x19c, "Value19c");
static_assert(offsetof(Unknown_005d4c80, Value1b4) == 0x1b4, "Value1b4");
static_assert(offsetof(Unknown_005d4c80, Value1bc) == 0x1bc, "Value1bc");
static_assert(offsetof(Unknown_005d4c80, Flag1d9) == 0x1d9, "Flag1d9");
static_assert(sizeof(Unknown_005d4c80) == 0x220, "size");

static uint32_t fbits(float f) { union { float f; uint32_t u; } c; c.f = f; return c.u; }

// Adds dt to the slot and clamps it into [0, cap], reproducing the original's
// fld/fadd/fcom/fst sequence: the compares use the unrounded 80-bit sum.
static void Accumulate(float* slot, float dt, float cap) {
    const Ext sum = gp4::x87::ext_f32(dt) + gp4::x87::ext_f32(*slot);
    *slot = gp4::x87::narrow_f32(sum);
    if (gp4::x87::fcom(sum, gp4::x87::ext(GP4_GLOBAL(double, 0x005fa948))) & 0x0100u) {
        *slot = 0.0f;
        return;
    }
    if ((gp4::x87::fcom(sum, gp4::x87::ext_f32(cap)) & 0x4100u) == 0) {
        *slot = cap;
    }
}

// Normalised position within the range, or zero when the cap is not positive.
static float Interpolate(const Unknown_005d4c80* self) {
    if ((gp4::x87::fcom(gp4::x87::ext_f32(self->Value1bc),
                        gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x4100u) != 0) {
        return 0.0f;
    }
    const Ext spread = gp4::x87::ext_f32(self->Value1b8) - gp4::x87::ext_f32(self->Value1b4);
    const Ext ratio = gp4::x87::ext_f32(self->Value174) / gp4::x87::ext_f32(self->Value1bc);
    return gp4::x87::narrow_f32(spread * ratio);
}

}  // namespace

// FUNCTION: GP4 0x005d4c80
void __cdecl FUN_005d4c80(gp4::Regs* r, float dt) {
    Unknown_005d4c80* self = reinterpret_cast<Unknown_005d4c80*>(r->ecx);
    if (self->Flag1d9 != 0) {
        Accumulate(&self->Value174, dt, self->Value1bc);
        gp4::thiscall_<0x005d50e0, void>(self);
        const int32_t first = self->Value198;
        const int32_t second = self->Value19c;
        r->eax = static_cast<uint32_t>(gp4::thiscall_<0x005cd400, int32_t>(
            reinterpret_cast<Sub_005d4c80*>(reinterpret_cast<uint8_t*>(self) + 0x120), first, second));
        r->edx = static_cast<uint32_t>(second);
        return;
    }
    if (self->Target160 == nullptr) {
        return;
    }
    Accumulate(&self->Value174, dt, self->Value1bc);
    gp4::thiscall_<0x005d50e0, void>(self);
    const int32_t first = self->Value198;
    const int32_t second = self->Value19c;
    gp4::thiscall_<0x005cd400, int32_t>(
        reinterpret_cast<Sub_005d4c80*>(reinterpret_cast<uint8_t*>(self) + 0x120), first, second);

    const uint32_t valueBits = fbits(Interpolate(self));
    const uint32_t args[3] = {self->Selector170, valueBits, 0};

    gp4::Regs firstCall{};
    firstCall.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->Target160));
    firstCall.edx = static_cast<uint32_t>(second);
    gp4::call_regs_stdcall(0x005d86b0, firstCall, args);
    r->eax = firstCall.eax;
    r->edx = firstCall.edx;

    if (self->Target164 != nullptr) {
        gp4::Regs secondCall{};
        secondCall.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->Target164));
        secondCall.edx = self->Selector170;
        gp4::call_regs_stdcall(0x005d86b0, secondCall, args);
        r->eax = secondCall.eax;
        r->edx = secondCall.edx;
    }
}
GP4_IMPL(0x005d4c80, FUN_005d4c80, "regs(ecx:ptr[0x220]:{0x84:f32, 0x88:f32, 0x160:nptr[0x120]:{0x11c:u32{=0,1}}, 0x164:nptr[0x120]:{0x11c:u32{=0,1}}, 0x170:u32{=0,1}, 0x174:f32{=-1.0,0.5,2.0}, 0x198:i32, 0x19c:i32, 0x1a8:f32, 0x1ac:f32, 0x1b4:f32{=-1.0,0.0,1.0}, 0x1b8:f32{=-2.0,0.5,3.0}, 0x1bc:f32{=-1.0,0.0,2.0}, 0x1d9:u8{=0,1}}, arg0:f32{=-2.0,0.25,1.0}) -> (eax, edx); pop=4")
