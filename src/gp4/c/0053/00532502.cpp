#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_828e7c {
    uint32_t done;
    uint32_t total;
};
#pragma pack(pop)

// Transfers ecx bytes of the save buffer [0x007a93e0] over the link: sets the progress record at
// 0x00828e7c (done = 0, total = ecx + 0x9a0), pushes two menu-stack records (al = 1 for 0x00827f6e,
// al = 2 for the progress record), sends the block with command 1Ch from the controlling side, exchanges
// the 0x528-byte block both ways and pops both records. Registers and flags are the last pop's.
// FUNCTION: GP4 0x00532502
void __cdecl FUN_00532502(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    const uint32_t length = c.ecx;
    c.ecx = length + 0x9a0u;
    Unknown_828e7c* progress = &GP4_GLOBAL(Unknown_828e7c, 0x00828e7c);
    progress->done = 0u;
    progress->total = c.ecx;
    c.esi = 0x00827f6eu;
    c.eax = (c.eax & 0xffffff00u) | 1u;
    gp4::call_regs(0x0054faff, c);
    c.esi = 0x00828e7cu;
    c.eax = (c.eax & 0xffffff00u) | 2u;
    gp4::call_regs(0x0054faff, c);
    c.ecx = length;
    c.ebx = GP4_GLOBAL(uint32_t, 0x007a93e0);
    gp4::call_regs(0x0054b6ff, c);
    c.edx = (c.edx & 0xffffff00u) | 0x1cu;
    gp4::call_regs(0x0054b10c, c);
    gp4::call_regs(0x0054b772, c);
    gp4::call_regs(0x0054fb87, c);
    gp4::call_regs(0x0054fb87, c);
    *r = c;
}
GP4_IMPL(0x00532502, FUN_00532502, "regs(eax:u32, ebx:u32, ecx:u32{=0,4,14,0xf6,0xf7,0xf8,0x32e,0x528}, edx:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=state_0054b978+mode_007aafd3+drv22_0052d402+trk_007ad894+circ_007adb50+stamp_00535a20+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70+case_0054fd4d+list_00549db9+tbl_0054fbfb+pop_005328eb+script_0054d798; gfields={0x0083e55c:u8{=0},0x0081cd90:u8{=0xff},0x0082fd70:u32{=1,5,100},0x00827f6e:i32{=-1,0,5,0x20,0x100},0x00827f72:i32{=-1,0,5,0x20,0x100},0x00827f76:u32{=0,1,2,3},0x00828e84:u32{=0,1,2,3},0x00835846*4/4:u32{=0x0064503c},0x007aafe1:u8{=0,0xff,0xff},0x007a93e0:ptr[0x600]:bytes,0x007aafd3:u8{=0xff,0xff,0xff,0},0x007aafd9:u8{=0xff},0x007aafdb:u8{=0,1},0x007ab1a0:u8{=0,0xff},0x00b1c8c8:u32{=1},0x007ab4b8:u32{=1},0x007aafd0:u8{=0},0x007a97b0:u8{=0},0x007aafda:u8{=0,0,0,1},0x007aafe0:u8{=0,0,0,0xff},0x00b1bb4c:u32{=0},0x00824570*4/4:u32,0x0083321d:u32{=0x0054ac83},0x00833239:u32{=0x0054ba6b,0x0054a5c9}}; maxinsn=40000000; wall=3600; model=0x54b10c+0x54b772+0x54faff+0x54fb87")
