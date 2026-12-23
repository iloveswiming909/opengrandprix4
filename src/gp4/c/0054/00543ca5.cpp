#include <gp4/gp4.h>

#define g_szMenuDraw_NumberTextBuf 0x00823100u

// The register-taking callees get the live register file, as in the original.
static void SetCursorColRow(gp4::Regs& c, uint32_t column, uint32_t row) {
    const uint32_t args[2] = {column, row};
    gp4::call_regs_stdcall(0x00546293, c, args);
}
static void SelectHandle(gp4::Regs& c, uintptr_t callee, uint32_t handle) {
    const uint32_t args[1] = {handle};
    gp4::call_regs_stdcall(callee, c, args);
}
static void AppendTextById(gp4::Regs& c, uint32_t id) {
    c.esi = id;
    gp4::call_regs(0x0054d798, c);
}
static void DrawCentred(gp4::Regs& c) {
    c.esi = g_szMenuDraw_NumberTextBuf;
    gp4::call_regs(0x005461b9, c);
}
static void DrawTextById(gp4::Regs& c, uint32_t id) {
    c.esi = id;
    gp4::call_regs(0x0054615d, c);
}

// Draws the current pen box: a diagonal line in the channel pen and a grey frame.
static __declspec(noinline) void DrawLegendBox(gp4::Regs& c) {
    const uint32_t from[2] = {GP4_GLOBAL(uint32_t, 0x0083138b), GP4_GLOBAL(uint32_t, 0x0083138f)};
    gp4::call_regs_stdcall(0x005085e0, c, from);
    const uint32_t to[2] = {GP4_GLOBAL(uint32_t, 0x00831393), GP4_GLOBAL(uint32_t, 0x00831397)};
    gp4::call_regs_stdcall(0x00508610, c, to);
    SelectHandle(c, 0x00546654, GP4_GLOBAL(uint32_t, 0x00b1bf3c));
    const uint32_t rect[4] = {GP4_GLOBAL(uint32_t, 0x0083138b), GP4_GLOBAL(uint32_t, 0x0083138f),
                              GP4_GLOBAL(uint32_t, 0x00831393), GP4_GLOBAL(uint32_t, 0x00831397)};
    gp4::call_regs_stdcall(0x00508640, c, rect);
}

