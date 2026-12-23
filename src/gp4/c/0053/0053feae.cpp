#include <gp4/gp4.h>

#define g_nChat_LastTypedMsgLineIndex GP4_GLOBAL(uint32_t, 0x0083059f)
#define g_nChat_LastTypedMsgLineIndexSeen GP4_GLOBAL(uint32_t, 0x008305a3)

// Runs the chat menu (esi = 0x00848a8a, g_abChat_MenuDef) after 0x00527f80 (eax = 0x303), then marks the last
// typed message as seen. Registers and flags are what the menu runner leaves (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053feae
void __cdecl ChatMenu_Run(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = 0x303u;
    gp4::call_regs(0x00527f80, c);
    c.esi = 0x00848a8au;
    gp4::call_regs(0x0053c8af, c);
    g_nChat_LastTypedMsgLineIndexSeen = g_nChat_LastTypedMsgLineIndex;
    *r = c;
}
GP4_IMPL(0x0053feae, ChatMenu_Run, "regs(ebx:u32, ecx:u32, edx:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=case_0054fd4d+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70+list_00549db9; gfields={0x00835846*3072/4:u32{=0x0064503c}, 0x00a562e9:u8{=0}, 0x00b1c8c8:u32{=1}, 0x007ab020:u8{=3,4,5}, 0x007aafd3:u8{=0,1}, 0x00831d85:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:bytes}}}}, 0x00831d7d:u32{=0xfe,0xff,0x100}, 0x0083059f:u32, 0x008305a3:u32}; maxinsn=30000000; cases=40; wall=3600")
