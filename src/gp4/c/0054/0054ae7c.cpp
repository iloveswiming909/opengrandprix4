#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kIsConnected = 0x007aafd3;  // g_bNetLink_IsConnected
static const uint32_t kHasControl = 0x007ab1a0;   // g_bNetLink_ThisMachineHasControl

// Swaps the control of the menus: the machine that has it waits for its turn and sends command 0A, the other one waits
// for the partner's turn and sends an idle packet. Returns CF set when the link is lost.
// FUNCTION: GP4 0x0054ae7c
void __cdecl NetLink_SwapControl_Cmd0A_CF(gp4::Regs* r)
{
    if (GP4_GLOBAL(uint8_t, kHasControl) == 0xff) {
        gp4::call_regs(0x0054a848, *r);  // NetLink_WaitUntilHoldingTurnToken_CF
        if (GP4_GLOBAL(uint8_t, kIsConnected) == 0xff) {
            GP4_GLOBAL(uint8_t, kHasControl) = 0;
            r->eax = (r->eax & 0xffffff00u) | 0x0au;
            gp4::call_regs(0x0054ac8b, *r);  // NetLink_SendCommand_AL
            gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
        }
    } else {
        gp4::call_regs(0x0054a86e, *r);  // NetLink_WaitUntilNotHoldingTurnToken_CF
        if (GP4_GLOBAL(uint8_t, kIsConnected) == 0xff) {
            gp4::call_regs(0x0054ac83, *r);  // NetLink_SendIdle_Cmd03
            gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
        }
    }
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, kIsConnected), 0xffu));
}
GP4_IMPL(0x0054ae7c, NetLink_SwapControl_Cmd0A_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0054b978+mode_007aafd3; model=0x54a2c3+0x54a848+0x54a86e; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0}, 0x007ab1a0:u8{=0,0xff}}")
