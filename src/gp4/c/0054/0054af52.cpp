#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the byte at 0x0082456b is not zero, pops the menu level with 0x0054fb87 (its redraw reaches the
// message pump, PeekMessageA) and clears the byte. Otherwise only the flags of `cmp byte, 0` change.
// Registers and flags come back as the callee leaves them (the `mov byte, 0` does not touch the flags).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054af52
void __cdecl NetLink_CloseRemoteTextWindow_Unreferenced(gp4::Regs* r) {
    const uint32_t cur = GP4_GLOBAL(uint8_t, 0x0082456b);
    const uint32_t cmpFlags = gp4::flags::sub8(cur, 0u);
    if (cur != 0u) {
        gp4::Regs c = *r;
        c.st_in = 0;
        c.st_out = 0;
        c.eflags = gp4::flags::merge(c.eflags, cmpFlags);
        gp4::call_regs(0x0054fb87, c);
        GP4_GLOBAL(uint8_t, 0x0082456b) = 0u;
        *r = c;
        return;
    }
    r->eflags = gp4::flags::merge(r->eflags, cmpFlags);
}
GP4_IMPL(0x0054af52, NetLink_CloseRemoteTextWindow_Unreferenced, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70+case_0054fd4d+list_00549db9+tbl_0054fbfb+pop_005328eb; gfields={0x0082456b:u8{=0,1,0xff}}; wall=3600; emu=skip:win32 PeekMessageA")
