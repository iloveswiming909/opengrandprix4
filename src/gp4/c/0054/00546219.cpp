#include <gp4/gp4.h>

// One helper per arm so the compiler keeps both call addresses as written.
static __declspec(noinline) void DrawWithGdi(gp4::Regs& c, const uint32_t (&args)[3]) {
    gp4::call_regs_stdcall(0x005084e0, c, args);
}
static __declspec(noinline) void DrawIntoBuffer(gp4::Regs& c, const uint32_t (&args)[3]) {
    gp4::call_regs_stdcall(0x005465f7, c, args);
}

// Text drawer: draws the string at esi vertically at the cursor pair (x = [0x831560],
// y = [0x831564]) through GDI (0x005084e0) when the byte [0x007ab53c] is zero, else into the
// text buffer (0x005465f7). esi is kept; eax, ecx, edx and the flags come back from the drawer.
// The spec ends the string within 16 bytes and keeps y at or above its length (the buffer writer
// starts y - length rows down).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00546219
void __cdecl Print_SegmentVertical_ESI(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    const uint32_t args[3] = {GP4_GLOBAL(uint32_t, 0x00831560), GP4_GLOBAL(uint32_t, 0x00831564), c.esi};
    if (GP4_GLOBAL(uint8_t, 0x007ab53c) == 0u) {
        DrawWithGdi(c, args);
    } else {
        DrawIntoBuffer(c, args);
    }
    *r = c;
}
GP4_IMPL(0x00546219, Print_SegmentVertical_ESI, "regs(esi:ptr[0x200]:{*bytes, 0x10:u8{=0}}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=cursor_00545f09+surf_0054654a; gfields={0x007ab53c:u8{=0,0,1}, 0x00831560:i32[0..64], 0x00831564:i32[16..32]}; model=0x5084e0+0x5465f7")
