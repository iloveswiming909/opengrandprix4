#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d6330 {
    uint8_t Unknown00[0x125];
    uint8_t Value125;
    uint8_t Value126;
    uint8_t Value127;
    uint8_t Value128;
    uint8_t Value129;
    uint8_t Value12a;
    uint8_t Value12b;
    uint8_t Flag12c;
    uint8_t Flag12d;
    uint8_t Value12e;
    uint8_t Value12f;
    uint8_t Value130;
    uint8_t Pad131[3];
    uint32_t Value134;
    uint32_t Value138;
    uint8_t Pad13c[0xc];
    uint8_t Flag148;
    uint8_t Pad149[3];
    uint32_t Value14c;
};
#pragma pack(pop)

// Reads the auto-configure state out of the sound object (this) into seven byte
// outputs. Returns 2 when the object has no state at +0x14c; otherwise 0 and fills
// the outputs from one of two field sets (+0x12c selects the first, +0x12d the
// second) or, when neither is selected, only the last three derived flags.
// The empty routine 0x005ae990 is called first; it leaves every register alone.
// Callers read ecx/edx after the call, so this is a regs routine: at exit ecx and
// edx are the values the original leaves (edx keeps its entry value on the early
// return, otherwise the last output pointers loaded into them).
// FUNCTION: GP4 0x004d6330
void __cdecl Sound_GetAutoConfigFields(gp4::Regs* r) {
    Unknown_004d6330* self = reinterpret_cast<Unknown_004d6330*>(static_cast<uintptr_t>(r->ecx));
    const uint32_t entry_eax = r->eax;
    const uint32_t entry_edx = r->edx;
    uint8_t* const out0 = GP4_REGS_ARG(0, uint8_t*);
    uint8_t* const out1 = GP4_REGS_ARG(1, uint8_t*);
    uint8_t* const out2 = GP4_REGS_ARG(2, uint8_t*);
    uint8_t* const out3 = GP4_REGS_ARG(3, uint8_t*);
    uint8_t* const out4 = GP4_REGS_ARG(4, uint8_t*);
    uint8_t* const out5 = GP4_REGS_ARG(5, uint8_t*);
    uint8_t* const out6 = GP4_REGS_ARG(6, uint8_t*);

    gp4::Regs regs = {};
    regs.eax = entry_eax;
    regs.ecx = r->ecx;
    regs.edx = entry_edx;
    gp4::call_regs(0x005ae990, regs);

    if (self->Value14c == 0) {
        r->eax = 2;
        r->ecx = reinterpret_cast<uint32_t>(self);
        r->edx = entry_edx;
        return;
    }
    if (self->Flag12c == 1) {
        *out0 = self->Value130;
        *out1 = self->Value12f;
        *out2 = self->Value12e;
        *out3 = self->Flag148;
        *out4 = self->Flag148 == 0;
        *out5 = self->Value138 == 0;
        *out6 = self->Value134 == 0;
        r->eax = 0;
        r->ecx = reinterpret_cast<uint32_t>(out6);
        r->edx = (reinterpret_cast<uint32_t>(out5) & 0xffffff00u) | (self->Value138 == 0 ? 1u : 0u);
        return;
    }
    if (self->Flag12d == 1) {
        *out0 = self->Value126;
        *out1 = self->Value125;
        *out2 = self->Value128;
        *out3 = self->Value127;
        *out4 = self->Value12b;
        *out5 = self->Value12a;
        *out6 = self->Value129;
        r->eax = 0;
        r->ecx = reinterpret_cast<uint32_t>(out5);
        r->edx = (reinterpret_cast<uint32_t>(out4) & 0xffffff00u) | self->Value129;
        return;
    }
    *out4 = self->Flag148 == 0;
    *out5 = self->Value138 == 0;
    *out6 = self->Value134 == 0;
    r->eax = 0;
    r->ecx = reinterpret_cast<uint32_t>(out5);
    r->edx = (reinterpret_cast<uint32_t>(out4) & 0xffffff00u) | (self->Value134 == 0 ? 1u : 0u);
}
GP4_IMPL(0x004d6330, Sound_GetAutoConfigFields,
         "regs(eax:u32, ecx:ptr[0x154]:{0x12c:u8{=0,1}, 0x12d:u8{=0,1}, 0x134:u32{=0,1}, "
         "0x138:u32{=0,1}, 0x148:u8{=0,1}, 0x14c:u32{=0,1}}, edx:u32, arg0:ptr[4]:bytes, "
         "arg1:ptr[4]:bytes, arg2:ptr[4]:bytes, arg3:ptr[4]:bytes, arg4:ptr[4]:bytes, "
         "arg5:ptr[4]:bytes, arg6:ptr[4]:bytes) -> (eax, ecx, edx); pop=0x1c")
