#include <gp4/gp4.h>
#include <gp4/flags.h>

// Kept out of line so the two tail calls keep their own addresses instead of merging into one call.
static __declspec(noinline) void toReset(gp4::Regs& c) { gp4::call_regs(0x00512311, c); }
static __declspec(noinline) void toShared(gp4::Regs& c) { gp4::call_regs(0x0051245c, c); }

// Case body of the state machine 0x00512311: runs the dispatcher command 0x56 with the mask word
// [0x007a9100] = 0xffffffdf. Any state other than 1 in [0x007ab020] continues in the state reset
// 0x00512311 (a tail jump). With state 1 it falls through into 0x0051245c, a block of its own that the
// case body 0x0051248c also jumps to (it sets the selection flag and picks the next case through a
// two-entry table). One register block is threaded through every call; the flags are those of the
// last writer on the path.
// FUNCTION: GP4 0x0051243c
void __cdecl FUN_0051243c(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    GP4_GLOBAL(uint32_t, 0x007a9100) = 0xffffffdfu;
    c.eax = (c.eax & 0xffff0000u) | 0x56u;
    gp4::call_regs(0x00531f9c, c);

    const uint8_t state = GP4_GLOBAL(uint8_t, 0x007ab020);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(state, 1u));
    if (state != 1u) {
        toReset(c);
    } else {
        toShared(c);   // fall-through into the shared block
    }
    *r = c;
}
GP4_IMPL(0x0051243c, FUN_0051243c, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=menu_0084300a+mitems_0053ddbb+save_0053ddbb; gfields={0x007ab020:u8{=0,1,2}}; model=0x512311+0x51245c+0x531f9c")
