#include <gp4/gp4.h>

#define g_bNetLink_LocalDialogActive GP4_GLOBAL(uint8_t, 0x007aafe0)
#define g_abTextScratchA_0x100 GP4_ARRAY(char, 0x00823200)
#define DAT_00b1c7f0 GP4_GLOBAL(void*, 0x00b1c7f0)

// "CD not present" message box with Retry / Cancel: result 0 on retry (box returns 4), else 1.
// The entry eax and edx reach 0x0054b0ea; the dialog-active flag is saved in dl around the box.
// Name: provisional, from gp4-decomp by deoka31 (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x005369ae
void __cdecl CdDrive_AskInsertCdRetryCancel_RetEAX(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.edx = (r->edx & 0xffffff00u) | g_bNetLink_LocalDialogActive;
    const uint32_t saved_edx = c.edx;
    g_bNetLink_LocalDialogActive = 0xff;
    gp4::call_regs(0x0054b0ea, c);

    c.esi = 0xb49;
    gp4::call_regs(0x0054d1ad, c);
    {
        const char* s = reinterpret_cast<const char*>(c.esi);
        char* d = g_abTextScratchA_0x100;
        char ch;
        do {
            ch = *s++;
            if (ch != 0x11) {
                *d++ = ch;
            }
        } while (ch != 0);
    }

    gp4::cdecl_<0x0050a1a0, uint8_t>();

    c.esi = 0xb1;
    gp4::call_regs(0x0054d1ad, c);
    const int mb = gp4::stdcall_<0x005a4960, int>(DAT_00b1c7f0, g_abTextScratchA_0x100,
                                                  reinterpret_cast<const char*>(c.esi), 0x35u, 9u);
    r->esi = c.esi;                                // left as the caption pointer
    r->edi = 0x00823200;

    c.eax = static_cast<uint32_t>(mb);
    gp4::call_regs(0x0050a230, c);

    c.eax = (mb == 4) ? 0u : 1u;
    c.edx = saved_edx;
    gp4::call_regs(0x0054b0ea, c);
    g_bNetLink_LocalDialogActive = static_cast<uint8_t>(saved_edx);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x005369ae, CdDrive_AskInsertCdRetryCancel_RetEAX, "regs(eax:u32, edx:u32) -> (eax, ecx, edx); globals=fuzz:i32; gfields={0x0083856a:ptr[64]:layout=msgtxt_00536920, 0x00835b0a:ptr[64]:layout=msgtxt_00536920}")
