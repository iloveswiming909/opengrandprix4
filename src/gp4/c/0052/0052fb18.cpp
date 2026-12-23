#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws the replay-length slider: the bar, then g_nReplay_LengthSeconds as h:mm:ss followed by the
// item's text, printed at the cursor. All registers are preserved; the flags are the last callee's.
// Name: provisional, from gp4-decomp by deoka31 (MIT).
// FUNCTION: GP4 0x0052fb18
void __cdecl GfxMenu_DrawReplayLengthHMS_ESI(gp4::Regs* r) {
    const uint8_t* item = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->esi));
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = 0;
    gp4::call_regs(0x0054cb71, c);

    c.eax = 0x7fff;
    const uint8_t flag = static_cast<uint8_t>(item[0x1f] & 0x20u);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(flag));
    if (flag != 0) {
        c.eax = 0x318;
    }
    gp4::call_regs(0x0054cc96, c);
    gp4::call_regs(0x0053a805, c);

    const uint32_t left = *reinterpret_cast<const uint16_t*>(item + 4);
    const uint32_t right = *reinterpret_cast<const uint16_t*>(item + 8);
    const uint32_t centre = (left + right) >> 1;
    c.ebp = right;
    c.eflags = gp4::flags::merge(c.eflags,
        gp4::flags::logic32(centre) | ((left + right) & 1u));

    const uint32_t seconds = GP4_GLOBAL(uint16_t, 0x007ad88c);
    const uint32_t rest = seconds % 0xe10u;
    c.eax = seconds / 0xe10u;
    c.ebx = 0x10;
    c.edx = 0;
    c.edi = 0x00823100;
    gp4::call_regs(0x0054db64, c);
    *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(c.edi)) = 0x3a;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::inc32(c.edi, c.eflags));
    ++c.edi;

    c.eax = rest / 0x3cu;
    c.ebx = 0x4030;
    c.ecx = (c.ecx & 0xffffff00u) | 2u;
    c.edx = 0;
    gp4::call_regs(0x0054db64, c);
    *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(c.edi)) = 0x3a;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::inc32(c.edi, c.eflags));
    ++c.edi;

    c.eax = rest % 0x3cu;
    c.ebx = (c.ebx & 0xffff0000u) | 0x4030u;
    c.ecx = (c.ecx & 0xffffff00u) | 2u;
    c.edx = 0;
    gp4::call_regs(0x0054db64, c);

    c.esi = *reinterpret_cast<const uint32_t*>(item + 0x12);
    gp4::call_regs(0x0054d798, c);

    c.ebx = centre;
    c.esi = 0x00823100;
    gp4::call_regs(0x0054d707, c);
    gp4::call_regs(0x0054d211, c);

    c.eax = 1;
    gp4::call_regs(0x0054cb71, c);

    r->eflags = c.eflags;
}
GP4_IMPL(0x0052fb18, GfxMenu_DrawReplayLengthHMS_ESI, "regs(esi:u32{=0x843040,0x843066,0x84308c,0x8430b2}, eax:u32, ebx:u32, ecx:u32, edx:u32, ebp:u32, edi:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=menu_0084300a+list_00549db9+pool_00549db9+textout_0054d211+script_all_00835846; gfields={0x007ad88c:u16, 0x0084305f:u8, 0x00843085:u8, 0x008430ab:u8, 0x008430d1:u8, 0x00843052:u32{=0,1,2,3,5,6,7}, 0x00843078:u32{=0,1,2,3,5,6,7}, 0x0084309e:u32{=0,1,2,3,5,6,7}, 0x008430c4:u32{=0,1,2,3,5,6,7}}")