// Heading of the performance graph page: "Performance Display - <track>", "Graph: <preset>", the four
// channel names with a pen legend box each, two rows of small boxes and the two lap information lines.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00543ca5
void __cdecl PerfPrint_DrawTitleLegendAndLapInfo(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    SetCursorColRow(c, 0x28, 0);
    SelectHandle(c, 0x00546636, GP4_GLOBAL(uint32_t, 0x00b1bf78));
    c.edi = g_szMenuDraw_NumberTextBuf;
    AppendTextById(c, 0x357);
    AppendTextById(c, GP4_GLOBAL(uint32_t, 0x007ad894) + 0xaaf);
    DrawCentred(c);

    SelectHandle(c, 0x00546636, GP4_GLOBAL(uint32_t, 0x00b1bf24));
    SetCursorColRow(c, 0x28, 2);
    c.edi = g_szMenuDraw_NumberTextBuf;
    AppendTextById(c, 0x358);
    AppendTextById(c, GP4_GLOBAL(uint32_t, 0x00831357) + 0x4e4);
    DrawCentred(c);

    SetCursorColRow(c, 3, 3);
    DrawTextById(c, GP4_GLOBAL(uint8_t, 0x00831377) + 0x4eb);
    SetCursorColRow(c, 0x17, 3);
    DrawTextById(c, GP4_GLOBAL(uint8_t, 0x00831378) + 0x4eb);
    SetCursorColRow(c, 0x2b, 3);
    DrawTextById(c, GP4_GLOBAL(uint8_t, 0x00831379) + 0x4eb);
    SetCursorColRow(c, 0x3f, 3);
    DrawTextById(c, GP4_GLOBAL(uint8_t, 0x0083137a) + 0x4eb);

    for (uint32_t i = 0; i != 4; ++i) {
        c.ecx = i;
        c.eax = *GP4_ARRAY(uint32_t*, 0x0083130f)[i];
        SelectHandle(c, 0x00546654, c.eax);
        c.ecx = i;
        const uint32_t x = (i * GP4_GLOBAL(uint32_t, 0x00b1bf40)) >> 2;
        GP4_GLOBAL(uint32_t, 0x0083138b) = x;
        GP4_GLOBAL(uint32_t, 0x00831393) =
            GP4_GLOBAL(uint32_t, 0x00b1bf1c) * 3 + GP4_GLOBAL(uint32_t, 0x0083138b);
        const uint32_t y = GP4_GLOBAL(uint32_t, 0x00b1bf80) * 3;
        GP4_GLOBAL(uint32_t, 0x0083138f) = y;
        c.eax = y + GP4_GLOBAL(uint32_t, 0x00b1bf80);
        GP4_GLOBAL(uint32_t, 0x00831397) = c.eax;
        DrawLegendBox(c);
    }

    for (uint32_t i = 0; i != 8; ++i) {
        c.ecx = i;
        c.eax = *GP4_ARRAY(uint32_t*, 0x0083130f)[i];
        SelectHandle(c, 0x00546654, c.eax);
        c.ecx = i;
        const uint32_t x = (i & 3) * 2 * GP4_GLOBAL(uint32_t, 0x00b1bf1c);
        GP4_GLOBAL(uint32_t, 0x0083138b) = x;
        c.ebx = GP4_GLOBAL(uint32_t, 0x00b1bf1c) * 2;
        GP4_GLOBAL(uint32_t, 0x00831393) = x + c.ebx;
        const uint32_t y = ((i >> 2) + 0x2e) * GP4_GLOBAL(uint32_t, 0x00b1bf80);
        GP4_GLOBAL(uint32_t, 0x0083138f) = y;
        c.eax = y + GP4_GLOBAL(uint32_t, 0x00b1bf80);
        GP4_GLOBAL(uint32_t, 0x00831397) = c.eax;
        DrawLegendBox(c);
    }
    c.ecx = 8;

    SetCursorColRow(c, 0, 0x2e);
    c.eax = GP4_GLOBAL(uint32_t, 0x008312cc);
    gp4::call_regs(0x00543f13, c);
    SetCursorColRow(c, 0, 0x2f);
    c.eax = GP4_GLOBAL(uint32_t, 0x008312d0);
    gp4::call_regs(0x00543f13, c);

    // The registers are left as the last callee leaves them.
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
}
GP4_IMPL(0x00543ca5, PerfPrint_DrawTitleLegendAndLapInfo, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, ebp:u32) -> (); globals=fuzz:i32+layout=script_all_00835846+cursor_00545f09+surf_0054654a; gfields={0x00b1bf2c:u32, 0x0082974a:u8, 0x0083130f*8/4:ptr[8]:bytes, 0x00b1bf80:u32{=0,1}, 0x007ad894:u32[0..16], 0x00831357:u32[0..6], 0x00831377*4/1:u8[0..7], 0x008312cc:i32[-1..3], 0x008312d0:i32[-1..3], 0x00836bf2*8/4:ptr[64]:u8{=0,1,2,3,4,5,0x41,0x20}, 0x00830bbb*4/0x20:u8{=0,1,5,0x7f,0xff}, 0x00830bbd*4/0x20:u8{=0,1,2}, 0x00830bc2*4/0x20:u8{=0,5,0x3b}, 0x00830bc3*4/0x20:u8{=0,5,0xb,0xc,0xd,0x17}, 0x00830bc4*4/0x20:u32{=0,1,60000,3661001,0x3e80000}, 0x00830bc8*4/0x20:u32{=0x41424344,0x41424300,0x41204344,0x20202020,0,0x01020304}, 0x00830bcc*4/0x20:u32{=0x45464748,0x45464700,0x45204748}}")
