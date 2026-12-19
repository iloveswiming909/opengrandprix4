#include <gp4/gp4.h>
#include <gp4/flags.h>

#define DAT_00ae6530 GP4_GLOBAL(uint32_t, 0x00ae6530)
#define DAT_00ae6534 GP4_GLOBAL(uint32_t, 0x00ae6534)

// `cmp a, b`: records the flags and returns equality.
static bool Compare(uint32_t a, uint32_t b, uint32_t* flags) {
    *flags = gp4::flags::sub32(a, b);
    return a == b;
}

// Maps the current screen resolution (width DAT_00ae6530, height DAT_00ae6534) to a mode code;
// 0x1c for anything unrecognised. The argument is ignored. Written as a regs routine because
// callers (asm) read ecx (the height) and the flags of the last comparison.
// FUNCTION: GP4 0x00504c60
void __cdecl FUN_00504c60(gp4::Regs* r, int32_t /*arg0*/) {
    const uint32_t width = DAT_00ae6530;
    const uint32_t height = DAT_00ae6534;
    uint32_t flags = 0;
    uint32_t mode = 0x1c;
    if (Compare(width, 0x200, &flags)) {
        if (Compare(height, 0x180, &flags)) mode = 0x13;
    } else if (Compare(width, 0x280, &flags)) {
        if (Compare(height, 0x1e0, &flags)) mode = 0x17;
    } else if (!Compare(width, 0x320, &flags)) {
        if (Compare(width, 0x400, &flags)) {
            if (Compare(height, 0x300, &flags)) mode = 0x1f;
        } else if (Compare(width, 0x500, &flags)) {
            if (Compare(height, 0x400, &flags)) mode = 0x20;
        } else if (Compare(width, 0x640, &flags)) {
            if (Compare(height, 0x4b0, &flags)) mode = 0x20;
        }
    }
    r->eax = mode;
    r->ecx = height;
    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x00504c60, FUN_00504c60, "regs(arg0:i32) -> (eax, ecx, cf, pf, af, zf, sf, of); pop=4; gfields={0x00ae6530:u32{=0x200,0x280,0x320,0x400,0x500,0x640,7}, 0x00ae6534:u32{=0x180,0x1e0,0x300,0x400,0x4b0,7}}")
