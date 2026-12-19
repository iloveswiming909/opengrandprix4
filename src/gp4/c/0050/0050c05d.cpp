#include <gp4/gp4.h>

#define DAT_007ad894 GP4_GLOBAL(uint32_t, 0x007ad894)
#define DAT_0066d8d0 GP4_GLOBAL(uint32_t, 0x0066d8d0)
#define DAT_00866ecc GP4_GLOBAL(uint32_t, 0x00866ecc)
#define DAT_00866ef8 GP4_GLOBAL(uint32_t, 0x00866ef8)
#define DAT_00891500 GP4_GLOBAL(uint32_t, 0x00891500)

// Hand-written routine (pushal/popal wrapper): loads the track's marks file ("maps\resources\marks.mr?",
// the last character is 'a' + track index) into 0x006f6dc4 through 0x0051cf63. On success (CF clear) it
// copies one dword and 80000 bytes into 0x0066d8d0 / 0x00679d3c, then stores a pair of words per car record
// (stride 0x160, index word at +0x7a) into the 10-byte entries at 0x00675a82 + 6, and clears the entries of
// the records in the second list. CF set means the file load failed.
// FUNCTION: GP4 0x0050c05d
void __cdecl FUN_0050c05d(gp4::Regs* r) {
    uint8_t* const name = &GP4_ARRAY(uint8_t, 0x006e2404)[0];
    const uint8_t* const buffer = &GP4_ARRAY(uint8_t, 0x006f6dc4)[0];
    name[0x17] = static_cast<uint8_t>(DAT_007ad894 + 0x61);

    gp4::Regs c = *r;
    c.eax = 0x006e2404;
    c.edx = 0x006f6dc4;
    gp4::call_regs(0x0051cf63, c);
    if ((c.eflags & 1u) != 0) {
        r->eflags = r->eflags | 1u;
        return;
    }
    DAT_0066d8d0 = *reinterpret_cast<const uint32_t*>(buffer);
    const uint8_t* src = buffer + 4;
    uint8_t* const dst = &GP4_ARRAY(uint8_t, 0x00679d3c)[0];
    for (uint32_t i = 0; i < 80000; ++i) {
        dst[i] = src[i];
    }
    src += 80000;
    for (uint32_t rec = 0x008943a0; rec < DAT_00866ecc; rec += 0x160) {
        uint8_t* entry = &GP4_ARRAY(uint8_t, 0x00675a82)[*reinterpret_cast<const uint16_t*>(rec + 0x7a) * 10];
        *reinterpret_cast<uint16_t*>(entry + 6) = *reinterpret_cast<const uint16_t*>(src);
        *reinterpret_cast<uint16_t*>(entry + 8) = *reinterpret_cast<const uint16_t*>(src + 2);
        src += 4;
    }
    uint32_t rec = DAT_00891500;
    do {
        uint8_t* entry = &GP4_ARRAY(uint8_t, 0x00675a82)[*reinterpret_cast<const uint16_t*>(rec + 0x7a) * 10];
        *reinterpret_cast<uint16_t*>(entry + 6) = 0;
        *reinterpret_cast<uint16_t*>(entry + 8) = 0;
        rec += 0x160;
    } while (rec < DAT_00866ef8);
    r->eflags = r->eflags & ~1u;
}
GP4_IMPL(0x0050c05d, FUN_0050c05d, "regs() -> (cf); globals=fuzz:i32; wall=1800; maxinsn=2000000; gfields={0x00866ecc:u32{=0x008944c0,0x00894620}, 0x00866ef8:u32{=0x00891760,0x008918c0}, 0x00891500:u32{=0x00891600}, 0x0089441a*3/0x160:u16[0..3], 0x0089161a*3/0x160:u16[0..3]}")
