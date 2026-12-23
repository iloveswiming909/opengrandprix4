#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nJoyCal_CurrentDevice GP4_GLOBAL(uint32_t, 0x0082816c)

// Writes a three byte text control code and advances the output cursor.
static inline void PutCode(gp4::Regs& c, uint8_t code, uint8_t a, uint8_t b) {
    uint8_t* out = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(c.edi));
    out[0] = code;
    out[1] = a;
    out[2] = b;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.edi, 3u));
    c.edi += 3u;
}

static inline void Label(gp4::Regs& c, uint32_t textId) {
    c.esi = textId;
    gp4::call_regs(0x0054d798, c);
}

static inline void Number(gp4::Regs& c, uint32_t value) {
    c.eax = value;
    c.ebx = (c.ebx & 0xffff0000u) | 0x6016u;
    c.ecx = (c.ecx & 0xffffff00u) | 6u;
    gp4::call_regs(0x0054dad5, c);
}

// Builds the Min/Centre/Max text of the X axis at edi from the current device's three calibration values
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00534667
void __cdecl JoyCal_BuildXAxisValuesText_EDI_Unreferenced(gp4::Regs* r) {
    gp4::Regs c = *r;
    uint32_t minimum;
    uint32_t centre;
    uint32_t maximum;
    if (g_nJoyCal_CurrentDevice == 0u) {
        maximum = GP4_GLOBAL(uint32_t, 0x007ab038);
        centre = GP4_GLOBAL(uint32_t, 0x007ab034);
        minimum = GP4_GLOBAL(uint32_t, 0x007ab030);
    } else {
        maximum = GP4_GLOBAL(uint32_t, 0x007ab098);
        centre = GP4_GLOBAL(uint32_t, 0x007ab094);
        minimum = GP4_GLOBAL(uint32_t, 0x007ab090);
    }
    c.eax = minimum;
    c.edx = centre;
    c.ebp = maximum;

    PutCode(c, 0x13, 0, 0xf0);
    Label(c, 0x176);
    PutCode(c, 0xe, 0, 0xf4);
    Number(c, c.eax);
    PutCode(c, 0x13, 1, 0x90);
    Label(c, 0x177);
    PutCode(c, 0xe, 1, 0x94);
    Number(c, c.edx);
    PutCode(c, 0x13, 2, 0x30);
    Label(c, 0x178);
    PutCode(c, 0xe, 2, 0x34);
    Number(c, c.ebp);

    *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(c.edi)) = 0;
    const uint32_t carry = c.eflags & gp4::flags::CF;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::inc32(c.edi, carry));
    c.edi += 1u;
    *r = c;
}
GP4_IMPL(0x00534667, JoyCal_BuildXAxisValuesText_EDI_Unreferenced,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:ptr[0x200]:bytes, ebp:u32) -> "
         "(eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); "
         "globals=fuzz:i32+layout=script_0054d798; gfields={0x0082816c:u32{=0,1}, "
         "0x00835e1e*3/4:ptr[0x40]:u8{=0,0x20,0x41,0x42}}")
