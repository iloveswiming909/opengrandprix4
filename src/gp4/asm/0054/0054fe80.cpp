#include <gp4/gp4.h>
#include <gp4/flags.h>

// If a text window box exists ([0x0083e6a2] non-null), stores the new text id (esi on
// entry; the only caller passes 0xc11) into the box, redraws it with 0x0054fee0 and
// waits a frame with 0x00549e2c. pushal/popal keep every register at its entry value;
// the flags are those of `or esi, esi` on the null path, or whatever 0x00549e2c leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054fe80
void __cdecl TextWin_SetTextId_ESI(gp4::Regs* r) {
    const uint32_t box = GP4_GLOBAL(uint32_t, 0x0083e6a2);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(box));
    if (box != 0) {
        GP4_FIELD(uint32_t, box, 0) = r->esi;

        gp4::Regs c = *r;
        c.eax = r->esi;
        c.esi = box;
        gp4::call_regs(0x0054fee0, c);
        gp4::call_regs(0x00549e2c, c);
        r->eflags = gp4::flags::merge(r->eflags, c.eflags);
    }
}
GP4_IMPL(0x0054fe80, TextWin_SetTextId_ESI, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32{=0xc11}, ebp:u32, edi:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+script_0054d798+log_004fd730+textout_0054d211+tbox2_0054fee0; gfields={0x0083e6a2:nptr[0x20]:{0x0:u32, 0x4:u16{=10}, 0x6:u16{=10}, 0x8:u16{=200}, 0xa:u16{=200}}}; emu=skip:win32 PeekMessageA")
