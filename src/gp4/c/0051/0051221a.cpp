#include <gp4/gp4.h>

// Offset of the replay-only flag byte inside the save buffer.
static __declspec(noinline) uint32_t ReplayOnlyFlagOffset(uint32_t field, uint32_t start) {
    return field - start;
}

// If the save buffer's replay-only-file byte is 0xff, dispatches command 0x42 and returns CF = 0;
// otherwise CF = 1. All registers are preserved (pushal/popal).
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x0051221a
void __cdecl SaveBuf_IfReplayOnlySaveBackupOptions_CF(gp4::Regs* r) {
    const uint32_t slot = ReplayOnlyFlagOffset(0x007c2e82u, 0x007ad890u) + GP4_GLOBAL(uint32_t, 0x007a93e0);
    if (*reinterpret_cast<const uint8_t*>(slot) == 0xff) {
        gp4::Regs c = *r;
        c.st_in = 0;
        c.st_out = 0;
        c.esi = slot;
        c.eax = (c.eax & 0xffff0000u) | 0x42u;
        gp4::call_regs(0x00531f9c, c);
        r->eflags &= ~1u;
    } else {
        r->eflags |= 1u;
    }
}
GP4_IMPL(0x0051221a, SaveBuf_IfReplayOnlySaveBackupOptions_CF,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf); globals=fuzz:i32+layout=list_00549db9+pool_00549db9+textout_0054d211+surfcopy_00549d55; cases=40; wall=1800; gfields={0x007a93e0:ptr[0x155fa]:{0x155f2:u8{=0,0xff}}, 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920}")
