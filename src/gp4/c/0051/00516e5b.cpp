#include <gp4/gp4.h>

#define g_dwView_FocusCarPtr GP4_GLOBAL(uint8_t*, 0x00679d30)
#define DAT_00891527 GP4_GLOBAL(uint8_t, 0x00891527)
#define DAT_00891528 GP4_GLOBAL(uint8_t, 0x00891528)
#define DAT_007a8e4a GP4_GLOBAL(uint32_t, 0x007a8e4a)
#define DAT_007a8e82 GP4_GLOBAL(uint32_t, 0x007a8e82)
#define DAT_007a8e9a GP4_GLOBAL(uint32_t, 0x007a8e9a)
#define g_nSplitHud_SectorIdx GP4_GLOBAL(uint32_t, 0x0089151c)
#define g_nSplitHud_DeltaShowUntil GP4_GLOBAL(uint32_t, 0x0066fd38)
#define quickLapsMode GP4_GLOBAL(uint8_t, 0x007c2e75)
#define g_nSplitHud_RefTime GP4_GLOBAL(uint32_t, 0x00891514)
#define g_dwHudMsg_ActiveBits GP4_GLOBAL(uint32_t, 0x00852d64)
#define g_bSplitHud_BuiltThisFrame GP4_GLOBAL(uint8_t, 0x00891520)
#define g_nFont_LineHeight GP4_GLOBAL(uint32_t, 0x00833f58)
#define g_nFont_LineGap GP4_GLOBAL(uint32_t, 0x00833f70)
#define g_bHudText_CursorCol GP4_GLOBAL(uint8_t, 0x0088fd94)
#define g_bHudText_CursorRow GP4_GLOBAL(uint8_t, 0x0088fd95)
#define g_bHudText_FineX GP4_GLOBAL(uint8_t, 0x0088fd96)
#define g_bHudText_FineY GP4_GLOBAL(uint8_t, 0x0088fd97)
#define g_bHudText_FgColour GP4_GLOBAL(uint8_t, 0x0088fda0)
#define bestLapOrder GP4_GLOBAL(uint8_t, 0x00675958)
#define DAT_00a4b32c GP4_GLOBAL(uint32_t, 0x00a4b32c)
#define DAT_00a4b330 GP4_GLOBAL(uint32_t, 0x00a4b330)
#define DAT_00a4b334 GP4_GLOBAL(uint32_t, 0x00a4b334)
#define g_apLang3d_TextBlockPtrs GP4_ARRAY(uint32_t, 0x00891bd0)
#define raceClock GP4_GLOBAL(uint32_t, 0x0066d814)

