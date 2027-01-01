#include <gp4/gp4.h>
#include <gp4/flags.h>

static __declspec(noinline) void RunCommand(gp4::Regs* r, uint32_t opcode)
{
    r->eax = (r->eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

static __declspec(noinline) void RunMainMenu(gp4::Regs* r)
{
    gp4::call_regs(0x00512311, *r);  // GameFlow_RunMainMenuLoop
}

// Shows the link menu; then the race of the network session or, when the session has ended, the main menu. The original
// jumps to both.
// FUNCTION: GP4 0x0051245c
void __cdecl FUN_0051245c(gp4::Regs* r)
{
    enum { kCmdLinkMenu = 0x6f };
    GP4_GLOBAL(uint8_t, 0x007ad8ae) = 0xff;
    RunCommand(r, kCmdLinkMenu);
    const uint32_t item = r->eax < 1 ? 0 : 1;
    // The original leaves the address of its jump table entry in eax.
    r->eax = 0x00512484 + item * 4;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x00512484u));
    if (item == 0) {
        RunMainMenu(r);
    } else {
        gp4::call_regs(0x0051248c, *r);
    }
}
GP4_IMPL(0x0051245c, FUN_0051245c, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5335c7+0x512311+0x51248c")
