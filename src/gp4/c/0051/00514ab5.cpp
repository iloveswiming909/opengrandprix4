#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bView_Mode GP4_GLOBAL(uint8_t, 0x0066d7a4)
#define g_dwView_SecondViewActive GP4_GLOBAL(uint32_t, 0x00a53ad0)
#define g_dwView_CockpitCarPtr GP4_GLOBAL(uint32_t, 0x00679d2c)
#define g_dwView_FocusCarPtr GP4_GLOBAL(uint32_t, 0x00679d30)
#define g_bLcdScreen_ChangeRequest GP4_GLOBAL(uint8_t, 0x00893cfa)
#define g_nLcdElem_Index GP4_GLOBAL(uint32_t, 0x0088ff30)
#define g_dwLcdScreen_Mask GP4_GLOBAL(uint32_t, 0x0088ff34)
#define g_dwLcdScreen_PitBoardMask GP4_GLOBAL(uint32_t, 0x00893e7c)
#define DAT_00866130 GP4_GLOBAL(uint32_t, 0x00866130)
#define DAT_0088fdb0 GP4_GLOBAL(uint32_t, 0x0088fdb0)
#define g_bFlagLamps_LastShownMask GP4_GLOBAL(uint8_t, 0x0066d8ab)

// Display-event pump for the viewed car. Unless the master byte [0x0066d7a4] is set it picks a
// car record ([0x679d30] when [0xa53ad0] is nonzero, else the viewed car [0x679d2c], which may be
// null), lets 0x514981 choose the event bit, then walks the record's flag bytes +0x82..+0x8b and
// queues the matching event codes in [0x88ff30] through 0x514152 (or flushes via 0x51402a /
// 0x513ce2 when bit 5 of +0x83, byte [0x893cfa] or bits 6/7 of +0x8b/+0x88 say so). The tail
// notifies 0x521a5a when [0x88ff34] & [0x893e7c] is nonzero and posts codes 0, 0xb, 2, 0xc, 7, 0xa
// through 0x5141b8. Live register inputs ebx/ecx/edi/ebp are forwarded to the regs callees;
// eax/ecx/edx come back from them (eax ends as the AND result).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bFlagLamps_LastShownMask, g_bLcdScreen_ChangeRequest, g_bView_Mode, g_dwLcdScreen_Mask, g_dwLcdScreen_PitBoardMask, g_dwView_CockpitCarPtr, g_dwView_FocusCarPtr, g_dwView_SecondViewActive, g_nLcdElem_Index.
// FUNCTION: GP4 0x00514ab5
void __cdecl LcdScreen_UpdateCockpitLcdPerFrame(gp4::Regs* r) {
    const uint8_t master = g_bView_Mode;
    if (master != 0u) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(master));
        return;
    }
    if (g_dwView_SecondViewActive != 0u) {
        r->esi = g_dwView_FocusCarPtr;
    } else {
        r->esi = g_dwView_CockpitCarPtr;
        if (r->esi == 0u) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
            return;
        }
    }
    const uint8_t* rec = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->esi));
    r->st_in = 0;
    r->st_out = 0;
    gp4::call_regs(0x00514981, *r);

    if ((rec[0x83] & 0x20u) != 0u) {
        gp4::call_regs(0x0051402a, *r);
        gp4::call_regs(0x00513ce2, *r);
        g_bLcdScreen_ChangeRequest = 0u;
    } else if (g_bLcdScreen_ChangeRequest != 0u || (rec[0x8b] & 0x40u) != 0u || (rec[0x88] & 0x80u) != 0u) {
        gp4::call_regs(0x00513ce2, *r);
        g_bLcdScreen_ChangeRequest = 0u;
    } else {
        if ((rec[0x88] & 0x40u) != 0u) { g_nLcdElem_Index = 1;    gp4::call_regs(0x00514152, *r); }
        if ((rec[0x88] & 0x20u) != 0u) { g_nLcdElem_Index = 2;    gp4::call_regs(0x00514152, *r); }
        if ((rec[0x88] & 0x10u) != 0u) { g_nLcdElem_Index = 3;    gp4::call_regs(0x00514152, *r); }
        if ((rec[0x88] & 8u)    != 0u) { g_nLcdElem_Index = 4;    gp4::call_regs(0x00514152, *r); }
        g_nLcdElem_Index = 5;    gp4::call_regs(0x00514152, *r);
        if ((rec[0x88] & 2u)    != 0u) { g_nLcdElem_Index = 6;    gp4::call_regs(0x00514152, *r); }
        g_nLcdElem_Index = 7;    gp4::call_regs(0x00514152, *r);
        g_nLcdElem_Index = 8;    gp4::call_regs(0x00514152, *r);
        g_nLcdElem_Index = 0x1b; gp4::call_regs(0x00514152, *r);
        if ((rec[0x89] & 0x40u) != 0u) { g_nLcdElem_Index = 9;    gp4::call_regs(0x00514152, *r); }
        if ((rec[0x89] & 0x20u) != 0u) { g_nLcdElem_Index = 0xa;  gp4::call_regs(0x00514152, *r); }
        if ((rec[0x89] & 8u)    != 0u) { g_nLcdElem_Index = 0xc;  gp4::call_regs(0x00514152, *r); }
        if ((rec[0x82] & 8u) == 0u) {
            if ((rec[0x89] & 4u) != 0u) { g_nLcdElem_Index = 0xd; gp4::call_regs(0x00514152, *r); }
            if ((rec[0x89] & 2u) != 0u) { g_nLcdElem_Index = 0xe; gp4::call_regs(0x00514152, *r); }
        }
        g_nLcdElem_Index = 0xf;  gp4::call_regs(0x00514152, *r);
        if ((rec[0x8a] & 0x80u) != 0u) { g_nLcdElem_Index = 0x10; gp4::call_regs(0x00514152, *r); }
        if ((rec[0x8a] & 0x20u) != 0u) { g_nLcdElem_Index = 0x12; gp4::call_regs(0x00514152, *r); }
        if ((rec[0x8a] & 0x10u) != 0u) { g_nLcdElem_Index = 0x13; gp4::call_regs(0x00514152, *r); }
        if ((rec[0x8a] & 8u)    != 0u) { g_nLcdElem_Index = 0x15; gp4::call_regs(0x00514152, *r); }
        if ((rec[0x8a] & 4u)    != 0u) { g_nLcdElem_Index = 0x16; gp4::call_regs(0x00514152, *r); }
        if ((rec[0x8a] & 2u)    != 0u) { g_nLcdElem_Index = 0x17; gp4::call_regs(0x00514152, *r); }
        if ((rec[0x8a] & 1u)    != 0u) { g_nLcdElem_Index = 0x18; gp4::call_regs(0x00514152, *r); }
        if ((rec[0x8b] & 0x80u) != 0u) { g_nLcdElem_Index = 0x19; gp4::call_regs(0x00514152, *r); }
        g_nLcdElem_Index = 0x1a; gp4::call_regs(0x00514152, *r);
        if ((g_dwLcdScreen_Mask & g_dwLcdScreen_PitBoardMask) != 0u) {
            DAT_00866130 = 0u;
        }
    }

    const uint32_t pending = g_dwLcdScreen_Mask & g_dwLcdScreen_PitBoardMask;
    r->eax = pending;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(pending));
    if (pending != 0u) {
        gp4::call_regs(0x00521a5a, *r);
    }
    g_nLcdElem_Index = 0;    gp4::call_regs(0x005141b8, *r);
    DAT_0088fdb0 = 0x80000000u;
    g_nLcdElem_Index = 0xb;  gp4::call_regs(0x005141b8, *r);
    g_nLcdElem_Index = 2;    gp4::call_regs(0x005141b8, *r);
    g_bFlagLamps_LastShownMask = 0x80u;
    g_nLcdElem_Index = 0xc;  gp4::call_regs(0x005141b8, *r);
    g_nLcdElem_Index = 7;    gp4::call_regs(0x005141b8, *r);
    g_nLcdElem_Index = 0xa;  gp4::call_regs(0x005141b8, *r);
}
GP4_IMPL(0x00514ab5, LcdScreen_UpdateCockpitLcdPerFrame, "regs(ebx:u32, ecx:u32, edi:ptr[0x40]:bytes, ebp:u32) -> (eax, ecx, edx); globals=layout=links_00521d6f+cursor_005219bb+order_00675958+readout_00515187+glyph_0051d329+h4_005223fe+disp_005141b8+events_00514152+times_00513f45+carno_0066ff6c+cars_004362a9+due_0066ffb0+pair_00514584+bits_005174cb+clock_0066d814+display_00514ab5; gfields={0x00a53ad0:u32{=0,1}, 0x00893cfa:u8{=0,1}, 0x00893e7c:u32{=0,0xffffffff}}")
