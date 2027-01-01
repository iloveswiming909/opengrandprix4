#include <gp4/gp4.h>
#include <gp4/flags.h>

#define trackIndex GP4_GLOBAL(uint32_t, 0x007ad894)
#define g_bCarSetupTrk_SetupType GP4_GLOBAL(uint8_t, 0x0081d1d4)

// Draw routine of the info text on the Quicklaps setup screen for the item record in esi (words +4, +6, +8, +0xa):
// "Car selected setup is for - <type>" and "Racing at - <circuit> - <country>". pushal/popal wrapper: only the
// flags of the closing 0x004fd620 call escape (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00529cc9
void __cdecl QuicklapsSetup_InfoText_Draw(gp4::Regs* r) {
    const uint32_t item = r->esi;
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = 4u;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    c.eax = (c.eax & 0xffffff00u) | 1u;
    gp4::call_regs(0x0054cb4a, c);

    c.ebx = GP4_FIELD(uint16_t, item, 4);
    c.eax = GP4_FIELD(uint16_t, item, 6);
    c.ebp = GP4_FIELD(uint16_t, item, 8);
    c.ecx = GP4_FIELD(uint16_t, item, 0xa);
    gp4::call_regs(0x00531b3d, c);
    gp4::call_regs(0x00549db9, c);
    c.ebx = (c.ebx + c.ebp) >> 1;

    gp4::Regs saved = c;
    c.esi = 0xb32u;
    c.edi = 0x00823200u;
    gp4::call_regs(0x0054d798, c);
    c.esi = g_bCarSetupTrk_SetupType + 0x1adu;
    gp4::call_regs(0x0054d798, c);
    saved.eflags = c.eflags;
    c = saved;

    c.eax += 7u;
    gp4::call_regs(0x0054cbd1, c);
    c.esi = 0x00823200u;
    gp4::call_regs(0x0054d707, c);
    gp4::call_regs(0x0054d211, c);
    saved.eflags = c.eflags;
    c = saved;

    c.esi = 0xb33u;
    c.edi = 0x00823200u;
    gp4::call_regs(0x0054d798, c);
    c.eax += 0x1au;
    gp4::call_regs(0x0054cbd1, c);
    c.esi = trackIndex + 0xa7cu;
    gp4::call_regs(0x0054d1ad, c);
    gp4::call_regs(0x0054d7c0, c);
    c.esi = 0xb3u;
    gp4::call_regs(0x0054d798, c);
    c.esi = trackIndex + 0xac0u;
    gp4::call_regs(0x0054d1ad, c);
    gp4::call_regs(0x0054d7c0, c);

    c.esi = 0x00823200u;
    gp4::call_regs(0x0054d707, c);
    gp4::call_regs(0x0054d211, c);
    c.eax &= 0xffffff00u;
    gp4::call_regs(0x0054cb4a, c);
    gp4::call_regs(0x004fd620, c);

    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00529cc9, QuicklapsSetup_InfoText_Draw, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, ebp:u32, esi:ptr[0x20]:{4:u16[0..300], 6:u16[0..300], 8:u16[0..300], 0xa:u16[0..300]}, edi:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54cc96+0x549db9+0x54d798+0x54cbd1+0x54d211+0x54d1ad+0x54d7c0+0x4fd620; gfields={0x007ad894:u32[0..16], 0x0081d1d4:u8{=0,1,2,3}}")
