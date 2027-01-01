#include <gp4/gp4.h>

#define DAT_00865c14 GP4_GLOBAL(int32_t, 0x00865c14)
#define DAT_00866dd4 GP4_GLOBAL(int32_t, 0x00866dd4)
#define DAT_00866dd8 GP4_GLOBAL(uint32_t, 0x00866dd8)

// Walks the table of (record pointer, value) pairs at 0x00865c18 from the last entry down, with the
// loop index in [0x00866dd4] and the entry's value in [0x00866dd8]. Records with a byte at +0x86 go
// through 0x0055379f (esi = record), records with a byte at +0x87 through 0x00553854.
// FUNCTION: GP4 0x005538e1
void __cdecl Particles_SpawnAllCarEffects_PerFrame(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x0055399f, c);
    gp4::call_regs(0x004015e8, c);
    DAT_00866dd4 = -1;
    c.edi = (uint32_t)DAT_00865c14;
    uint32_t* const table = GP4_ARRAY(uint32_t, 0x00865c18);
    for (;;) {
        DAT_00866dd4 = DAT_00866dd4 + 1;
        c.edi = c.edi - 1;
        if ((int32_t)c.edi < 0) break;
        c.esi = table[c.edi * 2];
        c.ebx = table[c.edi * 2 + 1];
        DAT_00866dd8 = c.ebx;
        if (*(uint8_t*)(c.esi + 0x86) != 0) gp4::call_regs(0x0055379f, c);
        if (*(uint8_t*)(c.esi + 0x87) != 0) gp4::call_regs(0x00553854, c);
    }
    gp4::call_regs(0x005538a0, c);
    gp4::call_regs(0x005539d1, c);
    *r = c;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x005538e1, Particles_SpawnAllCarEffects_PerFrame, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x55399f+0x4015e8+0x55379f+0x553854+0x5538a0+0x5539d1; gfields={0x00865c14:u32[0..3], 0x00865c18*3/8:ptr[0xe0]:{0x86:u8{=0,1}, 0x87:u8{=0,0x40}}}")
