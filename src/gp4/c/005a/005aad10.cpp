#include <gp4/gp4.h>

struct Voice_005aad10;
typedef int32_t(__fastcall* VoiceSlot_005aad10)(Voice_005aad10* self, void* edx, uint32_t first, uint32_t second);
typedef int32_t(__fastcall* VoiceSlot1_005aad10)(Voice_005aad10* self, void* edx, uint32_t first);

#pragma pack(push, 1)
struct Voice_005aad10 {
    const uint32_t* Vptr00;
    uint8_t Unknown04[0x48];
    uint32_t Flag4c;
};
struct Unknown_005aad10 {
    uint8_t Unknown00[0x1c];
    Voice_005aad10* Voice1c;
    uint8_t Unknown20[0x18];
    uint16_t Word38;
    uint8_t Unknown3a;
    uint8_t Flag3b;
    uint8_t Unknown3c[0x18];
    uint16_t Word54;
    uint8_t Flag56;
    uint8_t Unknown57[0x1b];
    uint8_t Flag72;
    uint8_t Unknown73[3];
    uint8_t Flag76;
    uint8_t Unknown77[0x2b];
    uint16_t WordA2;
};
#pragma pack(pop)

// Stores the low word of the argument at +0x38 and forwards it to the voice object at +0x1c: eax is
// 0x1776 when there is no voice. When the flag at +0x72 and the voice's +0x4c are both 1 the word at +0xa2
// is added; the result is clamped to 10000. With the flag at +0x56 set, the voice's virtual slot +0x38
// (flag +0x3b), +0xa0 (flag +0x76) or +0x9c is called with the word at +0x54. Callers read eax (0),
// ecx (the voice) and edx (the clamped value, its low word replaced on the +0xa0 path).
// FUNCTION: GP4 0x005aad10
void __cdecl FUN_005aad10(gp4::Regs* r, uint32_t value)
{
    Unknown_005aad10* self = reinterpret_cast<Unknown_005aad10*>(r->ecx);
    Voice_005aad10* voice = self->Voice1c;
    self->Word38 = (uint16_t)value;
    r->ecx = reinterpret_cast<uint32_t>(voice);
    r->edx = value;
    if (voice == nullptr) {
        r->eax = 0x1776;
        return;
    }
    r->eax = 0;
    uint32_t edx = value;
    if (self->Flag72 == 1 && voice->Flag4c == 1) {
        edx = (edx & 0xffff0000u) | (uint16_t)(self->WordA2 + (uint16_t)value);
    }
    if ((uint16_t)edx > 0x2710) {
        edx = 0x2710;
    }
    r->edx = edx;
    if (self->Flag56 == 1) {
        const uint32_t* vtable = voice->Vptr00;
        if (self->Flag3b == 1) {
            const uint32_t first = ((uint32_t)(uintptr_t)self & 0xffff0000u) | self->Word54;
            ((VoiceSlot_005aad10)vtable[0x38 / 4])(voice, nullptr, first, edx);
            return;
        }
        if (self->Flag76 == 1) {
            const uint32_t first = (edx & 0xffff0000u) | self->Word54;
            r->edx = first;
            ((VoiceSlot_005aad10)vtable[0xa0 / 4])(voice, nullptr, first, edx);
            return;
        }
        const uint32_t first = ((uint32_t)(uintptr_t)self & 0xffff0000u) | self->Word54;
        ((VoiceSlot_005aad10)vtable[0x9c / 4])(voice, nullptr, first, edx);
    }
}
GP4_IMPL(0x005aad10, FUN_005aad10, "regs(ecx:ptr[0xb0]:{0x1c:nptr[0x60]:{0:ptr[0x100]:{0x38:u32{=0x005a82a0}, 0x9c:u32{=0x005a82a0}, 0xa0:u32{=0x005a82a0}}, 0x4c:u32{=0,1}}, 0x3b:u8{=0,1}, 0x56:u8{=0,1}, 0x72:u8{=0,1}, 0x76:u8{=0,1}, 0xa2:u16[0..0x3000]}, arg0:u32{0,1,0x2710,0x2711,0x1770,0x5000,0x12345678}) -> (eax, ecx, edx); pop=4")
