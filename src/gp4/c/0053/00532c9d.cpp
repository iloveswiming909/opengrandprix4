#include <gp4/gp4.h>
#include <gp4/flags.h>

// Reloads the options from "f1gstate.tmp" when a backup exists, deletes the file and re-splits
// the replay buffer if its slot count changed (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00532c9d
void __cdecl Quicklaps_RestoreOptionsFromTmpFile(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    const uint8_t flag = GP4_GLOBAL(uint8_t, 0x00827faf);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(flag, 0xffu));
    if (flag == 0xffu) {
        GP4_GLOBAL(uint32_t, 0x00826d11) = 0x00826f1au;
        c.esi = GP4_GLOBAL(uint32_t, 0x00826d11);
        c.eax = (c.eax & 0xffffff00u) | *reinterpret_cast<const uint8_t*>(c.esi + 0x55);
        gp4::call_regs(0x00536823, c);
        gp4::call_regs(0x0052f7ad, c);
        gp4::call_regs(0x0052be10, c);
    }
    c.eax = 1u;
    gp4::call_regs(0x005367b9, c);
    c.eax = gp4::stdcall_<0x005a4942, uint32_t>(0x00826f1au);
    c.edx = 0x00826f1au;
    GP4_GLOBAL(uint8_t, 0x00827faf) = 0u;
    const uint8_t replayOnly = GP4_GLOBAL(uint8_t, 0x007c2e82);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(replayOnly));
    if (replayOnly == 0u) {
        const uint32_t seconds = GP4_GLOBAL(uint16_t, 0x007ad88c);
        c.eax = seconds / 3u;
        c.edx = seconds % 3u;
        c.ecx = 3u;
        const uint32_t slots = GP4_GLOBAL(uint32_t, 0x007a8e1c);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, slots));
        if (c.eax != slots) {
            gp4::call_regs(0x00537508, c);
        }
    }
    *r = c;
}
GP4_IMPL(0x00532c9d, Quicklaps_RestoreOptionsFromTmpFile, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x536823+0x52f7ad+0x52be10+0x5367b9+0x537508; gfields={0x00827faf:u8{=0,0xff,0xff}, 0x007c2e82:u8{=0,0,0xff}, 0x007ad88c:u16{=0,3,30,59}, 0x007a8e1c:u32{=0,1,10,19}, 0x00826f6f:u8[0..8]}")
