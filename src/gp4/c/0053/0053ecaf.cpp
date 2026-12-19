#include <gp4/gp4.h>
#include <gp4/flags.h>

#define DAT_007ab0ec GP4_GLOBAL(uint8_t, 0x007ab0ec)
#define DAT_007ab17e GP4_GLOBAL(uint8_t, 0x007ab17e)
#define DAT_0082ff07 GP4_GLOBAL(uint32_t, 0x0082ff07)
#define DAT_0082ff0b GP4_GLOBAL(uint32_t, 0x0082ff0b)
#define DAT_00844f7f GP4_ARRAY(uint8_t, 0x00844f7f)

// pushal; ...; call 0x0053e4db; popal; pushal; ...; push eax; call 0x00503670; popal; ret
//
// Register-preserving menu-item state update. Inside the saved-register frame it builds a
// flag word in eax: bit 0x80 when (DAT_007ab0ec & 3) != 3 (and it then marks
// DAT_007ab17e = 0xff), bit 4 when DAT_0082ff0b == DAT_0082ff07. It runs the item-chain
// flag walk 0x0053e4db with esi = &DAT_00844f7f (the static list node), popal restores every
// register, then it calls the stdcall 0x00503670 with (DAT_007ab17e == 0) and popal restores
// the registers again. The caller therefore gets all its registers back unchanged and the
// arithmetic flags are whatever 0x00503670 leaves at its ret.
// FUNCTION: GP4 0x0053ecaf
void __cdecl FUN_0053ecaf(gp4::Regs* r) {
    uint32_t sel = 0;
    if ((DAT_007ab0ec & 3u) != 3u) {
        DAT_007ab17e = 0xff;
        sel |= 0x80u;
    }
    if (DAT_0082ff0b == DAT_0082ff07)
        sel |= 4u;

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.eax = sel;
    c.edx = DAT_0082ff0b;
    c.esi = (uint32_t)DAT_00844f7f;
    gp4::call_regs(0x0053e4db, c);          // callee reads only eax/esi; its flags die at the test below

    gp4::Regs d = *r;
    d.st_in = 0;
    d.st_out = 0;
    const uint32_t arg[1] = { DAT_007ab17e == 0 ? 1u : 0u };
    gp4::call_regs_stdcall(0x00503670, d, arg);
    r->eflags = gp4::flags::merge(r->eflags, d.eflags);
}
GP4_IMPL(0x0053ecaf, FUN_0053ecaf, "regs() -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x007ab0ec:u32{=0,1,2,3}, 0x0082ff07:u32{=0,1,0xffffffff}, 0x0082ff0b:u32{=0,1,0xffffffff}, 0x007ab17e:u8{=0,1,0xff}, 0x00844f7f:ptr[0x28]:layout=snode2_0053e56a}")
