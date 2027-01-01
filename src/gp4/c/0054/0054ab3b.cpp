#include <gp4/gp4.h>
#include <gp4/flags.h>

// Sends the current packet of the link three times again. eax and ecx of the last round are restored from the stack.
// FUNCTION: GP4 0x0054ab3b
void __cdecl NetLink_ResendCurrentPacket3x(gp4::Regs* r)
{
    r->eax = (r->eax & 0xffff0000u) | GP4_GLOBAL(uint8_t, 0x007aafd0);  // g_bNetLink_SeqNo; ah = 0: a repeat
    const uint32_t packet = r->eax;
    for (int left = 3; left > 0; --left) {
        r->ecx = left;
        gp4::call_regs(0x0054b910, *r);  // NetLink_SendHistorySlot_AL_AHresend
        r->eax = packet;
    }
    r->ecx = 0;
}
GP4_IMPL(0x0054ab3b, NetLink_ResendCurrentPacket3x, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54b910")
