#include <gp4/gp4.h>

#define g_abTextScratchA_0x100 GP4_ARRAY(char, 0x00823200)
#define g_abTextScratchB GP4_ARRAY(char, 0x00823300)
#define DAT_00b1c7f0 GP4_GLOBAL(void*, 0x00b1c7f0)

// Resolves the text indices in esi/edi through 0x0054d1ad, copies both strings into
// 0x00823200 / 0x00823300 dropping byte 0x11, runs 0x0050a1a0, then shows the dialog
// 0x005a4960 (MessageBoxExA-shaped, cleans its 5 args): style 0x30 when the entry eax
// is -1 (result 0), else 0x35 with result 0 when the box returns 4, else 1.
// 0x0050a230 runs with the result pushed; eax, ebx, ecx, edx, ebp, esi, edi are the
// pushed entry values afterwards and the flags are what 0x0050a230 leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_abTextScratchA_0x100, g_abTextScratchB.
// FUNCTION: GP4 0x00536920
void __cdecl WinMsgBox_ShowByTextIds_ESI_EDI_EAX(gp4::Regs* r) {
    gp4::Regs c = *r;
    const uint32_t in_eax = r->eax;
    const uint32_t in_edi = r->edi;

    gp4::call_regs(0x0054d1ad, c);                 // esi: index -> string pointer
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

    c.esi = in_edi;                                // entry edi was pushed, popped into esi
    gp4::call_regs(0x0054d1ad, c);
    {
        const char* s = reinterpret_cast<const char*>(c.esi);
        char* d = g_abTextScratchB;
        char ch;
        do {
            ch = *s++;
            if (ch != 0x11) {
                *d++ = ch;
            }
        } while (ch != 0);
    }

    gp4::cdecl_<0x0050a1a0, int>();                // return discarded by pop eax

    uint32_t result;
    if (static_cast<int32_t>(in_eax) == -1) {      // cmp on the entry eax (pushed at entry)
        gp4::stdcall_<0x005a4960, int>(DAT_00b1c7f0, g_abTextScratchA_0x100, g_abTextScratchB, 0x30u, 9u);
        result = 0;
    } else {
        const int mb = gp4::stdcall_<0x005a4960, int>(DAT_00b1c7f0, g_abTextScratchA_0x100, g_abTextScratchB, 0x35u, 9u);
        result = (mb == 4) ? 0u : 1u;
    }

    gp4::call_regs(0x0050a230, c);                 // leaves eax/ecx/edx/flags; eax re-popped below
    c.eax = result;
    c.ebx = r->ebx;
    c.ecx = r->ecx;
    c.edx = r->edx;
    c.ebp = r->ebp;
    c.esi = r->esi;
    c.edi = r->edi;
    *r = c;
}
GP4_IMPL(0x00536920, WinMsgBox_ShowByTextIds_ESI_EDI_EAX, "regs(eax:i32{=-1,0,1}, esi:u32[0..0x3ff], edi:u32[0..0x3ff]) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920}")
