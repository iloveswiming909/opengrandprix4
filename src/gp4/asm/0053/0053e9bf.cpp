#include <gp4/gp4.h>
#include <gp4/flags.h>

// Unreferenced. Opens the menu definition in esi directly: makes it current, counts its items, links
// the arrow-key neighbours, resolves tooltip regions, sets the header/draw hook flags from def +0x11,
// clears bits 0x40/0x80 of every item and draws the menu. (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x0053e9bf
void __cdecl Menu_OpenDirect_ESI_Unreferenced(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.edi = 0x0083e55e;
    c.edx &= 0xffffff00u;
    GP4_GLOBAL(uint32_t, 0x0082fd34) = c.esi;
    GP4_GLOBAL(uint32_t, 0x0082fd62) = 0x0083e55e;
    GP4_GLOBAL(uint8_t, 0x0082fd61) = 0;
    gp4::call_regs(0x0053ca9a, c);
    c.esi = GP4_GLOBAL(uint32_t, 0x0082fd34);
    gp4::call_regs(0x0053e632, c);
    gp4::call_regs(0x0054eb99, c);
    GP4_GLOBAL(uint32_t, 0x0082fd88) = 0;
    GP4_GLOBAL(uint8_t, 0x0081e4fa) = 0;
    const uint8_t* def = reinterpret_cast<const uint8_t*>(GP4_GLOBAL(uint32_t, 0x0082fd34));
    GP4_GLOBAL(uint8_t, 0x0082fd5f) = (def[0x11] & 0x10) ? 0xff : 0;
    const uint8_t hook = (def[0x11] & 8) ? 0xff : 0;
    c.eax = (c.eax & 0xffffff00u) | hook;
    GP4_GLOBAL(uint8_t, 0x0082fd60) = hook;
    GP4_GLOBAL(uint8_t, 0x0082fd78) = 0xff;
    uint8_t* item = reinterpret_cast<uint8_t*>(GP4_GLOBAL(uint32_t, 0x0082fd34));
    while ((item = *reinterpret_cast<uint8_t**>(item)) != 0) {
        item[0x1f] &= 0x3f;
    }
    c.esi = 0;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(0));
    gp4::call_regs(0x0053cd0f, c);
    gp4::call_regs(0x00549d81, c);
    *r = c;
}
GP4_IMPL(0x0053e9bf, Menu_OpenDirect_ESI_Unreferenced, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32{=0x0084300a}, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=keys_0052848b+frames_008174f8+mode_007aafd3+flag_007ab020+cell_0053ae38+drv22_0052d402+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70+list_00549db9+pool_00549db9; gfields={0x0084300a:u32{=0x843040}, 0x00843017:u8{=0,8,0x10,0x18}, 0x00843019:u8{=0,1}, 0x0084301b:u8{=0,8,0x10,0x18}, 0x00843026:u32{=0}, 0x0084302a:u32{=0x54e232}, 0x00843032:u16{=0}, 0x00843040:u32{=0}, 0x0084304c:u8{=1}, 0x0084304d:u8{=0,1,2}, 0x0084304e:u32{=0x81e4f8}, 0x00843056:u32{=0x54e232}, 0x0084305a:u32{=0x54e232}, 0x0084305e:u8{=0x40,0x41,0xc0}, 0x0084305f:u8{=0,1,0x40,0x80}, 0x006698e8:u32{=0,0x84300a,0x84300a}, 0x006698ec:u32{=0x104,0x102,0x103,0xbe}, 0x006698f0:u32{=0,0x667108}, 0x00aa2d40:u32{=0,0x84300a}, 0x00abc08c:u32{=0}, 0x0082fd30:u8{=0,0xff}, 0x0082fd3c:ptr[0x400]:bytes, 0x0082fd52:u32{=1}, 0x0082fd56:u32{=0}, 0x0082fd5e:u8{=0,1}, 0x00aa2d38:u32{=0,0x667108}}; maxinsn=20000000; wall=3600; cases=60")
