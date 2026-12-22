#include <gp4/gp4.h>

// Closedown helper: runs 0x00537901, and when the mode byte at 0x0081e5d8 is 0xff runs 0x005367b9 with
// eax = 1 and deletes the temporary file "f1gptemp.tmp" (ebx, ecx, edx are preserved around the call).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005374a7
void __cdecl MemBlocks_FreeAllAndDeleteTempFile(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x00537901, c);
    if (GP4_GLOBAL(uint8_t, 0x0081e5d8) == 0xff) {
        c.eax = 1;
        gp4::call_regs(0x005367b9, c);
        gp4::cdecl_<0x005a4942, int32_t>(reinterpret_cast<const char*>(0x008297a0));
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x005374a7, MemBlocks_FreeAllAndDeleteTempFile, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0; globals=fuzz:i32")
