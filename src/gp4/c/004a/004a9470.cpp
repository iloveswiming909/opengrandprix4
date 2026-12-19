#include <gp4/gp4.h>

// Stores a packed colour for palette slot `index` in the table at 0x00a64808. With `mode` 0 the 16-bit
// R5G6B5 `colour` is widened to 8 bits per channel (low bits zero); otherwise the colour is built from
// the per-track base triple at 0x0064ad68 (12-byte records indexed by 0x007ad894) plus a grey step of
// (colour & 0x1f) * 8, +4 on even slots. The caller also reads the leftover eax/ecx/edx.
// FUNCTION: GP4 0x004a9470
void __cdecl FUN_004a9470(gp4::Regs* r, uint32_t index, uint32_t colour, char mode) {
    if (mode == 0) {
        const uint32_t c = colour & 0xffff;
        const uint32_t mid = (c & 0x7e0) + (c & 0xf800) * 8;
        const uint32_t packed = ((c & 0x1f) + mid * 4) * 8;
        GP4_ARRAY(uint32_t, 0x00a64808)[index] = packed;
        r->eax = index;
        r->ecx = mid;
        r->edx = packed;
        return;
    }
    uint32_t step = (colour & 0x1f) * 8;
    if ((index & 1) == 0) step += 4;
    const uint32_t* rec = reinterpret_cast<const uint32_t*>(0x0064ad68 + GP4_GLOBAL(int32_t, 0x007ad894) * 12);
    const uint32_t grey = step * 0x10101;
    GP4_ARRAY(uint32_t, 0x00a64808)[index] = (rec[0] * 0x100 + rec[1]) * 0x100 + rec[2] + grey;
    r->eax = grey;
    r->ecx = step;
    r->edx = index;
}
GP4_IMPL(0x004a9470, FUN_004a9470, "regs(eax:u32, arg0:u32[0..255], arg1:u32, arg2:u8{=0,1}) -> (eax, ecx, edx); pop=0; globals=fuzz:i32; gfields={0x007ad894:u32[0..3]}")
