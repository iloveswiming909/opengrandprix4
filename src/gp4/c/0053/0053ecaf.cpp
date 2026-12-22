#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwJoyCal_CalibratedAxisMask GP4_GLOBAL(uint8_t, 0x007ab0ec)
#define g_bJoyMenu_Disabled GP4_GLOBAL(uint8_t, 0x007ab17e)
#define g_nLang_CurrentLanguageIndex GP4_GLOBAL(uint32_t, 0x0082ff07)
#define g_nLang_SelectedLanguageIndex GP4_GLOBAL(uint32_t, 0x0082ff0b)
#define g_abMenuSetup_MenuDef GP4_ARRAY(uint8_t, 0x00844f7f)

// pushal; ...; call 0x0053e4db; popal; pushal; ...; push eax; call 0x00503670; popal; ret
//
// Register-preserving menu-item state update. Inside the saved-register frame it builds a
// flag word in eax: bit 0x80 when (g_dwJoyCal_CalibratedAxisMask & 3) != 3 (and it then marks
// g_bJoyMenu_Disabled = 0xff), bit 4 when g_nLang_SelectedLanguageIndex == g_nLang_CurrentLanguageIndex. It runs the item-chain
// flag walk 0x0053e4db with esi = &g_abMenuSetup_MenuDef (the static list node), popal restores every
// register, then it calls the stdcall 0x00503670 with (g_bJoyMenu_Disabled == 0) and popal restores
// the registers again. The caller therefore gets all its registers back unchanged and the
// arithmetic flags are whatever 0x00503670 leaves at its ret.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_abMenuSetup_MenuDef, g_bJoyMenu_Disabled, g_dwJoyCal_CalibratedAxisMask, g_nLang_CurrentLanguageIndex, g_nLang_SelectedLanguageIndex.
// FUNCTION: GP4 0x0053ecaf
void __cdecl MenuSetup_UpdateItemLocks(gp4::Regs* r) {
    uint32_t sel = 0;
    if ((g_dwJoyCal_CalibratedAxisMask & 3u) != 3u) {
        g_bJoyMenu_Disabled = 0xff;
        sel |= 0x80u;
    }
    if (g_nLang_SelectedLanguageIndex == g_nLang_CurrentLanguageIndex)
        sel |= 4u;

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.eax = sel;
    c.edx = g_nLang_SelectedLanguageIndex;
    c.esi = (uint32_t)g_abMenuSetup_MenuDef;
    gp4::call_regs(0x0053e4db, c);          // callee reads only eax/esi; its flags die at the test below

    gp4::Regs d = *r;
    d.st_in = 0;
    d.st_out = 0;
    const uint32_t arg[1] = { g_bJoyMenu_Disabled == 0 ? 1u : 0u };
    gp4::call_regs_stdcall(0x00503670, d, arg);
    r->eflags = gp4::flags::merge(r->eflags, d.eflags);
}
GP4_IMPL(0x0053ecaf, MenuSetup_UpdateItemLocks, "regs() -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x007ab0ec:u32{=0,1,2,3}, 0x0082ff07:u32{=0,1,0xffffffff}, 0x0082ff0b:u32{=0,1,0xffffffff}, 0x007ab17e:u8{=0,1,0xff}, 0x00844f7f:ptr[0x28]:layout=snode2_0053e56a}")
