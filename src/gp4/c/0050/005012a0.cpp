#include <gp4/gp4.h>

// Copies six flag bytes (0x00a66388, 0x00a663cc, 0x00a663ac, 0x00a66368, 0x00a663bc, 0x00a664b4) to
// 0x007ad835..3a and clears the dword 0x00abc0f0. The original leaves al/cl/dl as the last
// three bytes read (0x00a66368, 0x00a663bc, 0x00a664b4); the upper register bytes stay as passed.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005012a0
void __cdecl GfxMenu_CopyCfgTogglesToMenuBytes(gp4::Regs* r) {
    uint8_t a = GP4_GLOBAL(uint8_t, 0x00a66388);
    uint8_t c = GP4_GLOBAL(uint8_t, 0x00a663cc);
    uint8_t d = GP4_GLOBAL(uint8_t, 0x00a663ac);
    GP4_GLOBAL(uint8_t, 0x007ad835) = a;
    a = GP4_GLOBAL(uint8_t, 0x00a66368);
    GP4_GLOBAL(uint8_t, 0x007ad836) = c;
    c = GP4_GLOBAL(uint8_t, 0x00a663bc);
    GP4_GLOBAL(uint8_t, 0x007ad837) = d;
    d = GP4_GLOBAL(uint8_t, 0x00a664b4);
    GP4_GLOBAL(uint8_t, 0x007ad838) = a;
    GP4_GLOBAL(uint8_t, 0x007ad839) = c;
    GP4_GLOBAL(uint8_t, 0x007ad83a) = d;
    GP4_GLOBAL(uint32_t, 0x00abc0f0) = 0;
    r->eax = (r->eax & 0xffffff00u) | a;
    r->ecx = (r->ecx & 0xffffff00u) | c;
    r->edx = (r->edx & 0xffffff00u) | d;
}
GP4_IMPL(0x005012a0, GfxMenu_CopyCfgTogglesToMenuBytes, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx); globals=fuzz:i32")
