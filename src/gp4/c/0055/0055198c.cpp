#include <gp4/gp4.h>
#include <gp4/flags.h>

// Once-per-session pre-calculation of the trackside objects: switches to view layout 1 at zoom
// 100h with the camera at the origin and zero angles, runs the strip pre-calculation, places the
// object of every marked segment (seg+48h bit 80h) of the main track and the pit lane array, sets
// the bit 20000h marks and restores the old view. pushal/popal: only flags change (after
// gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0055198c
void __cdecl TrackSideObj_PrecalcAllMarkedSegs(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    const uint32_t oldLayout = GP4_GLOBAL(uint32_t, 0x00874f44);
    const uint32_t oldZoom = GP4_GLOBAL(uint32_t, 0x00875278);
    GP4_GLOBAL(uint32_t, 0x00874f44) = 1;
    GP4_GLOBAL(uint32_t, 0x00875278) = 0x100;
    gp4::call_regs(0x00525f6b, c);
    GP4_GLOBAL(uint16_t, 0x00679b90) = 0;
    GP4_GLOBAL(uint16_t, 0x00679b5e) = 0;
    GP4_GLOBAL(uint16_t, 0x00891510) = 0;
    GP4_GLOBAL(int32_t, 0x007a8dd4) = 0;
    GP4_GLOBAL(int32_t, 0x007a8dd8) = 0;
    GP4_GLOBAL(int32_t, 0x007a8ddc) = 0;
    gp4::call_regs(0x0052728c, c);
    gp4::call_regs(0x0051e5b2, c);
    gp4::call_regs(0x005523ce, c);

    c.edi = 0x008943a0u;
    do {
        if (*reinterpret_cast<const uint8_t*>(c.edi + 0x48) & 0x80) {
            gp4::call_regs(0x00551cf8, c);
        }
        c.edi += 0x160;
    } while (GP4_GLOBAL(uint32_t, 0x00866ecc) != c.edi);

    c.edi = GP4_GLOBAL(uint32_t, 0x00891500);
    do {
        if (*reinterpret_cast<const uint8_t*>(c.edi + 0x48) & 0x80) {
            gp4::call_regs(0x00551cf8, c);
        }
        c.edi += 0x160;
    } while (GP4_GLOBAL(uint32_t, 0x00866ef8) != c.edi);

    gp4::call_regs(0x00552499, c);
    GP4_GLOBAL(uint32_t, 0x00875278) = oldZoom;
    GP4_GLOBAL(uint32_t, 0x00874f44) = oldLayout;
    gp4::call_regs(0x00525f6b, c);

    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0055198c, TrackSideObj_PrecalcAllMarkedSegs, "regs(edi:rec[0x8943a0,0x160,0..6]) -> (cf, pf, af, zf, sf, of); globals=layout=geom_008943a0+span_00551227+mask_005520a0+ring_00555b28+state_00552126+rows_0055218f+ends_005523ce; gfields={0x008943e8*34/0x160:u8{=0,0x80,0x81,1}, 0x008943be*34/0x160:u16[0x3ff0..0x3fff], 0x00874f44:u32[0..3], 0x00875278:u32[0x80..0x200], 0x00891500:u32{=0x008943a0,0x00894500,0x00894660,0x008947c0}, 0x00866ef8:u32{=0x00895840,0x008959a0}}")
