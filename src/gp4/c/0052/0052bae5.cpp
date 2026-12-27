#include <gp4/gp4.h>

#define CP  "ptr[0x40]:{*bytes, 0:"
#define CC  "}"
#define CP2 CP CP
#define CP4 CP2 CP2
#define CP8 CP4 CP4
#define CP16 CP8 CP8
#define CP32 CP16 CP16
#define CP54 CP32 CP16 CP4 CP2
#define CC2 CC CC
#define CC4 CC2 CC2
#define CC8 CC4 CC4
#define CC16 CC8 CC8
#define CC32 CC16 CC16
#define CC54 CC32 CC16 CC4 CC2

// Refreshes the menu node list [0x0084d8ec]: runs 0x0052c6be, then (setting byte [0x007ab544] >= 4)
// the full chain of node updaters, else the short form with eax = 0xffff0004, edx = 0x3fffff.
// All registers are saved and restored (pushal/popal); only the flags come from the last callee.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052bae5
void __cdecl ControlsMenu_RefreshAdvancedItems(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x0052c6be, c);
    if (GP4_GLOBAL(uint8_t, 0x007ab544) >= 4) {
        c.eax = 0;
        c.edx = 0;
        c.esi = 0x0084d8ec;
        gp4::call_regs(0x0053e4e5, c);
        gp4::call_regs(0x0052bb48, c);
        gp4::call_regs(0x0052bbae, c);
        gp4::call_regs(0x0052bc14, c);
        gp4::call_regs(0x0052bc7a, c);
        gp4::call_regs(0x0052bca4, c);
        gp4::call_regs(0x0052bca5, c);
        gp4::call_regs(0x0052bca6, c);
    } else {
        c.eax = 0xffff0004;
        c.edx = 0x003fffff;
        c.esi = 0x0084d8ec;
        gp4::call_regs(0x0053e4e5, c);
        gp4::call_regs(0x0052bca6, c);
    }
    r->eflags = c.eflags;
}
GP4_IMPL(0x0052bae5, ControlsMenu_RefreshAdvancedItems, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=set_0081d60f+tab_0081dc63+flags_0052bca6+script_0054d798+strs_0052c6be; gfields={0x007ab544:u8{=0,3,4,5}, 0x0084d8ec:" CP54 "u32{=0}" CC54 "}")
