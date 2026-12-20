#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws up to six menu items (0xc bytes each, kind byte 1 = drawable) and, when more than 13 slots are
// requested, a footer line built by 0x004fdd40 from the text pointer at 0x00836912.
static __declspec(noinline) void drawItem(uint8_t* item, uint32_t index) {
    gp4::stdcall_<0x004ff640, void>(item, 0x1533, index);
}

static __declspec(noinline) void footer(gp4::Regs& c, uint32_t index) {
    uint8_t buf[0x100];
    const uint32_t a1[3] = {0x1533, index, 0xffffff00u};
    gp4::call_regs_cdecl(0x005b4e30, c, a1);
    gp4::stdcall_<0x004fdd40, void>(GP4_GLOBAL(uint8_t*, 0x00836912), buf, 0x100, 0);
    const uint32_t a2[4] = {0x1533, index, 0, (uint32_t)(uintptr_t)buf};
    gp4::call_regs_cdecl(0x005b4620, c, a2);
}

// FUNCTION: GP4 0x004ff590
void __cdecl FUN_004ff590(gp4::Regs* r, uint8_t* items, uint32_t count) {
    gp4::Regs c = *r;
    uint32_t n = (count + 1) >> 1;
    if (n > 6) n = 6;
    const uint32_t a0[1] = {0x1533};
    gp4::call_regs_cdecl(0x005b4650, c, a0);
    uint32_t i = 0;
    if (n != 0) {
        do {
            if (*items == 1) {
                drawItem(items, i);
                i++;
            }
            items += 0xc;
        } while (i < n);
    }
    if (count > 0xd) footer(c, i + 1);
    *r = c;
}
GP4_IMPL(0x004ff590, FUN_004ff590, "regs(eax:u32, arg0:ptr[0x110]:{0*21/12:u8{=1,1,1,0}, 2*21/12:u8{=0,1}, 3*21/12:u8{=0x41,0x42}, 4*21/12:nptr[0x10]:u16{=0,1,2}, 8*21/12:u32[0..3]}, arg1:i32[0..15]) -> (eax, cf, pf, af, zf, sf, of); pop=8; gfields={0x00836912:ptr[0x40]:u8{=0x41,0x20,0}}")
