#include <gp4/gp4.h>

// Weather pattern loader: picks the seed byte (cached in 0x007ad8b3 once 0x007c2e70 is set), points the
// file name slot at "maps\resources\weather\wpatt1.jam", looks the extension up and, when the file is
// found and fits (<= 0x8024 bytes), loads it to 0x0094c000. pushal/popal restore every register;
// the result is carry set on failure, clear on success.
// FUNCTION: GP4 0x0051d036
void __cdecl TexLoad_LoadWeatherPatternRainMap_CF(gp4::Regs* r) {
    const gp4::Regs in = *r;
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    bool fail = true;

    if (GP4_GLOBAL(uint16_t, 0x007c2e70) == 0) {
        gp4::call_regs(0x0040b53b, c);
        GP4_GLOBAL(uint8_t, 0x007ad8b3) = (uint8_t)c.eax;
    } else {
        c.eax = GP4_GLOBAL(uint8_t, 0x007ad8b3);
    }
    GP4_GLOBAL(uint32_t, 0x00a69878) = c.eax;
    GP4_GLOBAL(uint32_t, 0x00a6987c) = 0x0081744cu;
    gp4::call_regs(0x004c8cd0, c);
    c.eax = in.eax; c.ebx = in.ebx; c.ecx = in.ecx; c.edx = in.edx;
    c.esi = in.esi; c.edi = in.edi; c.ebp = in.ebp;

    c.eax = 0x0081744cu;
    gp4::call_regs(0x0051d108, c);
    if ((c.eflags & gp4::CF) == 0 && GP4_GLOBAL(uint8_t, 0x009e1b1c) == 0) {
        c.edx = 0x0094c000u;
        gp4::call_regs(0x0051cf63, c);
        if ((c.eflags & gp4::CF) == 0) {
            c.edx = 0x00954024u - 0x0094c000u;
            if (!(c.edx < GP4_GLOBAL(uint32_t, 0x009e7d3c))) {
                c.edx = 0x0094c000u;
                c.ecx = (GP4_GLOBAL(uint32_t, 0x009e7d3c) + 3u) & 0xfffffffcu;
                gp4::call_regs(0x0051cf39, c);
                GP4_GLOBAL(uint32_t, 0x0094c004) = 0x0094c024u;
                fail = false;
            }
        }
    }
    gp4::call_regs(0x0040bc4a, c);
    r->eax = in.eax; r->ebx = in.ebx; r->ecx = in.ecx; r->edx = in.edx;
    r->esi = in.esi; r->edi = in.edi; r->ebp = in.ebp;
    r->eflags = fail ? (c.eflags | gp4::CF) : (c.eflags & ~gp4::CF);
}
GP4_IMPL(0x0051d036, TexLoad_LoadWeatherPatternRainMap_CF, "regs() -> (eax, ecx, edx, cf); gfields={0x007c2e70:u16{=0,1}, 0x007ad8b3:u8[0..2], 0x00a51fd0:ptr[0x40500]:{0x40490:u32{=0}}, 0x009e1b1c:u8{=0,0,1}, 0x009e7d3c:u32{=0x20,0x100,0x8024,0x8025,0x9000}}; model=0x4c8cd0+0x51cf39+0x51cf63")