// Builds the HUD line "split of the fastest car" (name + time); CF=1 shown, CF=0 not
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00516e5b
void __cdecl SplitHud_ShowLeaderSplit_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.esi = (uint32_t)g_dwView_FocusCarPtr;
    if ((((const uint8_t*)c.esi)[0x8d] & 2) != 0) goto hide;
    gp4::call_regs(0x004081cc, c);
    if (c.eflags & 1) goto hide;

    DAT_00891527 = 0;
    DAT_00891528 = 0xff;
    DAT_007a8e4a = 1;
    c.esi = (uint32_t)g_dwView_FocusCarPtr;
    gp4::call_regs(0x00516e2a, c);
    g_nSplitHud_SectorIdx = c.eax;
    {
        const uint8_t* car = (const uint8_t*)c.esi;
        if ((car[0x82] & 2) != 0 && (car[0x82] & 8) != 0) {
            if (g_nSplitHud_DeltaShowUntil == 0) {
                uint32_t until = *(const uint32_t*)(car + 0x4c);
                if (g_nSplitHud_SectorIdx == 2 && quickLapsMode != 0) until -= 3000;
                g_nSplitHud_DeltaShowUntil = until;
            }
        } else {
            g_nSplitHud_DeltaShowUntil = 0;
        }
    }
    c.esi = (uint32_t)g_dwView_FocusCarPtr;
    gp4::call_regs(0x00516df4, c);
    if (c.eflags & 1) goto hide;

    g_nSplitHud_RefTime = c.eax;
    g_bSplitHud_BuiltThisFrame = 0xff;
    c.eax = DAT_007a8e9a - 6;
    if ((int32_t)c.eax < 0xc) c.eax = 0xc;
    gp4::call_regs(0x0054cb71, c);
    {
        const uint32_t lineStep = g_nFont_LineHeight + g_nFont_LineGap;
        const uint32_t savedLineStep = DAT_007a8e82;
        DAT_007a8e82 = lineStep;
        c.eax = 0xa;
        gp4::call_regs(0x0051d187, c);
        if ((c.eflags & 1) == 0) {
            c.eax = (c.eax & ~0xffu) | 0x4f;
            gp4::call_regs(0x0051d48e, c);
            c.eax &= ~0xffu;
            gp4::call_regs(0x0051d494, c);
            g_bHudText_CursorCol = 2;
            g_bHudText_CursorRow = 0;
            g_bHudText_FineX = 0;
            g_bHudText_FineY = 0;
            gp4::call_regs(0x00516927, c);
            c.eax = (c.eax & ~0xffu) | bestLapOrder;
            gp4::call_regs(0x0051f2af, c);
            DAT_00a4b32c = c.eax;
            c.esi = c.eax;
            gp4::call_regs(0x00516d94, c);
            uint8_t* text = (uint8_t*)c.edi;
            *text++ = ' ';
            *text++ = ' ';
            *text++ = ' ';
            g_bHudText_FgColour = 0x27;
            *text++ = 2;
            *text++ = g_bHudText_FgColour;
            const uint32_t refTime = g_nSplitHud_RefTime;
            c.eax = refTime;
            c.edx = g_nSplitHud_SectorIdx;
            if (g_nSplitHud_SectorIdx != 2) {
                DAT_00a4b330 = 1;
                c.esi = g_apLang3d_TextBlockPtrs[0x33];
                c.edi = (uint32_t)text;
                gp4::call_regs(0x0051734d, c);
            } else {
                DAT_00a4b330 = 2;
                c.esi = g_apLang3d_TextBlockPtrs[0x32];
                c.edi = (uint32_t)text;
                gp4::call_regs(0x0051734d, c);
            }
            text = (uint8_t*)c.edi;
            *text++ = ' ';
            c.edi = (uint32_t)text;
            c.eax = refTime;
            DAT_00a4b334 = refTime;
            gp4::call_regs(0x00516941, c);
            gp4::cdecl_<0x00516940, void>();
            g_dwHudMsg_ActiveBits = 0x400;
            g_nSplitHud_DeltaShowUntil = raceClock;
        } else {
            c.eax = (c.eax & ~0xffu) | bestLapOrder;
            gp4::call_regs(0x0051f2af, c);
            DAT_00a4b32c = c.eax;
            if (g_nSplitHud_SectorIdx != 2) {
                DAT_00a4b330 = 1;
            } else {
                DAT_00a4b330 = 2;
            }
            DAT_00a4b334 = g_nSplitHud_RefTime;
        }
        c.eax = DAT_007a8e9a;
        gp4::call_regs(0x0054cb71, c);
        DAT_007a8e82 = savedLineStep;
        DAT_007a8e4a = 0;
        DAT_00891528 = 0xff;
    }
    r->eflags |= 1u;
    return;

hide:
    g_nSplitHud_RefTime = 0;
    g_nSplitHud_DeltaShowUntil = 0;
    g_dwHudMsg_ActiveBits &= 0xfffffbff;
    DAT_007a8e4a = 0;
    DAT_00891528 = 0xff;
    r->eflags &= ~1u;
}
GP4_IMPL(0x00516e5b, SplitHud_ShowLeaderSplit_CF, "regs() -> (eax, edx, cf); globals=fuzz:i32+layout=order_00675958+keys_006759c8; gfields={0x00679d30:ptr[0x200]:{*bytes, 0x1c:u32[0..10]}, 0x00891500:u32[0..10],0x0066fd38:u32{=0,1,5000}, 0x007c2e75:u8{=0,1}, 0x006759c8*64/4:u32{0x20000000,100000}}")
