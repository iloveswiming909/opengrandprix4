#include <gp4/gp4.h>

// Pushal/popal register routine: every register comes back unchanged, so only the flags left by
// the callees, the memory writes and the callees' effects remain.
// Draws the datalogging graph item: copy rectangle from the menu definition's words, background,
// grid lines, background lap, foreground lap, zoom rectangle, track map.
// The spec keeps the GUI manager null and pins 0x008310b6 (the track-map callee's redraw flag).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005427f9
void __cdecl DatalogGraph_DrawGraph_ItemDraw(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    c.esi = 0x00846640;  // g_abDatalogGraph_Menu_Def
    const gp4::Regs saved = c;

    c.ebx = GP4_GLOBAL(uint16_t, 0x00846644);
    c.eax = GP4_GLOBAL(uint16_t, 0x00846646);
    c.ebp = GP4_GLOBAL(uint16_t, 0x00846648);
    c.ecx = GP4_GLOBAL(uint16_t, 0x0084664a);
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x00531b05, c);
    gp4::cdecl_<0x004fe4d0, void>();
    const uint32_t keep = c.eax;
    c.eax = GP4_GLOBAL(uint32_t, 0x0083132f);
    gp4::call_regs(0x00531af4, c);
    c.eax = keep;
    gp4::call_regs(0x00531b2e, c);
    gp4::call_regs(0x00542aa8, c);

    c.eax = GP4_GLOBAL(uint32_t, 0x008312d0);
    if (static_cast<int32_t>(c.eax) >= 0 && GP4_GLOBAL(uint8_t, 0x008312d5) != 0) {
        c.eax = 0x008312ff;
        GP4_GLOBAL(uint8_t, 0x008312d6) = 0xff;
        c.esi = GP4_GLOBAL(uint32_t, 0x00831383);
        gp4::call_regs(0x00542dfa, c);
    }
    c.eax = GP4_GLOBAL(uint32_t, 0x008312cc);
    if (static_cast<int32_t>(c.eax) >= 0 && GP4_GLOBAL(uint8_t, 0x008312d4) != 0) {
        c.eax = 0x008312ef;
        GP4_GLOBAL(uint8_t, 0x008312d6) = 0;
        c.esi = GP4_GLOBAL(uint32_t, 0x006975cc);
        gp4::call_regs(0x00542dfa, c);
    }

    const uint32_t flags = c.eflags;
    c = saved;
    c.eflags = flags;
    gp4::call_regs(0x00539d99, c);
    if (GP4_GLOBAL(uint8_t, 0x008310b7) == 0) {
        gp4::call_regs(0x005428ab, c);
        gp4::call_regs(0x00531b04, c);
        r->eflags = c.eflags;
    } else {
        gp4::Regs d = c;
        gp4::call_regs(0x005429b2, d);
        gp4::call_regs(0x00531b04, d);
        r->eflags = d.eflags;
    }
}
GP4_IMPL(0x005427f9, DatalogGraph_DrawGraph_ItemDraw, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=bounds_00542c43+grid_00542aa8+list_00549db9+scale_00539d99+strtab_00542da8; gfields={0x00846644*4/2:u16[0..0x400], 0x008310b6:u8{=0}, 0x008310b7:u8{=0,1}, 0x008312d4:u8{=0,1,1}, 0x008312d5:u8{=0,1,1}, 0x008312cc:i32{=-1,0,1}, 0x008312d0:i32{=-1,0,1}, 0x006975cc:ptr[0x400]:{*bytes, 0:u32[0..12]}, 0x00831383:ptr[0x400]:{*bytes, 0:u32[0..12]}, 0x008312db:u32[0..6], 0x0082fcf1:i32{=0,0x4000}, 0x0082fcf5:i32{=0x8000,0xffff}, 0x0082fcd0:u32{=0x2000,0x6000,0xa000}, 0x0082fcd8:u32{=0x3000,0x7000,0xc000}, 0x00abbc8c:f32{=1.0}, 0x00836c46*189/4:ptr[0x10]:{0:u8{=0x41,0x31,0x2d}, 1:u8{=0x41,0x32,0x42}, 2:u8{=0x43,0}}, 0x008310c0:i32[0..70000], 0x008310c4:u32{=100,1000,0xffffff38}, 0x008310cc:i32[0..7340032], 0x008310d0:u32{=0,100,1000,0xffffff38}, 0x0083137b:i32[-100..100], 0x0083137f:i32[-100..100], 0x00831377*4/1:u8[0..24], 0x008310ec*20/20:u32[0..15], 0x008310f0*20/20:u32[0..5], 0x008310f4*20/20:i32[-100..100], 0x008310f8*20/20:i32[-1000..1000], 0x008310fc*20/20:i32[-8388608..8388608]}")
