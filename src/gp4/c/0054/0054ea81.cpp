#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bMenu_PopupNestDepth GP4_GLOBAL(uint8_t, 0x0082fd6c)
#define g_dwMenu_CurrentMenuDefPtr GP4_GLOBAL(uint32_t, 0x0082fd34)

// Icon bar handler for "disconnect", only acting while linked (flag byte 0xff). Message 1 (edx) clears bit 7
// of the item byte +0x1f. Message 5, with no popup open and outside the link setup menu, asks whether to
// disconnect: yes sends the idle packet, resends it, waits and disconnects (the popup depth stays raised);
// no lowers the depth again and updates the icon locks. edx is 0 on exit except for other messages.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054ea81
void __cdecl IconBar_Handler2_Disconnect(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    const uint8_t linked = g_bNetLink_IsConnected;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(linked, 0xffu));
    if (linked != 0xffu) {
        c.edx = 0u;
    } else if (c.edx == 1u) {
        uint8_t* item = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(c.esi));
        item[0x1f] = static_cast<uint8_t>(item[0x1f] & 0x7fu);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(item[0x1f]));
        c.edx = 0u;
    } else {
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.edx, 5u));
        if (c.edx == 5u) {
            const uint32_t message = c.edx;
            const uint8_t depth = g_bMenu_PopupNestDepth;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(depth, 0u));
            if (depth == 0u) {
                const uint32_t menu = g_dwMenu_CurrentMenuDefPtr;
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(menu, 0x008479aeu));
                if (menu != 0x008479aeu) {
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::inc32(g_bMenu_PopupNestDepth, c.eflags));
                    g_bMenu_PopupNestDepth = static_cast<uint8_t>(g_bMenu_PopupNestDepth + 1u);
                    c.esi = 0x0083318cu;
                    gp4::call_regs(0x0053c8c8, c);
                    const uint32_t answer = c.eax & 0xffu;
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(answer, 0u));
                    if (answer != 0u) {
                        gp4::call_regs(0x0054ac83, c);
                        gp4::call_regs(0x0054ab3b, c);
                        gp4::call_regs(0x0054a2c3, c);
                        gp4::call_regs(0x0054a25d, c);
                        c.eflags |= 1u;
                    } else {
                        const uint8_t raised = g_bMenu_PopupNestDepth;
                        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(raised, 1u) & ~1u);
                        g_bMenu_PopupNestDepth = static_cast<uint8_t>(raised - 1u);
                        gp4::call_regs(0x0054eb70, c);
                    }
                }
            }
            c.edx = message;
        }
    }
    *r = c;
}
GP4_IMPL(0x0054ea81, IconBar_Handler2_Disconnect, "regs(edx:u32{=1,5,2}, esi:ptr[0x28]:bytes) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=case_0054fd4d+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70+mode_007aafd3+list_00549db9; maxinsn=40000000; seed=3; gfields={0x00a562e9:u8{=0,1}, 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234},0x0082fd6c:u8{=0,1}, 0x0082fd34:u32{=0,0x008479ae}}; emu=skip:win32 PeekMessageA")
