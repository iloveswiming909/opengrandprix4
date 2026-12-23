#include <gp4/gp4.h>

#define g_nGfxDetail_ActiveFrameRate GP4_GLOBAL(uint32_t, 0x007ad810)
#define g_abNetLink_Cmd15Data_9 GP4_GLOBAL(uint32_t, 0x008270be)

// Draw routine of the frame rate info menu: selected, estimated average and other machines'
// estimated frame rate, one decimal each, then the copy rectangle of the menu record in esi
// (after gp4-decomp's note, deoka31).

static void PutByte(gp4::Regs& r, uint8_t c) {
    *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r.edi)) = c;
    r.edi += 1;
}

static void AppendText(gp4::Regs& r, uint32_t id) {
    r.esi = id;
    gp4::call_regs(0x0054d798, r);
}

// value with one decimal; bh cleared, edx = 1 decimal
static void FormatNumber(gp4::Regs& r) {
    r.ebx &= 0xffff00ffu;
    r.edx = 1;
    gp4::call_regs(0x0054db64, r);
}

// unsigned quotient, 0 when the divisor is 0
static void Divide(gp4::Regs& r, uint32_t dividend, uint32_t divisor) {
    r.eax = divisor > 0 ? dividend / divisor : divisor;
}

// FUNCTION: GP4 0x0053044e
void __cdecl GfxLinkMenu_DrawFrameRateInfo_ESI(gp4::Regs* regs) {
    gp4::Regs r = *regs;
    const uint32_t menu = r.esi;
    r.eax = 0;
    gp4::call_regs(0x0054cb71, r);

    r.edi = 0x00823100;
    PutByte(r, 0x11);
    AppendText(r, 0x397);
    PutByte(r, 0xa);
    PutByte(r, 0x11);
    r.eax = (g_nGfxDetail_ActiveFrameRate << 8) / 0xa00u;
    r.ecx = 0xa00;
    FormatNumber(r);
    AppendText(r, 0x128);
    PutByte(r, 0xa);
    PutByte(r, 0xa);
    PutByte(r, 0x11);
    AppendText(r, 0x391);
    PutByte(r, 0x11);
    gp4::call_regs(0x005318d1, r);
    r.ecx = r.eax;
    Divide(r, 0xa0000u + (r.ecx >> 1), r.ecx);
    FormatNumber(r);
    AppendText(r, 0x393);
    PutByte(r, 0x11);
    AppendText(r, 0x394);
    PutByte(r, 0x11);
    AppendText(r, 0x395);
    PutByte(r, 0x11);
    r.ecx = g_abNetLink_Cmd15Data_9;
    Divide(r, 0xa00u, r.ecx);
    FormatNumber(r);
    AppendText(r, 0x128);

    r.esi = menu;
    r.eax = 0x7c00;
    gp4::call_regs(0x00531af4, r);
    const uint16_t* rect = reinterpret_cast<const uint16_t*>(static_cast<uintptr_t>(r.esi));
    r.ebx = rect[2];
    r.eax = rect[3];
    r.ebp = rect[4];
    r.ecx = rect[5];
    gp4::call_regs(0x00549db9, r);
    gp4::call_regs(0x00531b3d, r);
    gp4::call_regs(0x0054cbd1, r);
    r.esi = 0x00823100;
    gp4::call_regs(0x0054d211, r);
    r.eax = 1;
    gp4::call_regs(0x0054cb71, r);
    *regs = r;
}
GP4_IMPL(0x0053044e, GfxLinkMenu_DrawFrameRateInfo_ESI, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x10]:bytes, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=sel_00531859+rsrec_007ad638+recip_005318d1+list_00549db9; gfields={0x00835ce6:ptr[0x40]:u8{=0x20,0x41,0x42,0x11,0}, 0x0083668a:ptr[0x40]:u8{=0x20,0x41,0x42,0x11,0}, 0x00836692:ptr[0x40]:u8{=0x20,0x41,0x42,0}, 0x00836696:ptr[0x40]:u8{=0x20,0x41,0x42,0}, 0x0083669a:ptr[0x40]:u8{=0x20,0x41,0x42,0}, 0x008366a2:ptr[0x40]:u8{=0x20,0x41,0x42,0}, 0x007ad810:u32{=0,2560,0x1e00,0xa00000,0xffffffff}, 0x008270be:u32{=0,1,30,0xa00,0xffffffff}}")
