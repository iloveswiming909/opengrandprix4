#include <gp4/gp4.h>
#include <gp4/flags.h>

// Close-down. Saves esp (after the ebp push) at 0x008334db and the unused second-exit
// address 0x0054bdbe at 0x008334df, writes "Closedown\n" to the log under pushal/popal,
// and when the byte 0x00b1c8c0 is set and the menu screen buffer 0x00822258 exists it
// clears that screen (colour 0 through 0x00549d26) and posts window message 0x404
// (0x0052cbb3). It then frees the global block at 0x00b1bfac (0x00507ab0), switches
// data logging (0x00829ba3) and hot-lap disk mode (0x00829c68) off, frees all memory
// blocks and the temp file (0x005374a7), frees the .str text buffer (0x0054c91b),
// restores the working directory to the saved game folder 0x0081e6ea when the byte
// 0x0081e5d8 is 0xff (SetCurrentDirectoryA thunk 0x005a48a6, ebx/ecx/edx saved around
// it), closes the log (0x0053733f) and returns 1. Registers and flags thread through
// the callees; ebp is restored by the entry push/pop. The spec pins the log disabled,
// the .str size zero and the memory-block table empty, so those callees run their
// no-work paths here; the screen buffer comes from the surfcopy layout so the clear
// block runs whenever 0x00b1c8c0 is set.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054bd3d
void __cdecl GameClosedown_ReleaseSubsystems(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    const uint32_t entryEax = c.eax, entryEbx = c.ebx, entryEcx = c.ecx, entryEdx = c.edx;
    const uint32_t entryEsi = c.esi, entryEdi = c.edi, entryEbp = c.ebp;

    GP4_GLOBAL(uint32_t, 0x008334db) = gp4_frame_base() + 0x10u;
    GP4_GLOBAL(uint32_t, 0x008334df) = 0x0054bdbeu;

    {
        gp4::Regs w = c;
        w.esi = 0x00833816u;
        gp4::call_regs(0x005373bf, w);
        c.eax = entryEax;
        c.ebx = entryEbx;
        c.ecx = entryEcx;
        c.edx = entryEdx;
        c.esi = entryEsi;
        c.edi = entryEdi;
        c.ebp = entryEbp;
        c.eflags = w.eflags;
    }

    const uint8_t flag = GP4_GLOBAL(uint8_t, 0x00b1c8c0);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(flag, 0u));
    if (flag != 0u) {
        const uint32_t buf = GP4_GLOBAL(uint32_t, 0x00822258);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(buf, 0u));
        if (buf != 0u) {
            gp4::call_regs(0x0054a224, c);
            c.eax = 0u;
            gp4::call_regs(0x00549d26, c);
            gp4::call_regs(0x0052cbb3, c);
        }
    }

    gp4::call_regs(0x00507ab0, c);
    gp4::call_regs(0x0053827a, c);
    gp4::call_regs(0x00538715, c);
    gp4::call_regs(0x005374a7, c);
    gp4::call_regs(0x0054c91b, c);

    const uint8_t saved = GP4_GLOBAL(uint8_t, 0x0081e5d8);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(saved, 0xffu));
    if (saved == 0xffu) {
        const uint32_t sb = c.ebx, sc = c.ecx, sd = c.edx;
        const uint32_t args[1] = {0x0081e6eau};
        gp4::call_regs_stdcall(0x005a48a6, c, args);
        c.ebx = sb;
        c.ecx = sc;
        c.edx = sd;
    }

    gp4::call_regs(0x0053733f, c);
    c.eax = 1u;
    c.ebp = entryEbp;
    *r = c;
}
GP4_IMPL(0x0054bd3d, GameClosedown_ReleaseSubsystems, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax); cases=40; wall=3600; globals=fuzz:i32+layout=surfcopy_00549d55; gfields={0x00b1c8c0:u8{=0,1}, 0x0081e5d8:u8{=0,0xff}, 0x00829778:u8{=0}, 0x00829779:u8{=0}, 0x00838bc8:u32{=0}, 0x00829840:u32{=0xffffffff}, 0x00b1bfac:nptr[0x10]:bytes}")
