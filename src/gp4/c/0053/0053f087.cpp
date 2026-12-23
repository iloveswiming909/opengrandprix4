#include <gp4/gp4.h>

#define g_bMenu_RedrawAllItems GP4_GLOBAL(uint8_t, 0x0081e4fb)
#define g_szChat_InputText GP4_ARRAY(uint8_t, 0x0083055f)
#define g_dwNet_HostPlayerId GP4_GLOBAL(uint32_t, 0x00ae6b64)
#define g_dwNet_LocalPlayerId GP4_GLOBAL(uint32_t, 0x00b1bb40)

// If the typed chat text is not empty, the host adds it to the log and others send packet 0x0a to
// the host; then the text is cleared and the GUI field updated. All registers are preserved
// (pushal/popal). (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x0053f087
void __cdecl Chat_SendTypedMessage(gp4::Regs* r) {
    if (g_szChat_InputText[0] != 0) {
        gp4::Regs c = *r;
        c.st_in = 0;
        c.st_out = 0;
        gp4::call_regs(0x00541a0a, c);
        if ((c.eflags & 0x40u) != 0u) {
            c.esi = 0x0083055fu;
            c.eax = g_dwNet_LocalPlayerId;
            c.ebx = (c.ebx & 0xffffff00u) | 0xffu;
            gp4::call_regs(0x0053eeb7, c);
            g_bMenu_RedrawAllItems = 0xff;
        } else {
            c.eax = (c.eax & 0xffffff00u) | 0x0au;
            c.ebx = g_dwNet_HostPlayerId;
            c.ecx = (c.ecx & 0xffffff00u) | 0xffu;
            c.edx = 0;
            gp4::call_regs(0x005403ca, c);
        }
        g_szChat_InputText[0] = 0;
        gp4::cdecl_<0x004ffbf0, void>();
    }
}
GP4_IMPL(0x0053f087, Chat_SendTypedMessage, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, ebp:u32) -> (eax, ecx); globals=fuzz:i32; gfields={0x0083055f:u8{0,0,0x41,0x20}}")
